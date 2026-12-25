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
    return std::atan2(to.x - from.x, to.z - from.z) * (180.f / static_cast<float>(M_PI));
}

float LerpAngle(float a, float b, float t) {
    float diff = std::fmod(b - a + 180.f, 360.f) - 180.f;
    if (diff < -180.f) diff += 360.f;
    return a + diff * std::clamp(t, 0.f, 1.f);
}

static Quat Normalize(Quat q) {
    float n = std::sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w);
    if (n < 1e-8f) return {0,0,0,1};
    return {q.x/n, q.y/n, q.z/n, q.w/n};
}

Quat QuatLookAt(const Vec3& from, const Vec3& to) {
    float yaw = CalcYaw(from, to) * (static_cast<float>(M_PI) / 180.f);
    float pitch = CalcPitch(from, to) * (static_cast<float>(M_PI) / 180.f);
    float cy = std::cos(yaw * 0.5f), sy = std::sin(yaw * 0.5f);
    float cp = std::cos(pitch * 0.5f), sp = std::sin(pitch * 0.5f);
    return Normalize({cy * sp, sy * cp, -sy * sp, cy * cp});
}

Quat Slerp(const Quat& a, const Quat& b, float t) {
    t = std::clamp(t, 0.f, 1.f);
    float dot = a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;
    Quat bb = b;
    if (dot < 0.f) { bb = {-b.x,-b.y,-b.z,-b.w}; dot = -dot; }
    if (dot > 0.9995f) {
        return Normalize({a.x+t*(bb.x-a.x), a.y+t*(bb.y-a.y), a.z+t*(bb.z-a.z), a.w+t*(bb.w-a.w)});
    }
    float th = std::acos(std::clamp(dot, -1.f, 1.f));
    float s = std::sin(th);
    float w1 = std::sin((1.f - t) * th) / s;
    float w2 = std::sin(t * th) / s;
    return Normalize({w1*a.x+w2*bb.x, w1*a.y+w2*bb.y, w1*a.z+w2*bb.z, w1*a.w+w2*bb.w});
}

void TickHeadshot(FeatureState& st) {
    if (!st.headshot || !OffsetsReady()) return;
    void* local = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!local) return;

    // Prefer nearest enemy head when ForEachEnemy works; else no-op until list layout known
    Vec3 bestHead{};
    float bestDist2 = 1e12f;
    bool found = false;
    Vec3 localPos{};
    if (!ReadLocalPosition(&localPos)) return;

    ForEachEnemy([&](const EnemyInfo& e) {
        float dx = e.head.x - localPos.x, dy = e.head.y - localPos.y, dz = e.head.z - localPos.z;
        float d2 = dx*dx + dy*dy + dz*dz;
        if (d2 < bestDist2) { bestDist2 = d2; bestHead = e.head; found = true; }
    });

    if (!found) {
        // fallback: own head path only proves transform chain — skip aim at self
        return;
    }
    Quat target = QuatLookAt(localPos, bestHead);
    Quat cur{};
    if (ReadAimRotation(&cur)) target = Slerp(cur, target, st.smooth);
    WriteAimRotation(target);
}

void TickLocation(FeatureState& st) {
    if (!st.location || !OffsetsReady()) return;
    Vec3 cur{};
    if (!ReadLocalPosition(&cur)) return;
    cur.x += st.location_delta.x;
    cur.y += st.location_delta.y;
    cur.z += st.location_delta.z;
    WriteLocalPosition(cur);
}

}  // namespace nxkhil
