// decoded nxkhil — in-process R/W (same address space as game when injected)
#include "mem_bridge.h"
#include "offsets.h"

#include <cstring>
#include <cmath>

namespace nxkhil {

bool MemRead(uintptr_t addr, void* out, size_t len) {
    if (!addr || !out || !len) return false;
    // In-process: direct copy. SELinux /proc path not used.
    std::memcpy(out, reinterpret_cast<const void*>(addr), len);
    return true;
}

bool MemWrite(uintptr_t addr, const void* in, size_t len) {
    if (!addr || !in || !len) return false;
    std::memcpy(reinterpret_cast<void*>(addr), in, len);
    return true;
}

bool ReadF32(uintptr_t addr, float* out) {
    return MemRead(addr, out, sizeof(float));
}
bool WriteF32(uintptr_t addr, float v) {
    return MemWrite(addr, &v, sizeof(float));
}
bool ReadVec3(uintptr_t addr, Vec3* out) {
    return MemRead(addr, out, sizeof(Vec3));
}
bool WriteVec3(uintptr_t addr, const Vec3& v) {
    return MemWrite(addr, &v, sizeof(Vec3));
}
uintptr_t ReadPtr(uintptr_t addr) {
    uintptr_t p = 0;
    MemRead(addr, &p, sizeof(p));
    return p;
}

uintptr_t ResolveLocalPlayer() {
    using namespace offsets;
    if (!kOffsetsFilled) return 0;
    uintptr_t p = kLocalPlayerStatic;
    if (kLocalPlayerDeref0) {
        p = ReadPtr(p + kLocalPlayerDeref0);
        if (!p) return 0;
    }
    if (kLocalPlayerDeref1) {
        p = ReadPtr(p + kLocalPlayerDeref1);
        if (!p) return 0;
    }
    return p;
}

bool ReadLocalPosition(Vec3* out) {
    uintptr_t player = ResolveLocalPlayer();
    if (!player || !offsets::kPosition) return false;
    return ReadVec3(player + offsets::kPosition, out);
}

bool WriteLocalPosition(const Vec3& v) {
    uintptr_t player = ResolveLocalPlayer();
    if (!player || !offsets::kPosition) return false;
    return WriteVec3(player + offsets::kPosition, v);
}

bool ReadAim(float* pitch, float* yaw) {
    if (!offsets::kAimPitch || !offsets::kAimYaw) return false;
    return ReadF32(offsets::kAimPitch, pitch) && ReadF32(offsets::kAimYaw, yaw);
}

bool WriteAim(float pitch, float yaw) {
    if (!offsets::kAimPitch || !offsets::kAimYaw) return false;
    return WriteF32(offsets::kAimPitch, pitch) && WriteF32(offsets::kAimYaw, yaw);
}

bool ReadHeadWorld(Vec3* out) {
    // Prefer explicit head bone absolute if set; else entity chain (user fills)
    if (offsets::kHeadBone)
        return ReadVec3(offsets::kHeadBone, out);
    return false;
}

std::string Brand() {
    return offsets::kBrand;
}

}  // namespace nxkhil
