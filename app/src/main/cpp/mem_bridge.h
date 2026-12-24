#pragma once
// decoded nxkhil — in-process memory bridge (loaded inside target via injection / virtual space)
#include <cstdint>
#include <cstddef>
#include <string>

namespace nxkhil {

struct Vec3 { float x, y, z; };

bool MemRead(uintptr_t addr, void* out, size_t len);
bool MemWrite(uintptr_t addr, const void* in, size_t len);
bool ReadF32(uintptr_t addr, float* out);
bool WriteF32(uintptr_t addr, float v);
bool ReadVec3(uintptr_t addr, Vec3* out);
bool WriteVec3(uintptr_t addr, const Vec3& v);
uintptr_t ReadPtr(uintptr_t addr);

// Resolve local player using offsets.h chains (no-op until offsets filled)
uintptr_t ResolveLocalPlayer();
bool ReadLocalPosition(Vec3* out);
bool WriteLocalPosition(const Vec3& v);
bool ReadAim(float* pitch, float* yaw);
bool WriteAim(float pitch, float yaw);
bool ReadHeadWorld(Vec3* out);

std::string Brand();

}  // namespace nxkhil
