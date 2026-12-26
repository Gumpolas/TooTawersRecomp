/* testing: the processor watches one word of the game's memory (a debug register) and logs who writes a coordinate there. Only armed
 * by TT_SV50_HWATCH (versus_sv50.inc); nothing runs without it. Windows on x86-64 only: elsewhere it does nothing. */
#if defined(_WIN32) && defined(__x86_64__)
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
extern void tt_dbg(const char *f, ...);
static void *hw_at; static uint32_t *(*hw_ptr)(uint32_t); static volatile LONG hw_n; static HANDLE hw_th; static uint32_t *hw_esp; static int hw_jump; static float hw_last;
static LONG CALLBACK hw_veh(EXCEPTION_POINTERS *x)
{
    uint32_t v;
    if (x->ExceptionRecord->ExceptionCode != 0x80000004u || !(x->ContextRecord->Dr6 & 1u)) return EXCEPTION_CONTINUE_SEARCH;
    x->ContextRecord->Dr6 = 0; v = *(uint32_t *)hw_at;
    if (hw_jump) { float f = *(float *)hw_at, q = hw_last; hw_last = f; if ((f - q < 12.0f && q - f < 12.0f) || hw_n > 60) return EXCEPTION_CONTINUE_EXECUTION;
        tt_dbg("[HWJUMP] x %.1f -> %.1f\n", q, f); }
    if ((hw_jump || (v & 0x7FFFFFFFu) > 0x38000000u) && (v & 0x7FFFFFFFu) < 0x48000000u && InterlockedIncrement(&hw_n) <= 40) {
        uint32_t i, n = 0, o = 0; uint32_t *s = hw_ptr(*hw_esp); char t[600]; t[0] = 0;
        for (i = 0; i < 200u && n < 30u; ++i) if (s[i] >= 0x11000u && s[i] < 0x170000u) { o += (uint32_t)snprintf(t + o, sizeof t - o, " %X", s[i]); n++; }
        tt_dbg("[SV50HW] %08X written, exe +0x%llX, esp %08X |%s\n", v, (unsigned long long)(x->ContextRecord->Rip - (DWORD64)GetModuleHandleA(NULL)), *hw_esp, t);
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}
static DWORD WINAPI hw_set(LPVOID q)
{
    CONTEXT c; (void)q; memset(&c, 0, sizeof c); c.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    SuspendThread(hw_th);
    if (GetThreadContext(hw_th, &c)) { c.Dr0 = (DWORD64)hw_at; c.Dr7 = 1u | (0xDu << 16); SetThreadContext(hw_th, &c); }
    ResumeThread(hw_th);
    return 0;
}
void tt_hwatch(void *at, uint32_t *sp, uint32_t *(*ptr)(uint32_t))
{
    HANDLE h;
    if (hw_at) return;
    hw_at = at; hw_esp = sp; hw_ptr = ptr; AddVectoredExceptionHandler(1, hw_veh);
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &hw_th, 0, FALSE, DUPLICATE_SAME_ACCESS);
    h = CreateThread(NULL, 0, hw_set, NULL, 0, NULL); if (h) { WaitForSingleObject(h, 2000); CloseHandle(h); }
}
void tt_hwatch_jump(void *at, uint32_t *sp, uint32_t *(*ptr)(uint32_t)) { if (hw_at) return; hw_jump = 1; hw_last = *(float *)at; tt_hwatch(at, sp, ptr); }
#else
void tt_hwatch(void *at, uint32_t *sp, uint32_t *(*ptr)(uint32_t)) { (void)at; (void)sp; (void)ptr; }
void tt_hwatch_jump(void *at, uint32_t *sp, uint32_t *(*ptr)(uint32_t)) { (void)at; (void)sp; (void)ptr; }
#endif
