#pragma once
// decoded nxkhil — Free Fire MAX 2.136.1 arm64-v8a
#include <cstdint>

namespace Offsets {

namespace GameFacade {
    constexpr uintptr_t CurrentMatch             = 0x77FBAC8;
    constexpr uintptr_t CurrentLocalPawn         = 0x77FBE18;
    constexpr uintptr_t GetLocalPlayerOrObServer = 0x77F9AC0;
    constexpr uintptr_t CurrentLocalPlayer       = 0x77FBEC4;
    constexpr uintptr_t IsLocalTeammate_static   = 0x77FC6A4;
}

namespace Match {
    // COW_GamePlay_HGLGCJPLLHH_Fields (il2cpp.h)
    constexpr uintptr_t Players_Dict_Byte  = 0x148; // MIFJEJHFJHE Dictionary<byte,Player>
    constexpr uintptr_t Players_List_0x158 = 0x158; // HLHCOMMNLML List<Player>
    constexpr uintptr_t Players_List_0x160 = 0x160; // ALHEBBHGDNM List<Player>
}

namespace AttackableEntity {
    constexpr uintptr_t get_IsDead = 0x75450B0;
}

namespace Player {
    constexpr uintptr_t m_CurrentAimRotation = 0x1CB4;
    constexpr uintptr_t IsLocalPlayer        = 0x72B9B1C;
    constexpr uintptr_t IsLocalTeammate      = 0x7311C08;
    constexpr uintptr_t get_CurHP            = 0x735F58C;
    constexpr uintptr_t SetAimRotation       = 0x72F4F18;
    constexpr uintptr_t GetHeadTF            = 0x737CCFC;
    constexpr uintptr_t RootTF               = 0x72F31E4;
}

namespace UnityEngine {
    constexpr uintptr_t Camera_get_main                 = 0xA0182B0;
    constexpr uintptr_t Transform_get_position_Injected = 0xA068930;
    constexpr uintptr_t Transform_set_position_Injected = 0xA0689C8;
}

/*
 * Collection layouts (arm64) — see MISSING_OFFSETS.md for methodology.
 * Il2CppObject = klass + monitor = 0x10.
 * ArrayList_Fields in il2cpp.h has REAL offsets: _items 0x10, _size 0x18.
 * List_Fields member ORDER matches ArrayList (items, size, version, syncRoot);
 * Generic List annotations print 0x0 but same binary layout is used by Unity/Il2Cpp.
 * Dictionary_Fields member ORDER: buckets, entries, count, freeList, freeCount, version, ...
 */
namespace Il2CppLayout {
    constexpr uintptr_t ObjectHeader = 0x10;

    // List / ArrayList (relative to List object*)
    constexpr uintptr_t List_items = 0x10;
    constexpr uintptr_t List_size  = 0x18;

    // Dictionary (relative to Dictionary object*)
    constexpr uintptr_t Dict_buckets = 0x10;
    constexpr uintptr_t Dict_entries = 0x18;
    constexpr uintptr_t Dict_count   = 0x20;

    // Il2CppArray: object(0x10) + bounds*(0x8) + max_length(0x8) => vector at 0x20
    constexpr uintptr_t Array_max_length = 0x18;
    constexpr uintptr_t Array_vector     = 0x20;

    // Entry<byte, Player*> stride (hash int, next int, key byte+pad, value ptr)
    constexpr uintptr_t Entry_hashCode = 0x0;
    constexpr uintptr_t Entry_next     = 0x4;
    constexpr uintptr_t Entry_key      = 0x8;
    constexpr uintptr_t Entry_value    = 0x10;
    constexpr uintptr_t Entry_stride   = 0x18;
}

}  // namespace Offsets

namespace nxkhil {
namespace offsets {
    static constexpr const char* kBrand = "decoded nxkhil";
    static constexpr const char* kVersionHint = "MAX 2.136.1 arm64-v8a";
    static constexpr int kOffsetsFilled = 1;
}
}
