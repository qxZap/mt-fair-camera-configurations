// Fair Camera Configurations -- no see-through vehicle view, as plugins\mt_plugin_FairCameraConfigurations.dll.
//
// The view list is native (build of 16 Nov 2026: NextCameraMode exe+5a51d70, SetCameraMode exe+5af6d40), no asset
// holds it, so no pak can change it. EVehicleCameraMode: 0 Trail, 1 TrailLong, 2 Cockpit, 3 CockpitNoSteel (the body
// is hidden), 4.. Stationary, Orbit, FlyBy, AutoCinematic. Mode 3 gets in by two roads only:
//   C             NextCameraMode(Cockpit) returns 3 -> it takes mode 3's own exit (Trail, or Orbit where that had it)
//   saved setting MotorTownUserSettings.VehicleCameraMode, read back at two sites -> clamped to Cockpit
// All three or none: with only some of them a player would be half in vanilla.
// The local camera only: nothing is replicated and nothing is needed on a server.

#include "../include/mt_plugin.hpp"

using namespace mt;

static DWORD WINAPI run(LPVOID) {
    // case 0: mov cl,1; jmp | case 1: mov cl,2; jmp | case 2: mov cl,3; jmp | case 3: movzx eax,r8b; neg al; sbb cl,cl; and cl,5
    auto next = find_sig("80 F9 06 77 ?? 0F B6 C1 41 8B 84 82 ?? ?? ?? ?? 49 03 C2 FF E0 "
                         "B1 01 EB ?? B1 02 EB ?? B1 03 EB ?? 41 0F B6 C0 F6 D8 1A C9 80 E1 05");
    // movzx edx,[settings+mode]; mov rcx,rbx; cmp dl,3; cmova edx,esi; xor r9d,r9d; xor r8d,r8d; call SetCameraMode
    auto restore = find_sig("0F B6 90 ?? ?? 00 00 48 8B CB 80 FA 03 0F 47 D6 45 33 C9 45 33 C0 E8");
    // movzx edx,[settings+mode]; cmp dl,3; cmova edx,r15d; jmp; movzx edx,[vehicle+mode]
    auto enter = find_sig("0F B6 90 ?? ?? 00 00 80 FA 03 41 0F 47 D7 EB 07 0F B6 93");
    if (next.size() != 1 || restore.size() != 1 || enter.size() != 1) {
        MT_LOG("the game's camera code was not found (%d/%d/%d matches) -- left vanilla",
               (int)next.size(), (int)restore.size(), (int)enter.size());
        return 0;
    }

    uint8_t skip[2] = {0xEB, 0x02};                                 // jmp to case 3
    uint8_t clamp[7] = {0x80, 0xFA, 0x02, 0x76, 0x02, 0xB2, 0x02};  // cmp dl,2; jbe +2; mov dl,2
    uint8_t load[16] = {0x8A, 0x90};  // mov dl,[settings+mode]: a byte shorter than movzx, the room the clamp needs
    if (!rd(restore[0] + 3, load + 2, 7)) { MT_LOG("the game's camera code cannot be read -- left vanilla"); return 0; }
    memcpy(load + 9, clamp, sizeof clamp);

    struct { uintptr_t at; const uint8_t* to; int n; uint8_t was[16]; } p[] = {
        {restore[0], load, sizeof load}, {enter[0] + 7, clamp, sizeof clamp}, {next[0] + 29, skip, sizeof skip}};
    for (auto& x : p)
        if (!rd(x.at, x.was, x.n)) { MT_LOG("the game's camera code cannot be read -- left vanilla"); return 0; }
    for (int i = 0; i < 3; i++)
        if (!api->patch_bytes(p[i].at, p[i].to, p[i].n)) {
            while (i--) api->patch_bytes(p[i].at, p[i].was, p[i].n);
            MT_LOG("the game's camera code cannot be written -- left vanilla");
            return 0;
        }
    MT_LOG("the see-through view is off: C cycles third person, far, first person");
    return 0;
}

extern "C" __declspec(dllexport) int PluginInit(const MtApi* a) {
    if (!attach(a)) return 1;
    if (iniDisabled(L"fair_camera_configurations.ini")) return 0;
    CloseHandle(CreateThread(nullptr, 0, run, nullptr, 0, nullptr));
    return 0;
}
