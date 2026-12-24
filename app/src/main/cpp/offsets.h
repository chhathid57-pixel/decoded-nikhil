#pragma once
// decoded nxkhil — fill from YOUR libil2cpp.so dump for current FF version
// All values are placeholders (0). Replace before shipping a build.

#include <cstdint>

namespace nxkhil {
namespace offsets {

// --- meta ---
static constexpr const char* kBrand = "decoded nxkhil";
static constexpr const char* kVersionHint = "1.135.4";  // set to your client version

// Process package (TH / MAX)
static constexpr const char* kPkgTH  = "com.dts.freefireth";
static constexpr const char* kPkgMAX = "com.dts.freefiremax";

// --- Il2Cpp / Unity style (examples of names only — set real RAs) ---
// Base + pointer chain style preferred; absolute only for lab dumps.

// Local player pointer (static field or singleton)
static constexpr uintptr_t kLocalPlayerStatic = 0x0;   // e.g. GameWorld + offset
static constexpr uintptr_t kLocalPlayerDeref0 = 0x0;
static constexpr uintptr_t kLocalPlayerDeref1 = 0x0;

// Transform / position (Vector3)
static constexpr uintptr_t kPosition = 0x0;            // from player object

// Head bone / head collider world pos
static constexpr uintptr_t kHeadBone = 0x0;

// Aim angles (camera or pawn)
static constexpr uintptr_t kAimPitch = 0x0;
static constexpr uintptr_t kAimYaw   = 0x0;

// Entity list (for nearest head)
static constexpr uintptr_t kEntityList   = 0x0;
static constexpr uintptr_t kEntityCount  = 0x0;
static constexpr uintptr_t kEntityStride = 0x0;
static constexpr uintptr_t kEntityHead   = 0x0;        // per-entity head offset
static constexpr uintptr_t kEntityTeam   = 0x0;
static constexpr uintptr_t kEntityAlive  = 0x0;

// Camera
static constexpr uintptr_t kCamera = 0x0;

// Helper: set to 1 after you paste real offsets so runtime can soft-check
static constexpr int kOffsetsFilled = 0;

}  // namespace offsets
}  // namespace nxkhil
