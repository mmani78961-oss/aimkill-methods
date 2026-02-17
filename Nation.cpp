#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Tools/Includes/Logger.h"
#include "Tools/Includes/obfuscate.h"
#include "Tools/Includes/Utils.h"
#include "Tools/SOCKET/Server.h"
#include "Tools/KittyMemory/KittyInclude.hpp"
#include "Hack/Memory.h"
#include "Hack/Offsets.h"
#include "Hack/class.h"
#include "Hack/il2cpp.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#define targetLibName OBFUSCATE("libil2cpp.so")
#include "Tools/Includes/Macros.h"
#include "Tools/Canvas/Color.hpp"
#include "Tools/Substrate/SubstrateHook.h"
#include <sys/mman.h>
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "NATIONCHEATS", __VA_ARGS__)
#pragma once

struct {
    bool enableAimbot = false;
    bool TeleBeta = false;
    bool climbup = false;
    bool autoswitch = false;
    bool speedrun = false;
    bool Aimkilltpv2 = false;
    bool ghoston = false;
    bool flyhack = false;
    bool flyhackop = false;
    bool mapateleport =false;
    bool Aimkillrotate = false;
    bool Aimkillrotatev2 = false;
    bool Aimkillrotatev3 = false;
    bool Aimkilltp = false;
    bool downplayer = false;
    bool downaimkill = false;
    bool spoofname = false;
    bool flyinit = false;
    bool aimbotShoot = false;
    bool aimbotScope = false;
    bool Aimkill = false;
    bool Aimkill360 = false;
    bool AimSilent = false;
    bool AimSilent360 = false;
    bool aimbot = false;
    bool SilentAim = false;
    bool aimbotbody = false;
    bool norecoil = false;
    bool ultraswitch = false;
    float aimbotFOV = 360.0f;
    float aimbotSmoothness = 20.0f;
    float speedValue = 0.0f;
    float FlyUp = 0.0f;
    int FlySpeed = 0;
    bool FOV = false;
    bool enableESP = false;
    bool highjump = false;
    bool doublegun = false;
    bool speedHack = false;

    bool downkillv2 = false;
    bool speedhackjoy = false;
    bool undergroundCatapult = false;
    bool catapultDistance = false;
    bool ghostHack = false;
    bool upplayerx = false;
    bool resetguest = false;
    bool wallHack = false;
    bool cameraup = false;
    bool medikitrun = false;
    bool UnlimitedAmmo = false;
    bool teleportcar = false;
    bool telehack = false;
    bool aimbody = false;
    float vehicle_y = 0.0f;
    float vehicle_unY = 0.0f;
    bool fastswitch = false;
    bool NoBulletTracking = false;
    bool AutoSwitchEnabled = false;
    bool PullEnemyV2Enabled = false;
    int PullEnemyV2TickMs = 6;
    float PullEnemyV2MaxDistance = 200.0f;
    float PullEnemyV2Strength = 1.0f;
    bool FLYHACKEXPL = false;
} MasterBool;

#include "dobby.h"
int g_screenWidth, g_screenHeight;

ElfScanner g_il2cppELF;

enum Mode {
    InitMode = 1,
    HackMode = 2,
    StopMode = 98,
    EspMode = 99,
};

struct Request {
    int Mode;
    bool boolean;
    int value;
    int ScreenWidth;
    int ScreenHeight;
};

#define maxplayerCount 54

struct PlayerData {
    Vector3 headPosition;
    Vector3 bottomPlayerPosition;

    float health;
    char name[2000];
    bool isDieing;
    float distance;
};

struct Response {
    bool Success;
    int PlayerCount;
    PlayerData Players[maxplayerCount];
};

uintptr_t getLibBase(const char* libName) {
    uintptr_t base = 0;
    FILE* fp = fopen("/proc/self/maps", "rt");
    if (!fp) return 0;

    char line[512];
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, libName)) {
            base = strtoul(line, NULL, 16);
            break;
        }
    }
    fclose(fp);
    return base;
}

using namespace std;
std::string utf16le_to_utf82(const std::u16string &u16str) {
    if (u16str.empty()) { return std::string(); }
    const char16_t *p = u16str.data();
    std::u16string::size_type len = u16str.length();
    if (p[0] == 0xFEFF) {
        p += 1;
        len -= 1;
    }

    std::string u8str;
    u8str.reserve(len * 3);

    char16_t u16char;
    for (std::u16string::size_type i = 0; i < len; ++i) {

        u16char = p[i];

        if (u16char < 0x0080) {
            u8str.push_back((char) (u16char & 0x00FF));
            continue;
        }
        if (u16char >= 0x0080 && u16char <= 0x07FF) {
            u8str.push_back((char) (((u16char >> 6) & 0x1F) | 0xC0));
            u8str.push_back((char) ((u16char & 0x3F) | 0x80));
            continue;
        }
        if (u16char >= 0xD800 && u16char <= 0xDBFF) {
            uint32_t highSur = u16char;
            uint32_t lowSur = p[++i];
            uint32_t codePoint = highSur - 0xD800;
            codePoint <<= 10;
            codePoint |= lowSur - 0xDC00;
            codePoint += 0x10000;
            u8str.push_back((char) ((codePoint >> 18) | 0xF0));
            u8str.push_back((char) (((codePoint >> 12) & 0x3F) | 0x80));
            u8str.push_back((char) (((codePoint >> 06) & 0x3F) | 0x80));
            u8str.push_back((char) ((codePoint & 0x3F) | 0x80));
            continue;
        }
        {
            u8str.push_back((char) (((u16char >> 12) & 0x0F) | 0xE0));
            u8str.push_back((char) (((u16char >> 6) & 0x3F) | 0x80));
            u8str.push_back((char) ((u16char & 0x3F) | 0x80));
            continue;
        }
    }

    return u8str;
}
SocketServer server;

int InitServer() {
    if (!server.Create()) {
        return -1;
    }
    if (!server.Bind()) {
        return -1;
    }
    if (!server.Listen()) {
        return -1;
    }
    return 0;
}
typedef struct _monoStringlk {
    void *klass;
    void *monitor;
    int length;
    char chars[1];
    int getLength() {
        return length;
    }
    const char *toChars(){
        u16string ss((char16_t *) getChars(), 0, getLength());
        string str = utf16le_to_utf82(ss);
        return str.c_str();
    }
    char *getChars() {
        return chars;
    }
    std::string get_string() {

        return std::string(toChars());
    }
} monoStringlk;


void SpoofName()
{
    if (!MasterBool.spoofname) return;

    auto player = Current_Local_Player();
    if (!player) return;

    monoString** namePtr = (monoString**)((uintptr_t)player + 0x28C);

    static monoString* cachedSpoofName = nullptr;
    if (!cachedSpoofName) cachedSpoofName = U3DStr("[00ff26][B][C]HOROR GAMING");

    if (cachedSpoofName && *namePtr != cachedSpoofName)
    {
        *namePtr = cachedSpoofName;
    }
}

void CreateExtraSensoryPerceptionhackFixed(Response &response)
{

    if (MasterBool.enableESP) {
        void *GameFacade = *(void **) getRealOffset(pAddress.GameFacade);
        if (GameFacade != nullptr) {
            void *MatchGame = *(void **) ((uint64_t) GameFacade + pAddress.StaticClass);
            if (MatchGame != nullptr) {
                void *ClassMatchGame = *(void **) ((uint64_t) MatchGame + pAddress.CurrentMatchGame);
                if (ClassMatchGame != nullptr) {
                    void *current_match = *(void **) ((uint64_t) ClassMatchGame + pAddress.m_Match ); /*pAddress.m_Match*/
                    if (current_match != nullptr) {
                        auto matchStatus = *(uint32_t *) ((uint64_t) current_match + pAddress.LICPHHNNPPF);
                        if (matchStatus == 1) {


                            void *CurrentLocalPlayer = Current_Local_Player();
                            if (CurrentLocalPlayer != nullptr) {

                                System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o *MonoPlayer = *(System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o **)((uint64_t) current_match + pAddress.DictionaryEntities);
                                if (MonoPlayer != nullptr) {
                                    COW_GamePlay_Player_array *players = MonoPlayer->valueSlots;
                                    if (players != nullptr) {
                                        int countagempartida = players->max_length;
                                        if (countagempartida != 1) {
                                            for (int i = 0; i < countagempartida; ++i) {
                                                if (players->m_Items[i] != nullptr &&
                                                    players->m_Items[i] != CurrentLocalPlayer) {
                                                    if (IsStreamerVisible(players->m_Items[i]) &&!IsLocalTeammate(players->m_Items[i]) &&GetHp(players->m_Items[i]) > 0) {

                                                        void *HeadTF = TransformNode(*(void **) ((uintptr_t) players->m_Items[i] +pAddress.HeadTF));
                                                        void *PesTF = TransformNode(*(void **) ((uintptr_t) players->m_Items[i] +pAddress.PesTF));
                                                        void *HeadTFLocal = TransformNode(*(void **) ((uintptr_t) CurrentLocalPlayer +pAddress.HeadTF));
                                                        Vector3 WorldToScreenHead = WorldToScreenPoint(Transform_INTERNAL_GetPosition(HeadTF));

                                                        Vector3 WorldToScreenPes = WorldToScreenPoint(Transform_INTERNAL_GetPosition(PesTF));

                                                        bool Caido2 = IsDieing(players->m_Items[i]);
                                                        float distance = Vector3::Distance(Transform_INTERNAL_GetPosition(HeadTFLocal),Transform_INTERNAL_GetPosition(HeadTF));
                                                        monoStringlk *Nick = *(monoStringlk **) ((uint64_t) players->m_Items[i] + pAddress.OIAJCBLDHKP);
                                                        PlayerData *data = &response.Players[response.PlayerCount];
                                                        if (data != nullptr) {
                                                            data->headPosition = WorldToScreenHead;
                                                            data->bottomPlayerPosition = WorldToScreenPes;
                                                            data->distance = distance;
                                                            data->isDieing = Caido2;
                                                            data->health = GetHp(players->m_Items[i]);
                                                            if (Nick->toChars() != NULL) {
                                                                strcpy(data->name,Nick->toChars());
                                                            }
                                                            SpoofName();


                                                        }
                                                        ++response.PlayerCount;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {

                            response.PlayerCount = 0;
                        }
                    }
                }
            }
        }

    }
}

MemoryPatch patchFunction;
void unlockMemory(uintptr_t address) {
    uintptr_t pageStart = address & ~(getpagesize() - 1);
    mprotect((void*)pageStart, getpagesize(), PROT_READ | PROT_WRITE | PROT_EXEC);
}

MemoryPatch patchFunction2, patchFunction3, flymemorypatch, highjumpptc;


void highon() {
    uintptr_t libBase = getLibBase("libil2cpp.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = 0x72DEE1C;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    patchFunction3 = MemoryPatch::createWithHex(targetAddress, "00 00 7A 43 F0 48 2D E9");
    patchFunction3.Modify();
}
void highoff() {
    uintptr_t libBase = getLibBase("libil2cpp.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = 0x72DEE1C;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    patchFunction3 = MemoryPatch::createWithHex(targetAddress, "00 00 C8 42 F0 48 2D E9");
    patchFunction3.Modify();
}
void ghoston() {
    uintptr_t libBase = getLibBase("libil2cpp.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = pAddress.GhostModePatch;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    patchFunction = MemoryPatch::createWithHex(targetAddress, "00 00 A0 E3 1E FF 2F E1");
    patchFunction.Modify();
}
void ghostoff() {
    uintptr_t libBase = getLibBase("libil2cpp.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = pAddress.GhostModePatch;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    patchFunction = MemoryPatch::createWithHex(targetAddress, "F0 4F 2D E9 1C B0 8D E2");
    patchFunction.Modify();
}

void flyhackon() {
    uintptr_t libBase = getLibBase("libunity.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = 0x64DA5C;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    flymemorypatch = MemoryPatch::createWithHex(targetAddress, "AC C5 A9 3F 00 10 A0 E1");
    flymemorypatch.Modify();
}
void flyhackoff() {
    uintptr_t libBase = getLibBase("libunity.so");
    if (libBase == 0) {
        return;
    }
    uintptr_t targetOffset = 0x64DA5C;
    uintptr_t targetAddress = libBase + targetOffset;
    unlockMemory(targetAddress);
    flymemorypatch = MemoryPatch::createWithHex(targetAddress, "AC C5 27 37 00 10 A0 E1");
    flymemorypatch.Modify();
}
void EnablehighHack(){

    if(MasterBool.highjump){
        highon();
    }
    else{
        highoff();
    }
}
void EnableFlyHack(){

    if(MasterBool.flyhackop){
        flyhackon();
    }
    else{
        flyhackoff();
    }
}
void EnableGhostHack(){

    if(MasterBool.enableESP){
        if(MasterBool.Aimkilltpv2){
            ghoston();
        }
        else{
            ghostoff();
        }
    }
}
void EnableDownKillHack(){

    if(MasterBool.enableESP){
        if (MasterBool.downaimkill) {
            MasterBool.downplayer = true;
            MasterBool.flyhack = true;

        } else {
            MasterBool.downplayer = false;
            MasterBool.flyhack = false;
        }
    }
}

void *CreateServer(void *) {
    if (InitServer() == 0) {
        if (server.Accept()) {
            Request request{};
            while (server.receive((void*)&request) > 0) {
                Response response{};

                EnableDownKillHack();
                EnableGhostHack();
                EnableFlyHack();
                EnablehighHack();

                if (request.Mode == Mode::InitMode) {
                    response.Success = true;
                } else if (request.Mode == Mode::EspMode) {
                    g_screenWidth = request.ScreenWidth;
                    g_screenHeight = request.ScreenHeight;
                    response.Success = true;
                    CreateExtraSensoryPerceptionhackFixed(response);
                } else if (request.Mode == 3) {
                    MasterBool.enableESP = request.boolean;
                    response.Success = true;
                } else if (request.Mode == 109) {
                    MasterBool.speedHack = request.boolean;
                    response.Success = true;
                } else if (request.Mode == 6) {
                    MasterBool.undergroundCatapult = request.boolean;
                    response.Success = true;
                } else if (request.Mode == 101) {
                    MasterBool.enableAimbot = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 565789) {
                    MasterBool.flyinit = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 5657) {
                    MasterBool.flyhackop = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 56578) {
                    MasterBool.mapateleport = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 889) {
                    MasterBool.NoBulletTracking = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 102) {
                    MasterBool.aimbotShoot = request.boolean;
                    response.Success = true;
                } else if (request.Mode == 103) {
                    MasterBool.Aimkill = request.boolean;
                    response.Success = true;
                } else if (request.Mode == 104) {
                    MasterBool.aimbotFOV = request.value;
                    // LOGI(" Aim.maxAngle  %f", MasterBool.aimbotFOV);
                    response.Success = true;
                }
                else if (request.Mode == 1055) {
                    MasterBool.Aimkill360 = request.boolean;
                    response.Success = true;
                }
                else if (request.Mode == 1048) {
                    MasterBool.FLYHACKEXPL = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 108)
                {
                    MasterBool.aimbotbody = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 40004)
                {
                    MasterBool.fastswitch = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 11)
                {
                    MasterBool.highjump = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 111)
                {
                    MasterBool.SilentAim = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 1111)
                {
                    MasterBool.cameraup = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 10)
                {

                }

                else if(request.Mode == 12)
                {
                    MasterBool.resetguest = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 147)
                {
                    MasterBool.UnlimitedAmmo = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 13)
                {
                    MasterBool.medikitrun = request.boolean;
                    response.Success = true;
                }

                else if(request.Mode == 15)
                {
                    MasterBool.speedhackjoy = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 56)
                {
                    MasterBool.spoofname = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 166)
                {
                    MasterBool.wallHack = request.boolean;
                    response.Success = true;
                }

                else if(request.Mode == 19)
                {
                    MasterBool.telehack = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 20)
                {
                    MasterBool.upplayerx = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 21)
                {
                    MasterBool.aimbody = request.boolean;
                    response.Success = true;
                }

                else if(request.Mode == 500)
                {
                    MasterBool.Aimkilltp = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 501)
                {
                    MasterBool.Aimkilltpv2 = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 502)
                {
                    MasterBool.Aimkillrotate = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 503)
                {
                    MasterBool.Aimkillrotatev2 = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 506)
                {
                    MasterBool.Aimkillrotatev3 = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 50009)
                {
                    MasterBool.AutoSwitchEnabled = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 500096)
                {
                    MasterBool.PullEnemyV2Enabled = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 504)
                {
                    MasterBool.downaimkill = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 505)
                {
                    MasterBool.autoswitch = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 507)
                {
                    MasterBool.speedrun = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 508)
                {
                    MasterBool.TeleBeta = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 149)
                {
                    MasterBool.ghoston = request.boolean;
                    response.Success = true;
                }
                else if(request.Mode == 509)
                {
                    MasterBool.climbup = request.boolean;
                    response.Success = true;
                }

                server.send((void*)& response, sizeof(response));
            }
        }
    }
    return NULL;
}

bool isInsideFOV(int x, int y) {

    float circle_x = g_screenWidth / 2;
    float circle_y = g_screenHeight / 2;
    float rad = MasterBool.aimbotFOV;
    return (x - circle_x) * (x - circle_x) + (y - circle_y) * (y - circle_y) <= rad * rad;
}

Vector3 cSubtract(Vector3 src, Vector3 dst)
{
    Vector3 diff;
    diff.X = src.X - dst.X;
    diff.Y = src.Y - dst.Y;
    diff.Z = src.Z - dst.Z;
    return diff;
}

float cMagnitude(Vector3 vec)
{
    return sqrtf(vec.X*vec.X + vec.Y*vec.Y + vec.Z*vec.Z);
}

float cClamp(float value, float min, float max)
{
    if (value < min)
        value = min;
    else if (value > max)
        value = max;
    return value;
}

float CalculateDistance(Vector3 src, Vector3 dst)
{
    Vector3 diff = cSubtract(src, dst);
    return cMagnitude(diff);
}

float Vector3Distance(const Vector3& a, const Vector3& b)
{
    float dx = a.X - b.X;
    float dy = a.Y - b.Y;
    float dz = a.Z - b.Z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}
#include <vector>

std::vector<void*> GetAllVisibleEnemies()
{
    std::vector<void*> enemies;

    void* GameFacade = *(void**) getRealOffset(pAddress.GameFacade);
    if (!GameFacade) return enemies;  // empty vector

    void* MatchGame = *(void**)((uint64_t)GameFacade + pAddress.StaticClass);
    if (!MatchGame) return enemies;

    void* ClassMatchGame = *(void**)((uint64_t)MatchGame + pAddress.CurrentMatchGame);
    if (!ClassMatchGame) return enemies;

    void* current_match = *(void**)((uint64_t)ClassMatchGame + pAddress.m_Match);
    if (!current_match) return enemies;

    uint32_t matchStatus = *(uint32_t*)((uint64_t)current_match + pAddress.LICPHHNNPPF);
    if (matchStatus != 1) return enemies; // Not in live match

    void* LocalPlayer = Current_Local_Player();
    if (!LocalPlayer) return enemies;

    void* LocalHead = TransformNode(*(void**)((uint64_t)LocalPlayer + pAddress.HeadTF));
    if (!LocalHead) return enemies;

    Vector3 LocalPosition = Transform_INTERNAL_GetPosition(LocalHead);
    float localX = LocalPosition.X;
    float localY = LocalPosition.Y;
    float localZ = LocalPosition.Z;

    auto* MonoPlayer = *(System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o**)((uint64_t)current_match + pAddress.DictionaryEntities);
    if (!MonoPlayer) return enemies;

    COW_GamePlay_Player_array* players = MonoPlayer->valueSlots;
    if (!players) return enemies;

    int playerCount = players->max_length;
    if (playerCount <= 1) return enemies;

    for (int i = 0; i < playerCount; ++i)
    {
        void* enemy = players->m_Items[i];

        if (!enemy || enemy == LocalPlayer) continue;

        if (!IsStreamerVisible(enemy) || IsDieing(enemy) || IsLocalTeammate(enemy) || GetHp(enemy) <= 0)
            continue;

        enemies.push_back(enemy);
    }

    return enemies;
}

void *GetEnemyInsideFOV()
{

    float MaxDist = 9999.0f;
    void *closestEnemy = nullptr;
    void *GameFacade = *(void **) getRealOffset(pAddress.GameFacade);
    if (GameFacade != nullptr) {
        void *MatchGame = *(void **) ((uint64_t) GameFacade + pAddress.StaticClass);
        if (MatchGame != nullptr) {
            void *ClassMatchGame = *(void **) ((uint64_t) MatchGame + pAddress.CurrentMatchGame);
            if (ClassMatchGame != nullptr) {
                void *current_match = *(void **) ((uint64_t) ClassMatchGame + pAddress.m_Match);
                if (current_match != nullptr) {
                    auto matchStatus = *(uint32_t *) ((uint64_t) current_match + pAddress.LICPHHNNPPF);
                    if (matchStatus == 1) {
                        void *CurrentLocalPlayer = Current_Local_Player();
                        if (CurrentLocalPlayer != nullptr) {
                            System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o *MonoPlayer = *(System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o **)((uint64_t) current_match + pAddress.DictionaryEntities);
                            if (MonoPlayer != nullptr) {
                                COW_GamePlay_Player_array *players = MonoPlayer->valueSlots;
                                if (players != nullptr) {
                                    int countagempartida = players->max_length;
                                    if (countagempartida != 1) {
                                        for (int i = 0; i < countagempartida; ++i) {
                                            if (players->m_Items[i] != nullptr &&players->m_Items[i] != CurrentLocalPlayer) {
                                                if (IsStreamerVisible(players->m_Items[i]) && !IsDieing(players->m_Items[i]) && !IsLocalTeammate(players->m_Items[i]) && GetHp(players->m_Items[i]) > 0) {
                                                    void *HeadTF = TransformNode(*(void **) ((uint64_t) players->m_Items[i] +pAddress.HeadTF));
                                                    if (HeadTF != nullptr) {
                                                        Vector3 currentLocation = Transform_INTERNAL_GetPosition(HeadTF);
                                                        Vector3 WorldToScreenHead = WorldToScreenPoint(currentLocation);

                                                        if (WorldToScreenHead.Z >= 0.01f) {
                                                            Vector3 v2Middle = Vector3((float) (g_screenWidth / 2),(float) (g_screenHeight / 2));
                                                            Vector3 v2Loc = Vector3(WorldToScreenHead.X,WorldToScreenHead.Y);
                                                            float Distance = (float) CalculateDistance(v2Middle, v2Loc);
                                                            if (isInsideFOV((int) WorldToScreenHead.X,(int) WorldToScreenHead.Y)) {
                                                                if (Distance < MaxDist) {
                                                                    closestEnemy = players->m_Items[i];
                                                                    MaxDist = Distance;
                                                                }
                                                            }
                                                        }

                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return closestEnemy;

}


struct DamageInfo2_o {
    void *klass;
    void *monitor;
    int32_t DBLBLKADCNP;
    int32_t KENBMOOEHBG;
    monoString* JANPNJIFOJJ;
    bool NNNADMOFPIE;
    COW_GamePlay_IHAAMHPPLMG_o DHGCIEKPBFA;
    void* GPBDEDFKJNA;
    int32_t PIAMIOFEBKF;
    Vector3 CNEICNJFGLM;
    Vector3 HECJHKEDFEB;
    Vector3 JNLGFLFLBHO;
    uint8_t ACAKHEABPEJ;
    bool MJIHLDJNHLF;
    int32_t LOKIMAEAPCB;
    monoDictionary<uint8_t*, void **> *FHLFLAHCIBN;
};

uint32_t CFFPIACECIG(COW_GamePlay_IHAAMHPPLMG_o IDNEFEOPGIF)
{
    return ((uint32_t (*)(COW_GamePlay_IHAAMHPPLMG_o))getRealOffset(pAddress.CFFPIACECIG))(IDNEFEOPGIF);
}

COW_GamePlay_IHAAMHPPLMG_o GetplayerID(void *_this)
{
    return ((COW_GamePlay_IHAAMHPPLMG_o (*)(void *))getRealOffset(pAddress.GetplayerID))(_this);
}
monoList<float *> *LCLHHHKFCFP(void *Weapon,void *CAGCICACKCF,void *HFBDJJDICLN,bool LDGHPOPPPNL,DamageInfo2_o *DamageInfo)
{
    return ((monoList<float *> * (*)(void*,void*,void*,bool,DamageInfo2_o*))getRealOffset(pAddress.LCLHHHKFCFP))(Weapon,CAGCICACKCF,HFBDJJDICLN,LDGHPOPPPNL,DamageInfo);
}

int32_t Player_TakeDamage(void *Player, int32_t p_damage, COW_GamePlay_IHAAMHPPLMG_o PlayerID, DamageInfo2_o *DamageInfo, int32_t WeaponDataID, Vector3 FirePos, Vector3 TargetPos, monoList<float *> *CheckParams, void *p_idk1, int32_t p_idk2) {
    return ((int32_t (*)(void *, int32_t, COW_GamePlay_IHAAMHPPLMG_o, DamageInfo2_o *, int32_t, Vector3, Vector3, monoList<float *> *, void *, uint32_t))getRealOffset(pAddress.Player_TakeDamage))(Player, p_damage, PlayerID, DamageInfo, WeaponDataID, FirePos, TargetPos, CheckParams, p_idk1, p_idk2);
}


void Syns_SwapWeapon(void *LocalPlayer)
{
    void *WeaponOnHand = GetWeaponOnHand(LocalPlayer);
    if (WeaponOnHand == nullptr) return;

    void *Class_RUDP_Pointer = *(void **)getRealOffset(0xA54C1B4);

    if (Class_RUDP_Pointer != nullptr)
    {
        typedef void* (*t_new_obj)(void*);
        auto il2cpp_new_obj = (t_new_obj)getRealOffset(0x10563F4);
        void* RUDP_Obj = il2cpp_new_obj(Class_RUDP_Pointer);

        if (RUDP_Obj != nullptr)
        {
            *(uint32_t*)((uintptr_t)RUDP_Obj + 0xC) = CFFPIACECIG(GetplayerID(LocalPlayer));
            *(uint32_t*)((uintptr_t)RUDP_Obj + 0x10) = *(uint32_t*)((uintptr_t)WeaponOnHand + 0x8);
            GameFacade_Send(108, RUDP_Obj, 2, 0);
        }
    }
    else
    {
        int v9 = rand();
        SwapWeapon1(LocalPlayer, v9 % 5, 1);
    }
}
bool (*OriginalFunction)();
bool HookedFunction() {
    return true;
}

void ApplyHook() {
    static bool hookApplied = false;
    if (MasterBool.Aimkill && !hookApplied) {
        void* targetFunction = (void*)getRealOffset(pAddress.HookedFunction);
        DobbyHook(targetFunction, (void*)&HookedFunction, (void **)&OriginalFunction);
        hookApplied = true;
    }
}


void Syns_SwapWeaponV(void *LocalPlayer)
{
    void *WeaponOnHand = GetWeaponOnHand(LocalPlayer);
    if (WeaponOnHand != nullptr) {
        void *Class_RUDP_CHANGE_INVENTORY_ON_HAND_c = *(void **)getRealOffset(pAddress.S2C_WeaponSwitch);
        if (Class_RUDP_CHANGE_INVENTORY_ON_HAND_c == nullptr) {
            int max = 5;
            SwapWeapon1(LocalPlayer, rand() % max, 1);
        }
        if (Class_RUDP_CHANGE_INVENTORY_ON_HAND_c != nullptr) {
            auto RUDP_CHANGE_INVENTORY_ON_HAND = ((void * (*)(void *))getRealOffset(pAddress.il2cpp_new_object))(Class_RUDP_CHANGE_INVENTORY_ON_HAND_c);
            if (RUDP_CHANGE_INVENTORY_ON_HAND) {
                *(uint32_t*)((uint64_t)RUDP_CHANGE_INVENTORY_ON_HAND + 0xc) = CFFPIACECIG(GetplayerID(LocalPlayer));
                *(uint32_t*)((uint64_t)RUDP_CHANGE_INVENTORY_ON_HAND + 0x10) = *(uint32_t*)((uint64_t)WeaponOnHand + 0x8);
                GameFacade_Send(108, (GCommon_UDPClientMessageBase_o *)RUDP_CHANGE_INVENTORY_ON_HAND, 2, 0);
            }
        }
    }
    return;

}

void StartAimKill(void* targetEnemy)
{
    if (MasterBool.Aimkilltpv2 || !MasterBool.Aimkill || targetEnemy == nullptr) return;

    void *LocalPlayer = Current_Local_Player();
    if (LocalPlayer != NULL) {
        void *weaponOnHand = GetWeaponOnHand(LocalPlayer);
        if (weaponOnHand != nullptr)
        {

            static bool s_Il2CppMethodIntialized;
            if (!s_Il2CppMethodIntialized)
            {
                ((void (*)(void *,void*))getRealOffset(pAddress.SetStartDamage))(weaponOnHand, *(void**)((uint64_t)LocalPlayer + pAddress.HitObjInfoWeapon));
                ((void* (*)(void *))getRealOffset(pAddress.DamageS2c))(LocalPlayer);
                s_Il2CppMethodIntialized = true;
            }


            if (targetEnemy != nullptr)
            {

                void *ObjectPool = *(void **)((uintptr_t)LocalPlayer + pAddress.HitObjInfoWeapon);
                if(ObjectPool != nullptr)
                {

                    Syns_SwapWeaponV(LocalPlayer);
                    ((void* (*)(void *, void *))getRealOffset(pAddress.StartFiring))(LocalPlayer, weaponOnHand);
                    int WeaponID = GetWeapon(weaponOnHand);
                    auto baseDamage = GetDamage(weaponOnHand);
                    auto playerID = GetplayerID(LocalPlayer);
                    auto playerID2 = GetplayerID(targetEnemy);
                    void *HeadTF = TransformNode(*(void **) ((uint64_t) targetEnemy + pAddress.HeadTF));
                    Vector3 m_Head = Transform_INTERNAL_GetPosition(HeadTF);

                    void *HeadTF2 = TransformNode(*(void **) ((uint64_t) LocalPlayer + pAddress.HeadTF));
                    Vector3 m_HeadLocal = Transform_INTERNAL_GetPosition(HeadTF2);
                    Vector3 LocalPlayerPos = CameraPosition(LocalPlayer);


                    auto DamageS2c = (message_CHDLJFJCPFN_o *)((void* (*)(void *))getRealOffset(pAddress.DamageS2c))(LocalPlayer);
                    if (DamageS2c)
                    {

                        void *Class_message_DamageInfo_c = *(void **)getRealOffset(pAddress.DamageInfoClass);
                        if (Class_message_DamageInfo_c)
                        {

                            auto DamageInfo = (DamageInfo2_o *)((void * (*)(void *))getRealOffset(pAddress.il2cpp_new_object))(Class_message_DamageInfo_c);
                            if (DamageInfo)
                            {

                                *(int*)((char*)DamageInfo + 0x8) = baseDamage;
                                *(int*)((char*)DamageInfo + 0xC) = 1;
                                *(void**)((char*)DamageInfo + 0x30) = weaponOnHand;
                                *(COW_GamePlay_IHAAMHPPLMG_o *)((char*)DamageInfo + 0x18) = playerID;
                                void *JEEIBOEGGPD = *(void**)((uint64_t)LocalPlayer + pAddress.HitObjInfoWeapon);
                                *(void**)((uint64_t)JEEIBOEGGPD + string2Offset(OBFUSCATE("0xc"))) = get_gameObject(get_HeadCollider(targetEnemy));
                                *(void**)((uint64_t)JEEIBOEGGPD + string2Offset(OBFUSCATE("0x10"))) = get_HeadCollider(targetEnemy);
                                *(int*)((uint64_t)JEEIBOEGGPD + 0x50) = 1;
                                monoList<float *> *CheckParametros = LCLHHHKFCFP(GetWeaponOnHand(LocalPlayer),GKHECDLGAJA(LocalPlayer,*(void**)((uint64_t)LocalPlayer + pAddress.HitObjInfoWeapon)),get_HeadCollider(targetEnemy),false,DamageInfo);

                                Player_TakeDamage(targetEnemy, baseDamage, playerID, DamageInfo, WeaponID, m_HeadLocal, m_Head, CheckParametros, CheckParametros, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}


void ApplyHookk() {
    static bool hookApplied = false;
    if (MasterBool.Aimkill360 && !hookApplied) {
        void* targetFunction = (void*)getRealOffset(pAddress.HookedFunction);
        DobbyHook(targetFunction, (void*)&HookedFunction, (void **)&OriginalFunction);
        hookApplied = true;

    }
}

void AimKillStart360(void* targetVivo, void* wepeaon)
{
    if(MasterBool.Aimkilltpv2) return;
    if (MasterBool.Aimkill360) {
        ApplyHook();

        void *LocalPlayer = Current_Local_Player();
        if (LocalPlayer != NULL) {
            void *weaponOnHand = nullptr;
            weaponOnHand = wepeaon;
            if (weaponOnHand != nullptr) {

                void *ObjectPool = *(void **) ((uintptr_t) LocalPlayer + pAddress.HitObjInfoWeapon);
                if (ObjectPool != nullptr) {

                    static bool s_Il2CppMethodIntialized;
                   // if (!s_Il2CppMethodIntialized) {

                        ((void (*)(void *, void *)) getRealOffset(pAddress.SetStartDamage))(weaponOnHand, ObjectPool);
                        ((void* (*)(void *))getRealOffset(pAddress.DamageS2c))(LocalPlayer);
                        s_Il2CppMethodIntialized = true;
                   // }

                    void *targetEnemy = nullptr;
                    targetEnemy = targetVivo;

                    if (targetEnemy != nullptr) {

                       // Syns_SwapWeapon(LocalPlayer);
                        ((void *(*)(void *, void *)) getRealOffset(pAddress.StartFiring))(LocalPlayer, weaponOnHand);
                        int WeaponID = GetWeapon(weaponOnHand);// *(uint32_t*)((uint64_t)*(void**)((uint64_t)weaponOnHand + 0x64) + 0xA4);
                        *(bool *) ((uintptr_t) LocalPlayer + 0x63C) = false;
                        *(bool *) ((uintptr_t) targetEnemy + 0x63C) = false;
                        auto baseDamage = GetDamage(weaponOnHand);//GetDamage(weaponOnHand);
                        auto playerID = GetplayerID(LocalPlayer);
                        auto playerID2 = GetplayerID(targetEnemy);
                        void *HeadTF = TransformNode(*(void **) ((uint64_t) targetEnemy + pAddress.HeadTF));
                        Vector3 m_Head = Transform_INTERNAL_GetPosition(HeadTF);

                        void *HeadTF2 = TransformNode(*(void **) ((uint64_t) LocalPlayer + pAddress.HeadTF));
                        Vector3 m_HeadLocal = Transform_INTERNAL_GetPosition(HeadTF2);
                        Vector3 LocalPlayerPos = CameraPosition(LocalPlayer);

                        auto DamageS2c = (message_CHDLJFJCPFN_o *)((void* (*)(void *))getRealOffset(pAddress.DamageS2c))(LocalPlayer);
                        if (DamageS2c)
                        {
                        auto damagerWeaponDynamicInfo = (DamageInfo2_o *) ((void *(*)(void *)) getRealOffset(pAddress.il2cpp_new_object))(*(void **) getRealOffset(0xA5484A8));
                        if (damagerWeaponDynamicInfo) {

                            void *Class_message_DamageInfo_c = *(void **) getRealOffset(pAddress.DamageInfoClass);
                            if (Class_message_DamageInfo_c) {

                                auto DamageInfo = (DamageInfo2_o *) ((void *(*)(void *)) getRealOffset(pAddress.il2cpp_new_object))(Class_message_DamageInfo_c);
                                if (DamageInfo) {

                                    *(COW_GamePlay_IHAAMHPPLMG_o * )((uintptr_t) DamageInfo + 0x18) = playerID;
                                    *(int *) ((uintptr_t) DamageInfo + 0x8) = baseDamage;
                                    *(int *) ((uintptr_t) DamageInfo + 0xC) = 1;
                                    *(bool *) ((uintptr_t) DamageInfo + 0x14) = true;//unknown
                                    *(bool *) ((uintptr_t) DamageInfo + 0x5E) = true;//unknown
                                    *(void **) ((uintptr_t) DamageInfo +0x30) = weaponOnHand; //Class Weapon
                                    *(Vector3 *) ((uintptr_t) DamageInfo + 0x38) = m_HeadLocal;
                                    *(Vector3 *) ((uintptr_t) DamageInfo + 0x44) = m_Head;//Hitpos

                                    *(void **) ((uint64_t) ObjectPool + 0xc) = get_gameObject(get_HeadCollider(targetVivo));
                                    *(void **) ((uint64_t) ObjectPool + 0x10) = get_HeadCollider(targetVivo);
                                    *(int *) ((uint64_t) ObjectPool + 0x50) = 1;

                                    auto AceWall = *(monoDictionary<uint8_t *, void **> **) ((uintptr_t) ObjectPool + 0x6C);
                                    if (AceWall) {

                                        *(monoDictionary<uint8_t *, void **> **) ((uintptr_t) DamageInfo + 0x64) = AceWall;
                                        *(byte * )((uintptr_t) DamageInfo + 0x5C) = *(byte * )((uintptr_t) ObjectPool + 0x68);//unknown
                                        *(Vector3 *) ((uintptr_t) DamageInfo +0x50) = *(Vector3 *) ((uintptr_t) ObjectPool +0x20);
                                    }

                                    auto WeaponData = *(void **) ((uintptr_t) weaponOnHand + 0x64);
                                    if (WeaponData) {

                                        *(int *) ((uintptr_t) DamageInfo + 0x34) = *(int *) ((uintptr_t) WeaponData + 0xA4);
                                    }

                                    monoList<float *> *CheckParametros = LCLHHHKFCFP(GetWeaponOnHand(LocalPlayer),GKHECDLGAJA(LocalPlayer, ObjectPool),get_HeadCollider(targetEnemy), false, DamageInfo);

                                    Player_TakeDamage(targetEnemy, baseDamage, playerID, DamageInfo,WeaponID, m_HeadLocal, m_Head,CheckParametros, damagerWeaponDynamicInfo, 0);
                                }
                            }
                        }
                        }
                    }
                }
            }
        }
    }
    return;
}





void Telekillkk(void* targetVivo)
{

    if (MasterBool.telehack)
    {
        void *LocalPlayer = Current_Local_Player();
        if (LocalPlayer != NULL) {
            void *weaponOnHand = GetWeaponOnHand(LocalPlayer);
            if (weaponOnHand != nullptr)
            {

                void* targetEnemy = targetVivo;

                if (targetEnemy != nullptr)
                {
                    if (MasterBool.telehack && targetEnemy != nullptr && LocalPlayer != nullptr) {
                        // Get transforms
                        void* enemyRoot = *(void**)((uintptr_t)targetEnemy + pAddress.PesTF);  // Root bone
                        if (!enemyRoot) return;

                        void* enemyTransform = *(void**)((uintptr_t)enemyRoot + 0x8);  // TransformNode
                        if (!enemyTransform) return;

                        void* enemyTransformObj = *(void**)((uintptr_t)enemyTransform + 0x8);
                        if (!enemyTransformObj) return;

                        void* enemyMatrix = *(void**)((uintptr_t)enemyTransformObj + 0x20);
                        if (!enemyMatrix) return;

                        void* playerRoot = *(void**)((uintptr_t)LocalPlayer + pAddress.PesTF);  // Local root bone
                        if (!playerRoot) return;

                        void* playerTransform = *(void**)((uintptr_t)playerRoot + 0x8);
                        if (!playerTransform) return;

                        void* playerTransformObj = *(void**)((uintptr_t)playerTransform + 0x8);
                        if (!playerTransformObj) return;

                        void* playerMatrix = *(void**)((uintptr_t)playerTransformObj + 0x20);
                        if (!playerMatrix) return;

                        Vector3 localPosition = *(Vector3*)((uintptr_t)playerMatrix + 0x80);  // Get real root pos
                        Vector3 enemyPosition = *(Vector3*)((uintptr_t)enemyMatrix + 0x80);

                        float distance = Vector3Distance(enemyPosition, localPosition);
                        if (distance <= 10.0f) {
                            *(Vector3*)((uintptr_t)enemyMatrix + 0x80) = localPosition;  // Teleport
                        }

                        //Speed Hack
                        /*void* timeService = *(void**)((uintptr_t)currentGame + 0x10); // GameTimer
                        if (!timeService) return;

                        // Set higher FixedDeltaTime (faster game)
                        *(float*)((uintptr_t)timeService + 0x24) = 0.065f; // FixedDeltaTime*/
                    }



                }
            }
        }
    }


    return;
}



void ForceAutoSwitchReliable(void* LocalPlayer) {


    if (MasterBool.autoswitch && MasterBool.enableESP)
    {
        static int lastSlot = 2;
        static int frameCounter = 0;

        const int switchDelay = 6;

        if (++frameCounter < switchDelay)
            return;  // wait until delay complete

        frameCounter = 0;

        void* weaponOnHand = GetWeaponOnHand(LocalPlayer);
        if (!weaponOnHand) return;

        int newSlot = (lastSlot == 1) ? 2 : 1;

        SwapWeapon(LocalPlayer, newSlot, 1);
        lastSlot = newSlot;
    }

}
void dwonplayerloop() {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();

    // ✅ 1 switch every 20ms (50 times/second) — FAST but not game-breaking
    long long elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count();
    if (elapsed < 45) return;
    last = now;

    void* localPlayer = Current_Local_Player();
    if (localPlayer == nullptr) return;

    ForceAutoSwitchReliable(localPlayer); // ✅ Fast reliable call

    if (localPlayer != nullptr) {
        auto allEnemies = GetAllVisibleEnemies();
        for (void* ClosestEnemy : allEnemies) {
            if (ClosestEnemy != nullptr) {

                void *LocalPlayer = Current_Local_Player();
                if (MasterBool.downplayer && ClosestEnemy != nullptr) {
                    Vector3 gotten = Transform_INTERNAL_GetPosition(
                            Component_get_transform(LocalPlayer));
                    Vector3 enemyPos = Transform_INTERNAL_GetPosition(
                            Component_get_transform(ClosestEnemy));

                    float realDistance = sqrt(pow(enemyPos.X - gotten.X, 2) +
                                              pow(enemyPos.Y - gotten.Y, 2) +
                                              pow(enemyPos.Z - gotten.Z, 2));

                    if (realDistance < 150.0f) {
                        gotten.Y -= 0.4f;
                        enemyPos.Y -= 1.9f;

                        Transform_set_position(
                                Component_get_transform(LocalPlayer), gotten);

                        Transform_set_position(
                                Component_get_transform(ClosestEnemy), enemyPos);

                    }
                }
            }
        }

    }
}
void SuperFastAutoSwitchLoop() {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();

    // ✅ 1 switch every 20ms (50 times/second) — FAST but not game-breaking
    long long elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - last).count();
    if (elapsed < 40) return;
    last = now;

    void *localPlayer = Current_Local_Player();
    if (localPlayer == nullptr) return;

    ForceAutoSwitchReliable(localPlayer); // ✅ Fast reliable call

}

void ApplyAimKillToAllEnemies(void* LocalPlayer) {
    void* GameFacade = *(void**) getRealOffset(pAddress.GameFacade);
    if (!GameFacade) return;

    void* MatchGame = *(void**) ((uint64_t) GameFacade + pAddress.StaticClass);
    if (!MatchGame) return;

    void* ClassMatchGame = *(void**) ((uint64_t) MatchGame + pAddress.CurrentMatchGame);
    if (!ClassMatchGame) return;

    void* current_match = *(void**) ((uint64_t) ClassMatchGame + pAddress.m_Match);
    if (!current_match) return;

    auto matchStatus = *(uint32_t*)((uint64_t) current_match + pAddress.LICPHHNNPPF);
    if (matchStatus != 1) return;

    System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o* MonoPlayer = *(System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o**)((uint64_t) current_match + pAddress.DictionaryEntities);
    if (!MonoPlayer) return;

    COW_GamePlay_Player_array* players = MonoPlayer->valueSlots;
    if (!players) return;

    int count = players->max_length;
    if (count <= 1) return;

    for (int i = 0; i < count; ++i) {
        void* enemy = players->m_Items[i];
        if (!enemy || enemy == LocalPlayer) continue;
        if (!IsStreamerVisible(enemy) || IsDieing(enemy) || IsLocalTeammate(enemy) || GetHp(enemy) <= 0) continue;

        void* enemyTransform = Component_get_transform(enemy);
        if (!enemyTransform) continue;



        // Aimkillrotate - make them rotate
        if (MasterBool.Aimkillrotatev3) {

            // Static angle value to keep rotating every frame
            static float spinAngle = 0.0f;
            spinAngle += 122.0f;  // Rotation speed (higher = faster) 15.0f
            if (spinAngle >= 360.0f) spinAngle = 0.0f;

            // Center point where enemy will rotate around (its original position)
            Vector3 centerPos = Transform_INTERNAL_GetPosition(enemyTransform);

            // Radius of circular motion
            float radius = 3.0f;//5.0f

            // Create new rotated position using sin/cos
            Vector3 newPos;
            newPos.X = centerPos.X + radius * cosf(spinAngle * 3.14159f / 180.0f);
            newPos.Z = centerPos.Z + radius * sinf(spinAngle * 3.14159f / 180.0f);
            newPos.Y = centerPos.Y + 0.7f + 0.06f; // Fly slightly up

            // Apply new position (enemy flies and orbits)
            Transform_set_position(enemyTransform, newPos);
        }


    }
}



static float get_Range(void *pthis)
{
    return ((float (*)(void *))getRealOffset(pAddress.get_Range))(pthis);
}
bool isEnemyInRangeWeapon(void *player, void *enemy, void* weapon)
{
    if (player != nullptr && enemy != nullptr && weapon != nullptr)
    {
        void *HeadTF = TransformNode(*(void **) ((uint64_t) enemy + pAddress.HeadTF));
        void *HeadTF2 = TransformNode(*(void **) ((uint64_t) player + pAddress.HeadTF));
        Vector3 EnemyHeadPosition = Transform_INTERNAL_GetPosition(HeadTF);
        Vector3 PlayerHeadPosition = Transform_INTERNAL_GetPosition(HeadTF2);
        float distance = Vector3::Distance(PlayerHeadPosition, EnemyHeadPosition);
        float range = get_Range(weapon);

        if (distance <= range) {
            return true;
        }
    }
    return false;
}
bool fastSwitchPatched = false; // global or static variable to track patch state

void FastSwitch() {

//    void *GameFacade = *(void **) getRealOffset(0xA545028);
//    if (GameFacade != nullptr)
//    {
//        void *MatchGame = *(void **) ((uint64_t) GameFacade + pAddress.StaticClass);
//        if (MatchGame != nullptr)
//        {
//            if (MasterBool.fastswitch && !fastSwitchPatched)
//            {
//                *(float *) ((uintptr_t) MatchGame + 0x43C) = 0.0f;
//                fastSwitchPatched = true;
//            }
//            else if(!MasterBool.fastswitch && fastSwitchPatched)
//            {
//                *(float *) ((uintptr_t) MatchGame + 0x43C) = 1.0f;
//                fastSwitchPatched = false;
//            }
//        }
//    }
    if (Current_Local_Player() != nullptr && MasterBool.fastswitch) {
        float *fASTSWITCH = (float *)((uint64_t)Current_Local_Player() +  0x4BC);
        if(fASTSWITCH != nullptr){
            *fASTSWITCH = 0.0f;
        }

    }
}

Vector3 MarkedLoc()
{
    void* GameFacade = *(void**)getRealOffset(pAddress.GameFacade);
    if (!GameFacade) return Vector3::Zero();

    void* StaticGameFacade = *(void**)((uint64_t)GameFacade + pAddress.StaticClass);
    if (!StaticGameFacade) return Vector3::Zero();

    void* CurrentGame = *(void**)((uint64_t)StaticGameFacade + 0x0);
    if (!CurrentGame) return Vector3::Zero();

    void* GameScene = *(void**)((uint64_t)CurrentGame + 0x8); //protected UIBaseScene m_UIScene;
    if (!GameScene) return Vector3::Zero();

    void* BigMapRoot = *(void**)((uint64_t)GameScene + 0x1E4); //protected UIBigMapController m_BigMapCtrl;
    if (!BigMapRoot) return Vector3::Zero();

    void* MapContent = *(void**)((uint64_t)BigMapRoot + 0x50); //protected UIMapContentController m_MapContentCtrl;
    if (!MapContent) return Vector3::Zero();

    void* LocalMapMark = *(void**)((uint64_t)MapContent + 0x88); //private UIHudPlayerMarkController m_LocalMapMarkController;
    if (!LocalMapMark) return Vector3::Zero();

    Vector3 MarkPos = *(Vector3*)((uint64_t)LocalMapMark + 0x54); //private Vector3 m_pos;
    return MarkPos;
}

#include <thread>
#include <chrono>
void FlyInitializer() {
    if (MasterBool.flyinit) {

        void* enemyRoot = *(void**)((uintptr_t)Current_Local_Player() + 0x1178);
        void* enemyRootv = *(void**)((uintptr_t)enemyRoot + 0xC);
        int32_t pos = *(int32_t *)((uintptr_t) enemyRootv + 0x8);
        if(pos != 1) {
            *(int32_t *) ((uintptr_t) enemyRootv + 0x8) = 1;
        }
        MasterBool.flyinit = false;
    }
}

void FlyInitializerV() {
    if (MasterBool.flyhackop) {

        void* enemyRoot = *(void**)((uintptr_t)Current_Local_Player() + 0x1178);
        void* enemyRootv = *(void**)((uintptr_t)enemyRoot + 0xC);
        int32_t pos = *(int32_t *)((uintptr_t) enemyRootv + 0x8);
        if(pos == 1) {
            *(int32_t *) ((uintptr_t) enemyRootv + 0x8) = 25;
            MasterBool.flyinit = false;
        }
    }
}



void ForceAutoSwitchReliable1(void* LocalPlayer) {
    if (MasterBool.AutoSwitchEnabled && MasterBool.enableESP) {
        static int lastSlot = 2;
        static int frameCounter = 0;

        if (++frameCounter < 2) return;  // Faster switching (was 5, now 2)
        frameCounter = 0;
        void *weaponOnHand = GetWeaponOnHand(LocalPlayer);
        if (!weaponOnHand) return;
        int newSlot = (lastSlot == 1) ? 2 : 1;
        SwapWeapon(LocalPlayer, newSlot, 1);
        lastSlot = newSlot;
    }
}

void SuperFastAutoSwitchLoop1() {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();
    long long elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - last).count();
    if (elapsed < 26) return;
    last = now;
    void *localPlayer = Current_Local_Player();
    if (localPlayer == nullptr) return;
    ForceAutoSwitchReliable1(localPlayer);
}

void* lockedSilentAimTarget = nullptr;

// Pull Enemy V2 - Aggressively pull enemies out of cover onto firing line
static std::map<uint64_t, Vector3> pullEnemyV2OriginalPositions;
static uint64_t pullEnemyV2CurrentTargetAddr = 0;
static float pullEnemyV2Time = 0.0f;
static bool wasFiring = false;
static auto lastPullEnemyV2Call = std::chrono::steady_clock::now();

void ApplyPullEnemyV2()
{
    if (!MasterBool.PullEnemyV2Enabled)
    {
        wasFiring = false;
        pullEnemyV2Time = 0.0f;
        pullEnemyV2OriginalPositions.clear();
        pullEnemyV2CurrentTargetAddr = 0;
        return;
    }

    // Throttle execution based on PullEnemyV2TickMs
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastPullEnemyV2Call).count();
    if (elapsed < MasterBool.PullEnemyV2TickMs)
    {
        return;
    }
    lastPullEnemyV2Call = now;

    void* localPlayer = Current_Local_Player();
    if (localPlayer == nullptr)
    {
        wasFiring = false;
        return;
    }

    // Check if firing (sAim1)
    uint32_t isFiringValue = *(uint32_t*)((uint64_t)localPlayer + pAddress.IsFiring);
    bool isFiring = (isFiringValue != 0);

    // Detect when firing just started (instant pull trigger)
    bool firingJustStarted = isFiring && !wasFiring;
    wasFiring = isFiring;

    if (isFiring)
    {
        // Find best target by FOV and distance (prioritize closest to crosshair)
        void* bestTarget = nullptr;
        float closestDist = FLT_MAX;
        float screenCenterX = (float)(g_screenWidth / 2.0f);
        float screenCenterY = (float)(g_screenHeight / 2.0f);

        void* GameFacade = *(void**)getRealOffset(pAddress.GameFacade);
        if (GameFacade != nullptr)
        {
            void* MatchGame = *(void**)((uint64_t)GameFacade + pAddress.StaticClass);
            if (MatchGame != nullptr)
            {
                void* ClassMatchGame = *(void**)((uint64_t)MatchGame + pAddress.CurrentMatchGame);
                if (ClassMatchGame != nullptr)
                {
                    void* current_match = *(void**)((uint64_t)ClassMatchGame + pAddress.m_Match);
                    if (current_match != nullptr)
                    {
                        auto matchStatus = *(uint32_t*)((uint64_t)current_match + pAddress.LICPHHNNPPF);
                        if (matchStatus == 1)
                        {
                            System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o* MonoPlayer = *(System_Collections_Generic_Dictionary_IHAAMHPPLMG__Player__o**)((uint64_t)current_match + pAddress.DictionaryEntities);
                            if (MonoPlayer != nullptr)
                            {
                                COW_GamePlay_Player_array* players = MonoPlayer->valueSlots;
                                if (players != nullptr)
                                {
                                    int playerCount = players->max_length;
                                    if (playerCount > 1)
                                    {
                                        Vector3 camPos = CameraPosition(localPlayer);

                                        for (int i = 0; i < playerCount; ++i)
                                        {
                                            void* enemy = players->m_Items[i];
                                            if (enemy == nullptr || enemy == localPlayer) continue;

                                            if (!IsStreamerVisible(enemy)) continue;
                                            if (IsDieing(enemy)) continue;
                                            if (IsLocalTeammate(enemy)) continue;
                                            if (GetHp(enemy) <= 0) continue;

                                            void* EnemyHeadTF = TransformNode(*(void**)((uint64_t)enemy + pAddress.HeadTF));
                                            if (EnemyHeadTF == nullptr) continue;

                                            Vector3 headPos = Transform_INTERNAL_GetPosition(EnemyHeadTF);
                                            Vector3 head2D = WorldToScreenPoint(headPos);

                                            if (head2D.X < 1 || head2D.Y < 1) continue;

                                            float dist3D = Vector3Distance(camPos, headPos);
                                            if (dist3D > MasterBool.PullEnemyV2MaxDistance) continue;

                                            float fovDist = sqrtf((head2D.X - screenCenterX) * (head2D.X - screenCenterX) + (head2D.Y - screenCenterY) * (head2D.Y - screenCenterY));
                                            if (fovDist > MasterBool.aimbotFOV) continue;

                                            if (fovDist < closestDist)
                                            {
                                                closestDist = fovDist;
                                                bestTarget = enemy;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        if (bestTarget != nullptr)
        {
            uint64_t targetAddr = (uint64_t)bestTarget;

            // Get root bone transform chain
            void* rootBone = *(void**)((uint64_t)bestTarget + pAddress.PesTF); // Root bone offset
            if (rootBone == nullptr) return;

            void* transformValue = *(void**)((uint64_t)rootBone + 0x8);
            if (transformValue == nullptr) return;

            void* transformObjPtr = *(void**)((uint64_t)transformValue + 0x8);
            if (transformObjPtr == nullptr) return;

            void* matrixPtr = *(void**)((uint64_t)transformObjPtr + 0x20);
            if (matrixPtr == nullptr) return;

            // Get current position
            Vector3 currentPos = *(Vector3*)((uint64_t)matrixPtr + 0x80);

            // Store original position if first time
            if (pullEnemyV2OriginalPositions.find(targetAddr) == pullEnemyV2OriginalPositions.end())
            {
                pullEnemyV2OriginalPositions[targetAddr] = currentPos;
            }

            Vector3 originalPos = pullEnemyV2OriginalPositions[targetAddr];

            // Get camera forward direction
            void* cameraTransform = Component_get_transform(get_main());
            if (cameraTransform == nullptr) return;

            Vector3 fireDirection = Transform_get_forward(cameraTransform);
            fireDirection = Vector3::Normalized(fireDirection);

            // Get camera position
            Vector3 camPos = CameraPosition(localPlayer);

            // Get enemy head position
            void* EnemyHeadTF = TransformNode(*(void**)((uint64_t)bestTarget + pAddress.HeadTF));
            if (EnemyHeadTF == nullptr) return;

            Vector3 headPos = Transform_INTERNAL_GetPosition(EnemyHeadTF);

            // Project enemy HEAD position on firing line for perfect bullet connection
            Vector3 toHead = headPos - camPos;
            float projLength = Vector3::Dot(toHead, fireDirection);
            Vector3 headLinePoint = camPos + fireDirection * projLength;

            // Calculate root bone position relative to head
            Vector3 headToRoot = currentPos - headPos;

            // Target position = head on firing line + root offset
            Vector3 idealRootPos = headLinePoint + headToRoot;

            // If firing just started, INSTANTLY pull to firing line (no smooth animation)
            Vector3 pulledPosition;
            if (firingJustStarted)
            {
                // Instant teleport to firing line when fire starts
                pulledPosition = idealRootPos;
                pullEnemyV2Time = 1.0f; // Set to max for instant effect
            }
            else
            {
                // Aggressive smooth pull while firing
                pullEnemyV2Time += 0.08f; // Faster pull speed
                float pullProgress = (pullEnemyV2Time * (MasterBool.PullEnemyV2Strength * 2.0f) > 1.0f) ? 1.0f : pullEnemyV2Time * (MasterBool.PullEnemyV2Strength * 2.0f);

                // Enhanced lerp with easing for smoother but faster pull
                float easedProgress = pullProgress * pullProgress * (3.0f - 2.0f * pullProgress); // Smoothstep
                pulledPosition = Vector3::Lerp(currentPos, idealRootPos, easedProgress);
            }

            // Keep Y axis close to original (prevent floating)
            float yAdjust = currentPos.Y - idealRootPos.Y;
            if (fabsf(yAdjust) > 0.5f)
            {
                // Only adjust Y if difference is significant (cover situations)
                pulledPosition.Y = currentPos.Y * 0.7f + idealRootPos.Y * 0.3f;
            }
            else
            {
                pulledPosition.Y = idealRootPos.Y;
            }

            // Limit max pull distance (XZ only) - increased limit for pulling out of cover
            float origX = originalPos.X;
            float origZ = originalPos.Z;
            float pulledX = pulledPosition.X;
            float pulledZ = pulledPosition.Z;
            float distance = sqrtf((pulledX - origX) * (pulledX - origX) + (pulledZ - origZ) * (pulledZ - origZ));
            float maxDistance = 25.0f; // Increased from 15.0f to pull enemies further out of cover

            if (distance > maxDistance)
            {
                // Limit pull but still allow significant movement
                float dirX = pulledX - origX;
                float dirZ = pulledZ - origZ;
                float len = sqrtf(dirX * dirX + dirZ * dirZ);
                if (len > 0.0001f)
                {
                    dirX /= len;
                    dirZ /= len;
                    pulledPosition.X = origX + dirX * maxDistance;
                    pulledPosition.Z = origZ + dirZ * maxDistance;
                }
            }

            // Write position aggressively for instant response
            *(Vector3*)((uint64_t)matrixPtr + 0x80) = pulledPosition;
            pullEnemyV2CurrentTargetAddr = targetAddr;
        }
    }
    else
    {
        // Reset pull timer when not firing
        if (wasFiring)
        {
            pullEnemyV2Time = 0.0f;
        }

        // Restore all positions when not firing
        for (auto it = pullEnemyV2OriginalPositions.begin(); it != pullEnemyV2OriginalPositions.end(); ++it)
        {
            uint64_t addr = it->first;
            Vector3 orig = it->second;

            void* enemy = (void*)addr;
            if (enemy == nullptr) continue;

            void* rootBone = *(void**)((uint64_t)enemy + pAddress.PesTF);
            if (rootBone == nullptr) continue;

            void* transformValue = *(void**)((uint64_t)rootBone + 0x8);
            if (transformValue == nullptr) continue;

            void* transformObjPtr = *(void**)((uint64_t)transformValue + 0x8);
            if (transformObjPtr == nullptr) continue;

            void* matrixPtr = *(void**)((uint64_t)transformObjPtr + 0x20);
            if (matrixPtr == nullptr) continue;

            *(Vector3*)((uint64_t)matrixPtr + 0x80) = orig;
        }

        // Clear positions map only after a delay to prevent flicker
        if (!wasFiring)
        {
            pullEnemyV2OriginalPositions.clear();
            pullEnemyV2CurrentTargetAddr = 0;
            pullEnemyV2Time = 0.0f;
        }
    }
}

inline float Length(const Vector3& v)
{
    return sqrtf(v.X * v.X + v.Y * v.Y + v.Z * v.Z);
}
inline Vector3 Normalize(const Vector3& v)
{
    float len = Length(v);
    if (len < 0.0001f)
        return Vector3(0, 0, 0);

    return Vector3(
            v.X / len,
            v.Y / len,
            v.Z / len
    );
}

inline Vector3 Cross(const Vector3& a, const Vector3& b)
{
    return Vector3(
            a.Y * b.Z - a.Z * b.Y,
            a.Z * b.X - a.X * b.Z,
            a.X * b.Y - a.Y * b.X
    );
}
static Vector3 WorldUp = Vector3(0, 1, 0);

inline Vector3 GetRightFromForward(const Vector3& forward)
{
    return Normalize(Cross(WorldUp, forward));
}

float FlyUp,FlySpeed = 20.00f;
float HUNTERDADYX = 0.0f;
float HUNTERDADYZ = 0.0f;
void *HUNTERDADY = nullptr;
int HUNTERDADYY = 0;
void FlyHack(void* LocalPlayer) {
    if(MasterBool.FLYHACKEXPL) {
        void *MyPhsXData = *(void**)((uintptr_t)LocalPlayer + 0x1178);

        if (MyPhsXData) {
            // Speed control
            float speed = FlySpeed / 5.0f;

            // --- INSTANT HEIGHT LOGIC ---
            // Agar FlyUp ON hai, toh VSpeed (0x28) aur Velocity.Y (0x34) ko high boost do
            if (FlyUp > 1.0f) {
                *(float *) ((uintptr_t) MyPhsXData + 0x28) = 50.0f; // Instant Vertical Boost
                *(float *) ((uintptr_t) MyPhsXData + 0x34) = 25.0f; // Physics Velocity Y-axis push
            } else {
                // Jab FlyUp band ho, toh gravity normal karne ke liye zero karo
                *(float *) ((uintptr_t) MyPhsXData + 0x34) = 0.0f;
            }

            void* transform = Component_get_transform(LocalPlayer);
            Vector3 SavePosition = Transform_INTERNAL_GetPosition(transform);

            // Forward movement logic using Camera
            Vector3 camForward = GetForward(Component_get_transform(Camera_main()));

            // Glitch Remove: Hum MovingDirection (0x10) ko touch nahi karenge, direct Transform use karenge
            Vector3 FlyPos = SavePosition + (camForward * speed);

            bool isFiring = *(bool *)((uintptr_t) LocalPlayer + pAddress.IsFiring);

            if (isFiring || get_IsSighting(LocalPlayer)) {
                // Lock position during firing to prevent desync
                Transform_set_position(transform, Vector3(HUNTERDADYX, HUNTERDADYY, HUNTERDADYZ));
            } else {
                float targetY = SavePosition.Y;

                // Instant Height Adjustment: 2 sec se kam mein upar le jaane ke liye multiplier badha diya
                if (FlyUp > 1.0f) targetY += (FlyUp * 0.5f);

                Vector3 finalPos = Vector3(FlyPos.X, targetY, FlyPos.Z);
                Transform_set_position(transform, finalPos);

                // Update sync variables
                HUNTERDADYX = finalPos.X;
                HUNTERDADYY = finalPos.Y;
                HUNTERDADYZ = finalPos.Z;
            }
        }
    }
}
bool (*orig_IsIgnoreHighFalling)(void *Player);
bool hook_IsIgnoreHighFalling(void *Player) {
    if (FlyUp > 1) {
        void *LocalPlayer = Current_Local_Player();
        if (LocalPlayer) {
            if (Player == LocalPlayer) {
                return true;
            }
        }
    }
    return orig_IsIgnoreHighFalling(Player);
}

bool (*orig_IsPoseFallingHigh)(void *Player);
bool hook_IsPoseFallingHigh(void *Player) {
    if (FlyUp > 1) {
        void *LocalPlayer = Current_Local_Player();
        if (LocalPlayer) {
            if (Player == LocalPlayer) {
                return true;
            }
        }
    }
    return orig_IsPoseFallingHigh(Player);
}


std::chrono::steady_clock::time_point last_update_time = std::chrono::steady_clock::now();

GCommon_AnimationRuntimeHandle_o *(*GetCurrentRunningHandler)(GCommon_AnimationSystemComponent_o *Instance,int32_t layerIndex);
GCommon_AnimationRuntimeHandle_o *_GetCurrentRunningHandler(GCommon_AnimationSystemComponent_o *Instance,int32_t layerIndex)
{
    ApplyPullEnemyV2();
    FastSwitch();
    dwonplayerloop();
    SuperFastAutoSwitchLoop1();

    if (Instance != nullptr) {
        if (MasterBool.enableESP) {
            std::chrono::steady_clock::time_point current_time = std::chrono::steady_clock::now();
            auto elapsed_time = std::chrono::duration_cast<std::chrono::milliseconds>(current_time - last_update_time).count();

            if (elapsed_time > 50) {

                void *LocalPlayer = Current_Local_Player();
                if (LocalPlayer != nullptr) {

                    FlyHack(LocalPlayer);

                    FlyInitializer();
                    if (elapsed_time > 200) {
                        FlyInitializerV();
                    }

                    if(MasterBool.mapateleport){
                        Transform_set_position(Component_get_transform(LocalPlayer), MarkedLoc());
                    }

                    ApplyAimKillToAllEnemies(LocalPlayer);

                    void *ClosestEnemy = GetEnemyInsideFOV();
                    if (ClosestEnemy != nullptr) {

                        void *weaponOnHand = GetWeaponOnHand(LocalPlayer);

                        if (MasterBool.Aimkilltp && ClosestEnemy != nullptr) {
                            Vector3 gotten = Transform_INTERNAL_GetPosition(Component_get_transform(LocalPlayer));
                            Vector3 enemyPos = Transform_INTERNAL_GetPosition(Component_get_transform(ClosestEnemy));

                            float realDistance = sqrt(pow(enemyPos.X - gotten.X, 2) +
                                                      pow(enemyPos.Y - gotten.Y, 2) +
                                                      pow(enemyPos.Z - gotten.Z, 2));

                            if (realDistance < 6.0f) {
                                Vector3 coord = gotten;
                                Transform_set_position(Component_get_transform(ClosestEnemy), coord);

                            }
                        }
                        if (MasterBool.Aimkilltpv2) {
                            Vector3 gotten = Transform_INTERNAL_GetPosition(Component_get_transform(LocalPlayer));
                            Vector3 enemyPos = Transform_INTERNAL_GetPosition(Component_get_transform(ClosestEnemy));

                            float realDistance = sqrt(pow(enemyPos.X - gotten.X, 2) +
                                                      pow(enemyPos.Y - gotten.Y, 2) +
                                                      pow(enemyPos.Z - gotten.Z, 2));

                            if (realDistance < 200.0f) {
                                Vector3 coord;
                                coord.X = enemyPos.X;
                                coord.Y = enemyPos.Y;
                                coord.Z = enemyPos.Z + 1.5f;

                                Transform_set_position(Component_get_transform(LocalPlayer), coord);
                            }

                        }
                        if (MasterBool.TeleBeta && ClosestEnemy != nullptr) {
                            Vector3 myPos = Transform_INTERNAL_GetPosition(Component_get_transform(LocalPlayer));
                            Vector3 enemyPos = Transform_INTERNAL_GetPosition(Component_get_transform(ClosestEnemy));

                            float distance = sqrt(
                                    pow(enemyPos.X - myPos.X, 2) +
                                    pow(enemyPos.Y - myPos.Y, 2) +
                                    pow(enemyPos.Z - myPos.Z, 2)
                            );

                            if (distance < 200.0f) {
                                // Direction vector from you to enemy
                                Vector3 direction;
                                direction.X = enemyPos.X - myPos.X;
                                direction.Y = enemyPos.Y - myPos.Y;
                                direction.Z = enemyPos.Z - myPos.Z;

                                // Normalize the direction
                                float length = sqrt(direction.X * direction.X + direction.Y * direction.Y + direction.Z * direction.Z);
                                if (length != 0) {
                                    direction.X /= length;
                                    direction.Y /= length;
                                    direction.Z /= length;
                                }

                                // Move you to a position 1 meter away from the enemy
                                Vector3 newMyPos;
                                newMyPos.X = enemyPos.X - direction.X * 1.0f;
                                newMyPos.Y = enemyPos.Y - direction.Y * 1.0f;
                                newMyPos.Z = enemyPos.Z - direction.Z * 1.0f;

                                Transform_set_position(Component_get_transform(LocalPlayer), newMyPos);
                            }
                        }

                        if(MasterBool.climbup) {
                            std::vector<void*> enemies = GetAllVisibleEnemies();
                            if (!enemies.empty()) {
                                // Static angle value to keep rotating every frame - shared for all enemies
                                static float spinAngle = 0.0f;
                                spinAngle += 122.0f;  // Rotation speed (higher = faster)
                                if (spinAngle >= 360.0f) spinAngle = 0.0f;

                                // Shake all enemies together (up to 4)
                                for (size_t i = 0; i < enemies.size() && i < 4; ++i) {
                                    void* enemy = enemies[i];
                                    if (enemy != nullptr) {
                                        auto enemyTransform = Component_get_transform(enemy);
                                        if (enemyTransform != nullptr) {
                                            // Center point where enemy will rotate around (its original position)
                                            Vector3 centerPos = Transform_INTERNAL_GetPosition(enemyTransform);

                                            // Radius of circular motion - slightly increased from Normal (4.0f -> 5.0f)
                                            float radius = 5.0f;

                                            // Create new rotated position using sin/cos
                                            Vector3 newPos;
                                            newPos.X = centerPos.X + radius * cosf(spinAngle * 3.14159f / 180.0f);
                                            newPos.Z = centerPos.Z + radius * sinf(spinAngle * 3.14159f / 180.0f);
                                            newPos.Y = centerPos.Y + 0.3f; // Small up movement (0.3f) - slightly above original Y

                                            // Apply new position (all enemies shake together)
                                            Transform_set_position(enemyTransform, newPos);
                                        }
                                    }
                                }
                            }
                        }

                        if (MasterBool.Aimkillrotate && ClosestEnemy != nullptr) {
                            auto enemyTransform = Component_get_transform(ClosestEnemy);

                            // Static angle value to keep rotating every frame
                            static float spinAngle = 0.0f;
                            spinAngle += 122.0f;  // Rotation speed (higher = faster) 15.0f
                            if (spinAngle >= 360.0f) spinAngle = 0.0f;

                            // Center point where enemy will rotate around (its original position)
                            Vector3 centerPos = Transform_INTERNAL_GetPosition(enemyTransform);

                            // Radius of circular motion
                            float radius = 4.0f;//5.0f

                            // Create new rotated position using sin/cos
                            Vector3 newPos;
                            newPos.X = centerPos.X + radius * cosf(spinAngle * 3.14159f / 180.0f);
                            newPos.Z = centerPos.Z + radius * sinf(spinAngle * 3.14159f / 180.0f);
                            newPos.Y = centerPos.Y + 0.01f; // Fly slightly up

                            // Apply new position (enemy flies and orbits)
                            Transform_set_position(enemyTransform, newPos);
                        }
                        if (MasterBool.Aimkillrotatev2 && ClosestEnemy != nullptr) {
                            auto enemyTransform = Component_get_transform(ClosestEnemy);

                            // Keep spin value
                            static float spinAngle = 0.0f;
                            spinAngle += 122.0f;
                            if (spinAngle >= 360.0f) spinAngle = 0.0f;

                            Vector3 centerPos = Transform_INTERNAL_GetPosition(enemyTransform);
                            Vector3 orbitPos;
                            float radius = 3.6f;

                            orbitPos.X = centerPos.X + radius * cosf(spinAngle * 3.14159f / 180.0f);
                            orbitPos.Z = centerPos.Z + radius * sinf(spinAngle * 3.14159f / 180.0f);
                            orbitPos.Y = centerPos.Y + 0.8f;

                            Transform_set_position(enemyTransform, orbitPos);

                        }

                        if (weaponOnHand != nullptr) {
                            if (isEnemyInRangeWeapon(LocalPlayer, ClosestEnemy, weaponOnHand)) {

                                if(isVisible_Aimbot(ClosestEnemy)) {

                                    StartAimKill(ClosestEnemy);
                                }
                            }
                        }
                    }




                    //ALL ENEMY 360
                    auto allEnemies = GetAllVisibleEnemies();

                    for (void* ClosestEnemys : allEnemies) {

                        if (ClosestEnemys != nullptr) {
                            void *weaponOnHand = GetWeaponOnHand(LocalPlayer);

                            static bool flyActive = false;
                            static bool flyWasActive = false;
                            static Vector3 originalPos;
                            auto tf = Component_get_transform(LocalPlayer);
                            Vector3 pos = Transform_INTERNAL_GetPosition(tf);
                            if (MasterBool.flyhack && ClosestEnemy != nullptr)
                            {
                                if (!flyActive) {
                                    originalPos = pos;
                                    pos.Y -= 3.4f;
                                    Transform_set_position(tf, pos);
                                    flyActive = true;
                                }
                                else
                                {
                                    pos.Y = originalPos.Y - 3.4f;
                                    Transform_set_position(tf, pos);
                                }
                                flyWasActive = true;
                            }
                            else if (flyWasActive)
                            {
                                Transform_set_position(tf, originalPos);
                                flyActive = false;
                                flyWasActive = false;
                            }


                            if (weaponOnHand != nullptr) {
                                if (isEnemyInRangeWeapon(LocalPlayer, ClosestEnemy, weaponOnHand)) {
                                    if (isVisible_Aimbot(ClosestEnemys)) {
                                        AimKillStart360(ClosestEnemys,weaponOnHand);
                                    }
                                }
                            }
                        }
                    }

                }
                last_update_time = std::chrono::steady_clock::now();
            }

            return GetCurrentRunningHandler(Instance, layerIndex);
        }
    }
    return GetCurrentRunningHandler(Instance,layerIndex);
}



struct My_Patches {
    MemoryPatch TX999;
}TX999;


bool (*Old_Physics$$Raycast)(Vector3, Vector3, UnityEngine_RaycastHit_o *hitInfo, float, int32_t);
bool New_Physics$$Raycast(Vector3 origin, Vector3 direction,UnityEngine_RaycastHit_o *hitInfo, float maxDistance, int32_t layerMask) {
    if (MasterBool.enableESP) {
        if(MasterBool.upplayerx) {
            void *closestEnemy = GetEnemyInsideFOV();
            if (closestEnemy != NULL) {
                Vector3 gotten = Transform_INTERNAL_GetPosition(
                        Component_get_transform(closestEnemy));

                // Initialize a new coordinate vector with the enemy's current position
                Vector3 coord(0, 0, 0);
                coord.X = gotten.X;
                coord.Y = gotten.Y;
                coord.Z = gotten.Z;

                // Adjust to Y coordinate by adding 1.0f
                //coord.Y += 1.7f;//coord.Y += 1.2f; 2 buga muito

                coord.Y += 0.1f + 0.03f;//coord.Y += 1.2f;

                // Defina a nova posição do inimigo
                Transform_set_position(Component_get_transform(closestEnemy), coord);
            }
        }
    }
    return Old_Physics$$Raycast(origin, direction, hitInfo, maxDistance, layerMask);
}

bool (*NoBUlletTractOriginal)(void* weapon, COW_GamePlay_MADMMIICBNN_o *hitInfo);
bool NoBUlletTract(void* weapon, COW_GamePlay_MADMMIICBNN_o *hitInfo) {
    if (MasterBool.enableESP)
    {
        if(MasterBool.NoBulletTracking) {
            void *LocalPlayer = Current_Local_Player();
            if (LocalPlayer != nullptr) {
                void *weaponOnHand = GetWeaponOnHand(LocalPlayer);
                if (weaponOnHand != nullptr) {
                    auto ClosestEnemys = GetEnemyInsideFOV();
                    if (ClosestEnemys != nullptr) {

                        if (isVisible_Aimbot(ClosestEnemys)) {
                            void *HeadTF = TransformNode(
                                    *(void **) ((uint64_t) ClosestEnemys + pAddress.HeadTF));
                            Vector3 EnemayHead = Transform_INTERNAL_GetPosition(HeadTF);

                            void *HeadTF2 = TransformNode(
                                    *(void **) ((uint64_t) LocalPlayer + pAddress.HeadTF));
                            Vector3 LocalHead = Transform_INTERNAL_GetPosition(HeadTF2);

                            auto HeadCollider = get_HeadCollider(ClosestEnemys);

                            *(void **) ((uint64_t) hitInfo + 0xC) = get_gameObject(
                                    HeadCollider);
                            *(void **) ((uint64_t) hitInfo + 0x10) = HeadCollider;
                            *(Vector3 *) ((uint64_t) hitInfo + 0x14) = EnemayHead;
                            *(Vector3 *) ((uint64_t) hitInfo + 0x20) = EnemayHead;
                            *(int *) ((uint64_t) hitInfo + 0x44) =  GetDamage(weaponOnHand);
                            float v19 = EnemayHead.X - LocalHead.X;
                            float dy = EnemayHead.Y - LocalHead.Y;
                            float dz = EnemayHead.Z - LocalHead.Z;

                            float v21 = sqrtf(v19 * v19 + dy * dy + dz * dz);

                            Vector3 direction = {0, 0, 0};
                            if (v21 > 0.001f)  // zero division avoid
                            {
                                direction.X = v19 / v21;
                                direction.Y = dy / v21;
                                direction.Z = dz / v21;
                            }

                            *(Vector3 *) ((uint64_t) hitInfo + 0x2C) = direction;

                            *(Vector3 *) ((uint64_t) hitInfo + 0x38) = LocalHead;
                            *(Vector3 *) ((uint64_t) hitInfo + 0x5C) = LocalHead;
                            *(int *) ((uint64_t) hitInfo + 0x68) = 0;
                            *(int *) ((uint64_t) hitInfo + 0x50) = 1;
                            *(bool *) ((uint64_t) hitInfo + 0x58) = false;
                        }
                    }
                }
            }
        }
    }
    return NoBUlletTractOriginal(weapon, hitInfo);
}
struct HitObjectInfo {
    void *klass;
    void *monitor;
    bool m_IsInPool;
    void *HitObject;
    void *HitCollider;
    Vector3 HitLocation;
    Vector3 HitNormal;
    Vector3 RayDir;
    Vector3 StartPosition;
    int32_t Damage;
    float Distance;
    int32_t ActorLayer;
    int32_t HitGroup;
    void *HitPhysicMaterial;
    bool IgnoreHappens;
    bool ViewBlocked;
    struct Vector3 OrigStartPosition;
    uint8_t SpecialHitType;
    uint32_t SpecialHitLevelObjID;
};

int (*old_NoBulletTrack)(void *, HitObjectInfo *);
int NoBulletTrack(void *ist, HitObjectInfo *HitObject) {
    if (MasterBool.NoBulletTracking) {
        if (HitObject != nullptr) {
            void *local_player = Current_Local_Player();
            if (local_player != NULL) {
                void *WeaponHand = GetWeaponOnHand(local_player);

                auto ClosestEnemys = GetEnemyInsideFOV();
                if (ClosestEnemys != nullptr)
                {
                    if (isEnemyInRangeWeapon(local_player, ClosestEnemys, WeaponHand)) {

                        if (isVisible_Aimbot(ClosestEnemys)) {
                            Vector3 EnemyLocation;
                            //  if (SetDamage == 1) {
                            EnemyLocation = GetHeadPosition(ClosestEnemys);
                            // } else if (SetDamage == 0) {
                            //    EnemyLocation = GetHipPosition(ClosestEnemys);
                            // }
                            Vector3 PlayerLocation = CameraPosition(local_player);
                            HitObject->Damage = GetDamage(WeaponHand);
                            HitObject->HitObject = get_gameObject(HeadColli(ClosestEnemys));
                            HitObject->HitCollider = HeadColli(ClosestEnemys);
                            HitObject->HitLocation = EnemyLocation;
                            HitObject->HitNormal = EnemyLocation;
                            HitObject->RayDir = Vector3::Normalized(PlayerLocation - EnemyLocation);
                            HitObject->StartPosition = PlayerLocation;
                            HitObject->OrigStartPosition = PlayerLocation;
                            HitObject->SpecialHitType = 0;
                            HitObject->HitGroup = 1;
                            HitObject->IgnoreHappens = false;
                            HitObject->ViewBlocked = false;
                        }
                    }
                }

            }
        }

    }
    return old_NoBulletTrack(ist, HitObject);
}



bool(*MedikitRun)(bool* instance);
bool _MedikitRun(bool* instance) {
    if (MasterBool.medikitrun && MasterBool.enableESP ) {
        return false;
    }
    return MedikitRun(instance);
}

bool(*DoubleGun)(bool* instance);
bool _DoubleGun(bool* instance) {
    if (MasterBool.doublegun && MasterBool.enableESP ) {
        return true;
    }
    return DoubleGun(instance);
}


bool(*IsSwimSurf)(bool* instance);
bool _IsSwimSurf(bool* instance) {
    if (MasterBool.cameraup && MasterBool.enableESP ) {
        static const unsigned char result[] = { 0x01, 0x00, 0xA0, 0xE3, 0x1E, 0xFF, 0x2F, 0xE1 };
        return result;
    }
    return IsSwimSurf(instance);
}

bool(*SpeedBypass)(bool* instance);
bool _SpeedBypass(bool* instance) {
    if (MasterBool.speedhackjoy && MasterBool.enableESP ) {
        static const unsigned char result[] = { 0x01, 0x00, 0xA0, 0xE3, 0x1E, 0xFF, 0x2F, 0xE1 };
        return result;
    }
    return SpeedBypass(instance);
}


bool(*SpeedHack)(bool* instance);
bool _SpeedHack(bool* instance) {
    if (MasterBool.speedhackjoy && MasterBool.enableESP ) {
        static const unsigned char result[] = { 0x01, 0x00, 0xA0, 0xE3, 0x1E, 0xFF, 0x2F, 0xE1 };
        return result;
    }
    return SpeedHack(instance);
}

bool (*ResetGuest)(bool* instance);
bool _ResetGuest(bool* instance)
{
    if (MasterBool.resetguest && MasterBool.enableESP) {
        static const unsigned char result[] = { 0x01, 0x00, 0xA0, 0xE3, 0x1E, 0xFF, 0x2F, 0xE1 };
        return *(bool*)result; // Modified to return a boolean
    }
    return ResetGuest(instance);
}

int (*orig_PlayerNetwork_TakeDamage)(void *_this, int32_t baseDamage, COW_GamePlay_IHAAMHPPLMG_o damager, void *damageInfo, int32_t weaponDataID, Vector3 firePos, Vector3 hitPos, monoList<float> checkParams, void *damagerWeaponDynamicInfo, uint32_t damagerVehicleID);
int hook_PlayerNetwork_TakeDamage(void *_this, int32_t baseDamage, COW_GamePlay_IHAAMHPPLMG_o damager, void *damageInfo, int32_t weaponDataID, Vector3 firePos, Vector3 hitPos, monoList<float> checkParams, void *damagerWeaponDynamicInfo, uint32_t damagerVehicleID) {
    if (_this != NULL && MasterBool.aimbody)
    {
        if (damageInfo != NULL) {
            *(int *)((long) damageInfo + 0xC) = 1;
            hitPos = GetHeadPosition(_this);
        }
    }
    return orig_PlayerNetwork_TakeDamage(_this, baseDamage, damager, damageInfo, weaponDataID, firePos, hitPos, checkParams, damagerWeaponDynamicInfo, damagerVehicleID);
}


#define lbil2cpp(address, original, backup)  DobbyHook((void *)getRealOffset(address), (void *)original, (void **)&backup)
#define lbunity(address, original, backup)  DobbyHook((void *)getRealOffsetUnity(address), (void *)original, (void **)&backup)

void *pthreadcreate(void *arg) {

    while (true) {


        if (getRealOffset(0) != 0) {

            lbil2cpp(0x1502E68,hook_IsPoseFallingHigh,orig_IsPoseFallingHigh);
            lbil2cpp(0x15E2CA8,hook_IsIgnoreHighFalling,orig_IsIgnoreHighFalling);
            lbil2cpp(pAddress.SetStartDamage,NoBUlletTract,NoBUlletTractOriginal);
            lbil2cpp(pAddress.ResetGuest, _ResetGuest, ResetGuest);
            lbil2cpp(pAddress.GetCurrentRunningHandler, _GetCurrentRunningHandler, GetCurrentRunningHandler);
            lbil2cpp(0x14F07EC, _MedikitRun, MedikitRun);//public Boolean IsMoving()
            lbil2cpp(0x47A4AC4, _MedikitRun, MedikitRun);//private Void OnPreparationNewCancel(Object[] param) { }
            lbil2cpp(pAddress.SpeedBypass, _SpeedBypass, SpeedBypass);
            lbil2cpp(pAddress.SpeedHack, _SpeedHack, SpeedHack);
            lbil2cpp(0x15165D0, _IsSwimSurf, IsSwimSurf);//public Boolean get_IsSwimSurf()
            lbil2cpp(pAddress.Player_TakeDamage, hook_PlayerNetwork_TakeDamage, orig_PlayerNetwork_TakeDamage);//public override Int32 TakeDamage(Int32 baseDamage, PlayerID damager, DamageInfo damageInfo, Int32 weaponDataID, Vector3 firePos, Vector3 hitPos, List`1 checkParams, WeaponDynamicInfo damagerWeaponDynamicInfo, UInt32 vehicleDataID) { }
            DobbyHook((void *)getRealOffset(pAddress.Raycast), (void*)New_Physics$$Raycast, (void **)&Old_Physics$$Raycast);
            pthread_exit(0);
        }

    }
    return NULL;
}
bool hookEnabled = false;





__attribute__((constructor))
void initializer() {

    pthread_t ptid12;
    pthread_create(&ptid12, nullptr, pthreadcreate, nullptr);

    pthread_t ptid1;
    pthread_create(&ptid1, nullptr, CreateServer, nullptr);


}