/* Runs the real checks of JoltPhysics.SA.asi on a bird that hovers, and on a person.
 *     test_jolt_birds <JoltPhysics.SA.asi> */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#define BIRD_TEST
#include "jolt_birds.c"
static uint8_t *jolt, ped[0x7C4]; static float matrix[18]; static uint32_t now_ms = 5000; static void *ignored; static int failed, checked;
static jmp_buf back;
static void at(uint32_t place, void *to) {
    DWORD old; uint8_t *code = jolt + place;
    VirtualProtect(code, 5, PAGE_EXECUTE_READWRITE, &old);
    code[0] = 0xE9; *(int32_t *)(code + 1) = (int32_t)((uint8_t *)to - (code + 5));
}
/* `place` has the address of a constant pointer to a variable of the game. */
static void set_pointer(uint32_t place, void *to) {
    DWORD old; void **pointer = *(void ***)(jolt + place);
    VirtualProtect(pointer, sizeof *pointer, PAGE_READWRITE, &old);
    *pointer = to;
}
static uint8_t __thiscall not_player(void *p) { (void)p; return 0; }
static uint8_t __cdecl nothing_below(void) { return 0; }
static uint8_t __cdecl yes(void) { return 1; }
static void __fastcall forget(int handle) { (void)handle; }
static int __cdecl person_is_checked(void *p) { (void)p; checked++; longjmp(back, 1); }
/* The two first arguments are in ecx and edx, and the caller removes the others from the stack. */
static int starts_fall(int handle) {
    int result, c = (int)ped, d = handle;
    __asm__ volatile("pushl $0\n pushl $1\n call *%3\n addl $8, %%esp" : "=a"(result), "+c"(c), "+d"(d) : "b"(jolt + 0x2034F0) : "memory", "cc", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4");
    return (uint8_t)result;
}
static void check(int ok, const char *what) { printf("%s  %s\n", ok ? "ok    " : "FAILED", what); failed += !ok; }
static LONG CALLBACK on_fault(EXCEPTION_POINTERS *e) {
    printf("FAILED  fault %08lX at %08lX, jolt %p, test %p\n", e->ExceptionRecord->ExceptionCode, e->ContextRecord->Eip, (void *)jolt, (void *)GetModuleHandleA(NULL));
    for (int i = 0; i < 40; i++) { uint32_t w = ((uint32_t *)e->ContextRecord->Esp)[i]; if (w - (uint32_t)jolt < 0x6E5000) printf("        jolt + %X\n", w - (uint32_t)jolt); }
    ExitProcess(3); }
static int goes_on(int model, float health) {
    *(int16_t *)(ped + 0x22) = (int16_t)model; *(float *)(ped + 0x540) = health; checked = 0;
    if (!setjmp(back)) ((void(__thiscall *)(void *))(void *)(jolt + 0x27A4E0))(ped);
    return checked;
}
int main(int argc, char **argv) {
    setvbuf(stdout, NULL, _IONBF, 0);
    if (argc < 2) return 2;
    AddVectoredExceptionHandler(1, on_fault);
    jolt = (uint8_t *)LoadLibraryExA(argv[1], NULL, DONT_RESOLVE_DLL_REFERENCES);
    if (!jolt) return 2;
    strcpy(g_log, "test_jolt_birds.log");
    /* the constructors did not run, so make the empty table of people in the air here */
    *(void **)(jolt + 0x3B916C) = jolt + 0x3B9184; *(uint32_t *)(jolt + 0x3B9170) = 1; *(float *)(jolt + 0x3B917C) = 1;
    set_pointer(0x3A9D0C, &now_ms); /* the time in the game */
    set_pointer(0x3A9D10, &ignored); /* the person that rays pass through */
    at(0x2A2C0, (void *)not_player); at(0x34F50, (void *)nothing_below); at(0x242A0, (void *)yes); at(0x2EA730, (void *)forget);
    at(0x30D7D0, (void *)malloc); at(0x55E68, (void *)memset);
    matrix[12] = 100; matrix[13] = 100; matrix[14] = 60;
    *(float **)(ped + 0x14) = matrix; *(uint32_t *)(ped + 0x18) = 1; *(float *)(ped + 0x4C) = -0.0067f; /* one frame of gravity */
    int falls = 0, ms = 0;
    for (; ms < 4000 && !falls; ms += 16, now_ms += 16)
        falls = starts_fall(0x1701);
    printf("        Jolt starts a fall for a bird that hovers after %.2f s\n", ms / 1000.0);
    check(falls, "a bird that hovers has a high fall in Jolt");
    at(0x2F360, (void *)person_is_checked); at(0x49340, (void *)nothing_below);
    check(goes_on(17977, 1) && goes_on(7, 100), "without the add-on, Jolt checks a bird and a person");
    check(install(jolt), "installed");
    int skipped = 1; for (int m = 15334; m <= 15337; m++) skipped &= !goes_on(m, 1);
    check(skipped && !goes_on(17977, 1), "Jolt leaves the five living birds alone");
    check(goes_on(17977, 0), "Jolt still checks a dead bird");
    check(goes_on(7, 100) && goes_on(7, 0) && goes_on(15333, 100) && goes_on(15338, 100), "Jolt still checks everyone else");
    printf("%d failed\n", failed);
    return failed;
}
