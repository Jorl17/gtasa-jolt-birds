/* AppRecipes.JoltBirds.asi 1.0.0: Jolt Physics leaves the living birds of Project Birds alone, in GTA San Andreas 1.0 US.
 *
 * The birds are people for the game. The bird script keeps them in the air with SET_CHAR_COORDINATES in every frame, and that clears
 * the flag that says that they stand on something. In Jolt Physics, a person who has been off the ground for a second with nothing in
 * the 3 m below them has a high fall. So flying birds became ragdolls, fell and died, because they have 1 health.
 *
 * Jolt checks everyone once per frame, and skips someone who has a parachute. We make it skip a living bird too. A bird that was shot
 * still becomes a ragdoll. */

#include <windows.h>
#include "plugin_log.h"
#include <stdint.h>
#include <string.h>

#define GAME_PROCESS_CALL 0x53E981u /* in Idle: call CGame::Process */
#define JOLT "JoltPhysics.SA.asi"
#define JOLT_BUILD 0x6ADF12BEu
#define SKIP_CALL 0x27A513u         /* in the check of one person: call the function that returns whether to skip them */
#define SKIP_FUNCTION 0x201EE0u

#define PED_MODEL(ped) (*(const int16_t *)((ped) + 0x22))
#define PED_HEALTH(ped) (*(const float *)((ped) + 0x540))
#define PED_DAMAGE_WEAPON(ped) (*(const int32_t *)((ped) + 0x760))

typedef uint8_t(__thiscall *SkipFunction)(uint8_t *ped);
typedef void(__cdecl *Function)(void);

static SkipFunction g_skip;
static char g_log[MAX_PATH];

static void log_line(const char *format, ...) {
    va_list args;
    va_start(args, format);
    plugin_log_v(g_log, format, args);
    va_end(args);
}

/* The models in "Project Birds/loader.txt". */
static int is_bird(const uint8_t *ped) {
    int model = PED_MODEL(ped);
    return model == 17977 || (model >= 15334 && model <= 15337);
}

/* Log what killed a bird, once for each bird. */
static void log_death(const uint8_t *ped) {
    static const uint8_t *last[8];
    static int next, logged;
    for (int i = 0; i < 8; i++)
        if (last[i] == ped) return;
    last[next++ % 8] = ped;
    if (logged < 40 && ++logged) log_line("A bird died, model %d, weapon %d (54 is a fall).", PED_MODEL(ped), PED_DAMAGE_WEAPON(ped));
}

static uint8_t __thiscall skip_hook(uint8_t *ped) {
    if (is_bird(ped)) {
        if (PED_HEALTH(ped) > 0) return 1;
        log_death(ped);
    }
    return g_skip(ped);
}

static void *replace_call(uint8_t *code, void *target) {
    DWORD protection;
    if (code[0] != 0xE8 || !VirtualProtect(code, 5, PAGE_EXECUTE_READWRITE, &protection)) return NULL;
    int32_t *offset = (int32_t *)(code + 1);
    void *old_target = code + 5 + *offset;
    *offset = (int32_t)((uint8_t *)target - (code + 5));
    VirtualProtect(code, 5, protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), code, 5);
    return old_target;
}

static int install(uint8_t *module) {
    if (!module) { log_line("Jolt Physics is not loaded: off."); return 0; }
    const IMAGE_NT_HEADERS32 *nt = (const IMAGE_NT_HEADERS32 *)(module + ((const IMAGE_DOS_HEADER *)module)->e_lfanew);
    const uint8_t *code = module + SKIP_CALL;
    if (nt->FileHeader.TimeDateStamp != JOLT_BUILD || code[0] != 0xE8 || code + 5 + *(const int32_t *)(code + 1) != module + SKIP_FUNCTION) {
        log_line("Jolt Physics is another build: off.");
        return 0;
    }
    g_skip = (SkipFunction)(void *)(module + SKIP_FUNCTION);
    if (!replace_call(module + SKIP_CALL, (void *)skip_hook)) return 0;
    log_line("1.0.0 on.");
    return 1;
}

#ifndef BIRD_TEST
static Function g_process;
static void process_hook(void) {
    static int started;
    if (!started) { started = 1; install((uint8_t *)GetModuleHandleA(JOLT)); }
    g_process();
}
BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(self);
        DWORD n = GetModuleFileNameA(self, g_log, MAX_PATH);
        char *dot = strrchr(g_log, '.');
        if (!n || n >= MAX_PATH || !dot) return TRUE;
        strcpy(dot, ".log");
        g_process = (Function)replace_call((uint8_t *)GAME_PROCESS_CALL, (void *)process_hook);
        if (!g_process) log_line("The call to CGame::Process is not where we expect it: off.");
    }
    return TRUE;
}
#endif
