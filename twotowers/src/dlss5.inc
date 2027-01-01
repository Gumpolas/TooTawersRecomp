/* The better lighting (shadows, bounced light, rays, reflections) and, on a GeForce RTX, DLSS 5 on top of it. Both are
 * optional folders beside the game; the game's own code is not touched. The game picks by itself:
 *   dlss5\     ReShade + the DLSS feeder + the neural addon: an NVIDIA RTX card and [DLSS5] enabled=1
 *   lighting\  ReShade + our own shaders only, nothing of NVIDIA's: any Direct3D 11 card ([Display] lighting=0: off)
 * Neither folder there: the game as it always was. */
static int s_dlss5_ready;
void tt_dlss5_notify_movie(int movie)
{
#if defined(_WIN32)
    typedef void (*Notify)(int);
    static Notify notify;
    if (!s_dlss5_ready) return;
    if (!notify) {
        HMODULE guard = GetModuleHandleW(L"tt_dlss5_guard.addon64");
        if (guard) notify = (Notify)(void *)GetProcAddress(guard, "TT_DLSS5_SetSceneState");
    }
    if (notify) notify(movie);
#else
    (void)movie;
#endif
}
#if defined(_WIN32)
static int tt_rtx_card(void)   /* an NVIDIA RTX among the cards with a screen or without (no DXGI here: ReShade must load its own first) */
{
    DISPLAY_DEVICEA d; DWORD i;
    for (i = 0; memset(&d, 0, sizeof d), d.cb = sizeof d, EnumDisplayDevicesA(NULL, i, &d, 0); i++)
        if (strstr(d.DeviceString, "NVIDIA") && strstr(d.DeviceString, "RTX")) return 1;
    return 0;
}
static int tt_reshade_load(const wchar_t *folder, const wchar_t *const *need, int n)
{
    wchar_t base[MAX_PATH], path[MAX_PATH + 80], *slash;
    DWORD got = GetModuleFileNameW(NULL, base, MAX_PATH);
    int i;
    if (!got || got >= MAX_PATH || !(slash = wcsrchr(base, L'\\'))) return 0;
    *slash = 0;
    for (i = 0; i < n; i++) {
        _snwprintf(path, MAX_PATH + 80, L"%ls\\%ls\\%ls", base, folder, need[i]);
        path[MAX_PATH + 79] = 0;
        if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) {
            if (i) fprintf(stderr, "[LIGHT] %ls: %ls is missing, not used.\n", folder, need[i]);
            return 0;
        }
    }
    {   /* where the HUD is ([Display] hud): the filter leaves its gauges and letters alone */
        char hud[32]; wchar_t now[8]; const wchar_t *want;
        GetPrivateProfileStringA("Display", "hud", "edges", hud, sizeof hud, g_ini_path);
        want = !_stricmp(hud, "centre") ? L"1" : L"0";
        _snwprintf(path, MAX_PATH + 80, L"%ls\\%ls\\TT_DLSS5.ini", base, folder);
        path[MAX_PATH + 79] = 0;
        GetPrivateProfileStringW(L"TT_Sombra.fx", L"TS_HudCentred", L"", now, 8, path);
        if (wcscmp(now, want)) WritePrivateProfileStringW(L"TT_Sombra.fx", L"TS_HudCentred", want, path);
    }
    /* ReShade keeps its compiled shaders here; without the folder it uses %TEMP%, which gets cleaned and makes the start slow again */
    _snwprintf(path, MAX_PATH + 80, L"%ls\\%ls\\cache", base, folder); path[MAX_PATH + 79] = 0; CreateDirectoryW(path, NULL);
    _snwprintf(path, MAX_PATH + 80, L"%ls\\%ls\\dxgi.dll", base, folder);
    path[MAX_PATH + 79] = 0;
    if (!LoadLibraryExW(path, NULL, LOAD_WITH_ALTERED_SEARCH_PATH)) {
        fprintf(stderr, "[LIGHT] %ls: ReShade did not load (Windows error %lu).\n", folder, GetLastError());
        return 0;
    }
    fprintf(stderr, "[LIGHT] %ls loaded.\n", folder);
    return 1;
}
#endif
static void tt_dlss5_init(void)
{
    extern int xbox_hud_no_depth;
#if defined(_WIN32)
    static const wchar_t *const neural[] = { L"dxgi.dll", L"ReShade.ini", L"tt_dlss5_guard.addon64", L"dlss5-feed.addon64", L"dlss5-feed.cfg",
        L"renodx-dlss5.addon64", L"nvngx_dlss.dll", L"nvngx_dlssnr.dll" };
    static const wchar_t *const light[] = { L"dxgi.dll", L"ReShade.ini", L"tt_dlss5_guard.addon64" };
    const char *e5 = getenv("TT_DLSS5"), *el = getenv("TT_LIGHTING"), *er = getenv("RECOMP_RENDERER");
    int want5 = e5 ? atoi(e5) : GetPrivateProfileIntA("DLSS5", "enabled", 0, g_ini_path) != 0;
    int wantl = el ? atoi(el) : GetPrivateProfileIntA("Display", "lighting", 1, g_ini_path) != 0;
    char renderer[32];
    if (!want5 && !wantl) return;
    GetPrivateProfileStringA("Display", "renderer", "d3d11", renderer, sizeof renderer, g_ini_path);
    if (er) { strncpy(renderer, er, sizeof renderer - 1); renderer[sizeof renderer - 1] = 0; }
    if (_stricmp(renderer, "d3d11")) { fprintf(stderr, "[LIGHT] off: it needs renderer=d3d11.\n"); return; }
    if (want5) {
        if (!tt_rtx_card()) fprintf(stderr, "[LIGHT] no NVIDIA RTX card: DLSS 5 not used.\n");
        else if (tt_reshade_load(L"dlss5", neural, (int)(sizeof neural / sizeof neural[0]))) { s_dlss5_ready = xbox_hud_no_depth = 1; return; }
    }
    if (wantl && tt_reshade_load(L"lighting", light, (int)(sizeof light / sizeof light[0]))) s_dlss5_ready = xbox_hud_no_depth = 1;
#endif
}
