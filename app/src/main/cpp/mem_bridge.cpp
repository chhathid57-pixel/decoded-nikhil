// decoded nxkhil — method-pointer bridge, maps auto-detect (MAX 2.136.1)
#include "mem_bridge.h"
#include "offsets.h"

#include <android/log.h>
#include <cstdio>
#include <cstring>
#include <string>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "decoded_nxkhil", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "decoded_nxkhil", __VA_ARGS__)

namespace nxkhil {

static uintptr_t g_il2cpp = 0;

void SetIl2CppBase(uintptr_t base) {
    g_il2cpp = base;
    LOGI("il2cpp base override 0x%llx", (unsigned long long)base);
}

uintptr_t Il2CppBase() { return g_il2cpp; }

uintptr_t Abs(uintptr_t rva) {
    if (!g_il2cpp || !rva) return 0;
    return g_il2cpp + rva;
}

bool EnsureIl2CppBase() {
    if (g_il2cpp) return true;
    FILE* f = fopen("/proc/self/maps", "r");
    if (!f) return false;
    char line[512];
    while (fgets(line, sizeof line, f)) {
        if (!strstr(line, "libil2cpp.so")) continue;
        unsigned long long start = 0;
        if (sscanf(line, "%llx-", &start) == 1 && start) {
            g_il2cpp = static_cast<uintptr_t>(start);
            LOGI("il2cpp auto base 0x%llx from maps", (unsigned long long)g_il2cpp);
            break;
        }
    }
    fclose(f);
    return g_il2cpp != 0;
}

bool MemRead(uintptr_t addr, void* out, size_t len) {
    if (!addr || !out || !len) return false;
    memcpy(out, reinterpret_cast<const void*>(addr), len);
    return true;
}
bool MemWrite(uintptr_t addr, const void* in, size_t len) {
    if (!addr || !in || !len) return false;
    memcpy(reinterpret_cast<void*>(addr), in, len);
    return true;
}

template <typename T>
static T Fn(uintptr_t rva) {
    return reinterpret_cast<T>(Abs(rva));
}

void* Call_CurrentMatch() {
    if (!EnsureIl2CppBase()) return nullptr;
    using F = void* (*)();
    auto f = Fn<F>(::Offsets::GameFacade::CurrentMatch);
    return f ? f() : nullptr;
}

void* Call_GetLocalPlayerOrObServer() {
    if (!EnsureIl2CppBase()) return nullptr;
    using F = void* (*)();
    auto f = Fn<F>(::Offsets::GameFacade::GetLocalPlayerOrObServer);
    return f ? f() : nullptr;
}

void* Call_CurrentLocalPlayer() {
    if (!EnsureIl2CppBase()) return nullptr;
    using F = void* (*)();
    auto f = Fn<F>(::Offsets::GameFacade::CurrentLocalPlayer);
    return f ? f() : nullptr;
}

void* Call_CurrentLocalPawn() {
    if (!EnsureIl2CppBase()) return nullptr;
    using F = void* (*)();
    auto f = Fn<F>(::Offsets::GameFacade::CurrentLocalPawn);
    return f ? f() : nullptr;
}

bool Call_IsLocalPlayer(void* player) {
    if (!player || !EnsureIl2CppBase()) return false;
    using F = bool (*)(void*);
    auto f = Fn<F>(::Offsets::Player::IsLocalPlayer);
    return f ? f(player) : false;
}

bool Call_IsLocalTeammate(void* player, bool includeDead) {
    if (!player || !EnsureIl2CppBase()) return false;
    using F = bool (*)(void*, bool);
    auto f = Fn<F>(::Offsets::Player::IsLocalTeammate);
    return f ? f(player, includeDead) : false;
}

int Call_get_CurHP(void* player) {
    if (!player || !EnsureIl2CppBase()) return -1;
    using F = int (*)(void*);
    auto f = Fn<F>(::Offsets::Player::get_CurHP);
    return f ? f(player) : -1;
}

bool Call_get_IsDead(void* entity) {
    if (!entity || !EnsureIl2CppBase()) return true;
    using F = bool (*)(void*);
    auto f = Fn<F>(::Offsets::AttackableEntity::get_IsDead);
    return f ? f(entity) : true;
}

void* Call_GetHeadTF(void* player) {
    if (!player || !EnsureIl2CppBase()) return nullptr;
    using F = void* (*)(void*);
    auto f = Fn<F>(::Offsets::Player::GetHeadTF);
    return f ? f(player) : nullptr;
}

void Call_SetAimRotation(void* player, const Quat& q, bool flag) {
    if (!player || !EnsureIl2CppBase()) return;
    using F = void (*)(void*, Quat, bool);
    auto f = Fn<F>(::Offsets::Player::SetAimRotation);
    if (f) f(player, q, flag);
    else {
        // field fallback
        MemWrite(reinterpret_cast<uintptr_t>(player) + ::Offsets::Player::m_CurrentAimRotation, &q, sizeof(q));
    }
}

bool Transform_GetPosition(void* transform, Vec3* out) {
    if (!transform || !out || !EnsureIl2CppBase()) return false;
    using F = void (*)(void*, Vec3*);
    auto f = Fn<F>(::Offsets::UnityEngine::Transform_get_position_Injected);
    if (!f) return false;
    f(transform, out);
    return true;
}

bool Transform_SetPosition(void* transform, const Vec3& v) {
    if (!transform || !EnsureIl2CppBase()) return false;
    using F = void (*)(void*, Vec3);
    auto f = Fn<F>(::Offsets::UnityEngine::Transform_set_position_Injected);
    if (!f) return false;
    f(transform, v);
    return true;
}

void* Camera_get_main() {
    if (!EnsureIl2CppBase()) return nullptr;
    using F = void* (*)();
    auto f = Fn<F>(::Offsets::UnityEngine::Camera_get_main);
    return f ? f() : nullptr;
}

uintptr_t ResolveLocalPlayer() {
    void* p = Call_GetLocalPlayerOrObServer();
    if (p) return reinterpret_cast<uintptr_t>(p);
    p = Call_CurrentLocalPlayer();
    return reinterpret_cast<uintptr_t>(p);
}

bool ReadLocalPosition(Vec3* out) {
    void* player = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!player || !out) return false;
    // RootTF is a method returning Transform*
    using F = void* (*)(void*);
    auto rootFn = Fn<F>(::Offsets::Player::RootTF);
    void* tf = rootFn ? rootFn(player) : nullptr;
    if (!tf) return false;
    return Transform_GetPosition(tf, out);
}

bool WriteLocalPosition(const Vec3& v) {
    void* player = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!player) return false;
    using F = void* (*)(void*);
    auto rootFn = Fn<F>(::Offsets::Player::RootTF);
    void* tf = rootFn ? rootFn(player) : nullptr;
    if (!tf) return false;
    return Transform_SetPosition(tf, v);
}

bool ReadAimRotation(Quat* out) {
    void* player = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!player || !out) return false;
    return MemRead(reinterpret_cast<uintptr_t>(player) + ::Offsets::Player::m_CurrentAimRotation, out, sizeof(Quat));
}

bool WriteAimRotation(const Quat& q) {
    void* player = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!player) return false;
    Call_SetAimRotation(player, q, true);
    return true;
}

bool ReadHeadWorld(Vec3* out) {
    void* player = reinterpret_cast<void*>(ResolveLocalPlayer());
    if (!player || !out) return false;
    void* headTf = Call_GetHeadTF(player);
    if (!headTf) return false;
    return Transform_GetPosition(headTf, out);
}

int ForEachEnemy(const EnemyCallback& cb) {
    if (!cb || !EnsureIl2CppBase()) return 0;
    void* match = Call_CurrentMatch();
    if (!match) return 0;

    void* local = reinterpret_cast<void*>(ResolveLocalPlayer());
    int found = 0;

    auto handle_player = [&](void* player) {
        if (!player || player == local) return;
        if (Call_IsLocalPlayer(player)) return;
        if (Call_IsLocalTeammate(player, false)) return;
        if (Call_get_IsDead(player)) return;
        int hp = Call_get_CurHP(player);
        if (hp <= 0) return;
        void* headTf = Call_GetHeadTF(player);
        if (!headTf) return;
        Vec3 head{};
        if (!Transform_GetPosition(headTf, &head)) return;
        EnemyInfo info{player, head, hp};
        cb(info);
        found++;
    };

    // --- Primary: List<Player> at Match+0x158 (layout from ArrayList_Fields / List field order) ---
    auto walk_list = [&](uintptr_t list_field_off) {
        void* listObj = nullptr;
        if (!MemRead(reinterpret_cast<uintptr_t>(match) + list_field_off, &listObj, sizeof(listObj)) || !listObj)
            return;
        void* items = nullptr;
        int32_t size = 0;
        MemRead(reinterpret_cast<uintptr_t>(listObj) + ::Offsets::Il2CppLayout::List_items, &items, sizeof(items));
        MemRead(reinterpret_cast<uintptr_t>(listObj) + ::Offsets::Il2CppLayout::List_size, &size, sizeof(size));
        if (!items || size <= 0 || size > 256) return;
        // items is Il2CppArray*; element pointers start at Array_vector
        for (int i = 0; i < size; i++) {
            void* player = nullptr;
            uintptr_t slot = reinterpret_cast<uintptr_t>(items) + ::Offsets::Il2CppLayout::Array_vector
                             + static_cast<uintptr_t>(i) * sizeof(void*);
            if (!MemRead(slot, &player, sizeof(player))) continue;
            handle_player(player);
        }
    };

    walk_list(::Offsets::Match::Players_List_0x158);
    if (found == 0)
        walk_list(::Offsets::Match::Players_List_0x160);

    // --- Fallback: Dictionary<byte,Player> at 0x148 ---
    if (found == 0) {
        void* dict = nullptr;
        if (MemRead(reinterpret_cast<uintptr_t>(match) + ::Offsets::Match::Players_Dict_Byte, &dict, sizeof(dict)) && dict) {
            void* entries = nullptr;
            int32_t count = 0;
            MemRead(reinterpret_cast<uintptr_t>(dict) + ::Offsets::Il2CppLayout::Dict_entries, &entries, sizeof(entries));
            MemRead(reinterpret_cast<uintptr_t>(dict) + ::Offsets::Il2CppLayout::Dict_count, &count, sizeof(count));
            if (entries && count > 0 && count <= 256) {
                // entries is Il2CppArray of Entry; first element at Array_vector
                uintptr_t base = reinterpret_cast<uintptr_t>(entries) + ::Offsets::Il2CppLayout::Array_vector;
                for (int i = 0; i < count; i++) {
                    uintptr_t ent = base + static_cast<uintptr_t>(i) * ::Offsets::Il2CppLayout::Entry_stride;
                    int32_t hash = 0;
                    MemRead(ent + ::Offsets::Il2CppLayout::Entry_hashCode, &hash, sizeof(hash));
                    if (hash < 0) continue; // empty slot
                    void* player = nullptr;
                    MemRead(ent + ::Offsets::Il2CppLayout::Entry_value, &player, sizeof(player));
                    handle_player(player);
                }
            }
        }
    }

    return found;
}

std::string Brand() { return ::nxkhil::offsets::kBrand; }

bool OffsetsReady() {
    return ::nxkhil::offsets::kOffsetsFilled != 0 && EnsureIl2CppBase();
}

}  // namespace nxkhil
