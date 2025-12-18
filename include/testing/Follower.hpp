#pragma once

#include "pros/misc.hpp"
#include "lemlib/api.hpp"        // adjust to your include path
#include "Primitives.hpp"  // the header above

struct FollowerSettings {
    bool forwards = true;

    int loopDtMs         = 10;   // how often to recompute carrot
    int perMoveExtraMs   = 20;   // small padding on moveToPoint timeout
    int maxTotalTimeMs   = 4000; // safety timeout for whole path

    float endDistanceThreshold = 1.0f; // inches to final endpoint

    // math for carrot generation
    CarrotSettings carrotSettings;

    // LemLib params for each tiny moveToPoint
    lemlib::MoveToPointParams moveParams{};
};

// Follow one or many connected quintic splines
inline void followQuinticHermitePath(
    const QuinticHermitePath& path,
    lemlib::Chassis& chassis,
    const FollowerSettings& settings = FollowerSettings()
) {
    if (path.getSegmentCount() == 0) return;

    const bool forwards    = settings.forwards;
    const int  dt          = settings.loopDtMs;
    const int  perMoveTime = dt + settings.perMoveExtraMs;

    int elapsedMs          = 0;
    std::size_t segIndex   = 0;
    float prevClosestT     = 0.0f;

    // Final endpoint for global end condition
    const QuinticHermiteSpline& lastSeg = path.getSegment(path.getSegmentCount() - 1);
    Vector2 finalPoint = lastSeg.getPointAt(1.0f);

    while (elapsedMs < settings.maxTotalTimeMs && segIndex < path.getSegmentCount()) {
        // 1) get robot pose
        lemlib::Pose pose = chassis.getPose(true); // radians = true
        // if (!forwards) {
        //     pose.theta += 3.14159265f; // flip heading if going backwards
        // }

        Vector2 robotPos(pose.x, pose.y);

        // current segment
        QuinticHermiteSpline& seg = const_cast<QuinticHermiteSpline&>(path.getSegment(segIndex));

        // 2) carrot on this segment
        Vector2 carrot;
        float tClosest;
        bool segmentFinished;
        getCarrotPointAt(seg, robotPos, prevClosestT, settings.carrotSettings,
                               carrot, tClosest, segmentFinished);

        if (segmentFinished && segIndex + 1 < path.getSegmentCount()) {
            // go to next segment
            segIndex++;
            prevClosestT = 0.0f;
            continue;
        }

        // 3) send short LemLib motion towards carrot
        lemlib::MoveToPointParams mp = settings.moveParams;
        mp.forwards = forwards;

        chassis.moveToPoint(carrot.x, carrot.y, perMoveTime, mp, true);
        pros::delay(dt);
        chassis.cancelMotion();

        // 4) end condition if on last segment
        if (segIndex + 1 == path.getSegmentCount()) {
            float distToEnd = robotPos.getDistanceTo(finalPoint);
            if (tClosest >= 0.99f && distToEnd <= settings.endDistanceThreshold) {
                break;
            }
        }

        elapsedMs += dt;
    }

    // chassis.cancelAllMotions();
}
