#pragma once
#include "mem_bridge.h"

namespace nxkhil {

float CalcPitch(const Vec3& from, const Vec3& to);
float CalcYaw(const Vec3& from, const Vec3& to);
float LerpAngle(float a, float b, float t);

struct FeatureState {
    bool headshot = false;
    bool location = false;
    float smooth = 0.35f;
    Vec3 location_delta{0, 0, 0};
};

void TickHeadshot(FeatureState& st);
void TickLocation(FeatureState& st);

}  // namespace nxkhil
