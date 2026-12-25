#pragma once
#include <cstdint>
#include <cstddef>
#include <string>
#include <vector>
#include <functional>

namespace nxkhil {

struct Vec3 { float x, y, z; };
struct Quat { float x, y, z, w; };

void SetIl2CppBase(uintptr_t base); // optional override
uintptr_t Il2CppBase();
uintptr_t Abs(uintptr_t rva);
bool EnsureIl2CppBase(); // auto /proc/self/maps

bool MemRead(uintptr_t addr, void* out, size_t len);
bool MemWrite(uintptr_t addr, const void* in, size_t len);

// GameFacade static methods
void* Call_CurrentMatch();
void* Call_GetLocalPlayerOrObServer();
void* Call_CurrentLocalPlayer();
void* Call_CurrentLocalPawn();

// Player instance methods
bool Call_IsLocalPlayer(void* player);
bool Call_IsLocalTeammate(void* player, bool includeDead = false);
int  Call_get_CurHP(void* player);
bool Call_get_IsDead(void* entity);
void* Call_GetHeadTF(void* player);
void Call_SetAimRotation(void* player, const Quat& q, bool flag = true);

// Unity
bool Transform_GetPosition(void* transform, Vec3* out);
bool Transform_SetPosition(void* transform, const Vec3& v);
void* Camera_get_main();

uintptr_t ResolveLocalPlayer();
bool ReadLocalPosition(Vec3* out);
bool WriteLocalPosition(const Vec3& v);
bool ReadAimRotation(Quat* out);
bool WriteAimRotation(const Quat& q);
bool ReadHeadWorld(Vec3* out);

// Enemy iteration: walks Match Players_List_0x158 if List layout provided;
// returns count of alive non-local non-teammate players with head positions.
struct EnemyInfo {
    void* player;
    Vec3 head;
    int hp;
};
using EnemyCallback = std::function<void(const EnemyInfo&)>;
int ForEachEnemy(const EnemyCallback& cb);

std::string Brand();
bool OffsetsReady();

}  // namespace nxkhil
