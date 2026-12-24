#include "aim.h"
#include "offsets.h"
#include <cmath>
#include <algorithm>

namespace nxkhil {

float CalcPitch(const Vec3& from, const Vec3& to) {
    float dx = to.x - from.x, dy = to.y - from.y, dz = to.z - from.z;
    float dist = std::sqrt(dx * dx + dz * dz);
    if (dist < 1e-6f) return 0.f;
    return -std::atan2(dy, dist) * (180.f / static_cast<float>(M_PI));
}

float CalcYaw(const Vec3& from, const Vec3& to) {
    float dx = to.x - from.x, dz = to.z - from.z;
    return std::atan2(dx, dz) * (180.f / static_cast<float>(M_PI));
}

float LerpAngle(float a, float b, float t) {
    float diff = std::fmod(b - a + 180.f, 360.f) - 180.f;
    if (diff < -180.f) diff += 360.f;
    t = std::clamp(t, 0.f, 1.f);
    return a + diff * t;
}

void TickHeadshot(FeatureState& st) {
    if (!st.headshot || !offsets::kOffsetsFilled) return;
    Vec3 local{}, head{};
    if (!ReadLocalPosition(&local)) return;
    if (!ReadHeadWorld(&head)) return;
    float tp = CalcPitch(local, head);
    float ty = CalcYaw(local, head);
    float cp = 0, cy = 0;
    if (ReadAim(&cp, &cy)) {
        tp = LerpAngle(cp, tp, st.smooth);
        ty = LerpAngle(cy, ty, st.smooth);
    }
    WriteAim(tp, ty);
}

void TickLocation(FeatureState& st) {
    if (!st.location || !offsets::kOffsetsFilled) return;
    Vec3 cur{};
    if (!ReadLocalPosition(&cur)) return;
    cur.x += st.location_delta.x;
    cur.y += st.location_delta.y;
    cur.z += st.location_delta.z;
    WriteLocalPosition(cur);
}

}  // namespace nxkhil
