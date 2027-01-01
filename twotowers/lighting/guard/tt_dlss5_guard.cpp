// Evita procesar las peliculas Bink y los menus. Estado comunicado por menus.c;
// no lee ni modifica codigo generado ni adivina si un fotograma es un video.
#include <reshade.hpp>
#include <cstdlib>
static volatile LONG scene_state = 2; // 0 escena 3D, 1 Bink, 2 menu.
static bool protect_movies = true;
static bool protect_menus = true;
static bool bypass;
static bool previous_feed, previous_flow, previous_finish, previous_dark;
static void before_effects(reshade::api::effect_runtime *runtime, reshade::api::command_list *,
                           reshade::api::resource_view, reshade::api::resource_view)
{
    auto feed = runtime->find_technique("DLSS5_Feed.fx", "DLSS5_Feed");
    auto flow = runtime->find_technique("lumenite_Kernel.fx", "Lumenite_Kernel");
    auto finish = runtime->find_technique("TT_Acabado.fx", "TT_Acabado");
    auto dark = runtime->find_technique("TT_Sombra.fx", "TT_Sombra"); // opcional: solo en la variante
    if (!feed.handle) return; // Compilacion de shaders aun pendiente.
    // El flujo optico externo (Lumenite), TT_Acabado y TT_Sombra son opcionales: los paquetes
    // traen su propio estimador de movimiento y no incluyen Lumenite.
    LONG scene = InterlockedCompareExchange(&scene_state, 0, 0);
    bool skip = (protect_movies && scene == 1) || (protect_menus && scene == 2);
    if (skip && !bypass) {
        previous_feed = runtime->get_technique_state(feed);
        previous_flow = flow.handle && runtime->get_technique_state(flow);
        previous_finish = finish.handle && runtime->get_technique_state(finish);
        previous_dark = dark.handle && runtime->get_technique_state(dark);
        runtime->set_technique_state(feed, false);
        if (flow.handle) runtime->set_technique_state(flow, false);
        if (finish.handle) runtime->set_technique_state(finish, false);
        if (dark.handle) runtime->set_technique_state(dark, false);
        reshade::log::message(reshade::log::level::info, scene == 1 ? "[TT.Guard] Pelicula Bink: iluminacion suspendida." : "[TT.Guard] Menu: iluminacion suspendida para conservar letras.");
    } else if (!skip && bypass) {
        if (flow.handle) runtime->set_technique_state(flow, previous_flow);
        runtime->set_technique_state(feed, previous_feed);
        if (finish.handle) runtime->set_technique_state(finish, previous_finish);
        if (dark.handle) runtime->set_technique_state(dark, previous_dark);
        reshade::log::message(reshade::log::level::info, "[TT.Guard] Escena 3D: restauradas las tecnicas anteriores.");
    }
    bypass = skip;
}
static void reset(reshade::api::effect_runtime *) { bypass = false; }
// Al cargar un preset (cambio en el overlay, atajo o recarga de efectos) ReShade
// aplica sus propios estados: los guardados ya no valen. Si seguimos en un menu,
// el siguiente fotograma vuelve a suspender con los estados del preset nuevo.
static void preset_loaded(reshade::api::effect_runtime *, const char *) { bypass = false; }
extern "C" __declspec(dllexport) void TT_DLSS5_SetSceneState(int state) { InterlockedExchange(&scene_state, state); }
extern "C" __declspec(dllexport) int TT_DLSS5_GetMovie(void) { return InterlockedCompareExchange(&scene_state, 0, 0) != 0; }
extern "C" __declspec(dllexport) const char *NAME = "Las Dos Torres - peliculas y menus";
extern "C" __declspec(dllexport) const char *DESCRIPTION = "Conserva peliculas y menus; habilita el tratamiento neuronal en escenas 3D.";
BOOL WINAPI DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) {
        wchar_t path[MAX_PATH], *slash;
        DWORD n = GetModuleFileNameW(module, path, MAX_PATH);
        if (n && n < MAX_PATH && (slash = wcsrchr(path, L'\\'))) {
            slash[1] = 0;
            if (wcslen(path) + 13 < MAX_PATH) {
                wcscat_s(path, MAX_PATH, L"TT_DLSS5.ini");
                protect_movies = GetPrivateProfileIntW(L"TT.Guard", L"protect_movies", 1, path) != 0;
                protect_menus = GetPrivateProfileIntW(L"TT.Guard", L"protect_menus", 1, path) != 0;
            }
        }
        if (!reshade::register_addon(module)) return FALSE;
        reshade::register_event<reshade::addon_event::reshade_begin_effects>(before_effects);
        reshade::register_event<reshade::addon_event::destroy_effect_runtime>(reset);
        reshade::register_event<reshade::addon_event::reshade_set_current_preset_path>(preset_loaded);
    } else if (reason == DLL_PROCESS_DETACH) {
        reshade::unregister_event<reshade::addon_event::reshade_begin_effects>(before_effects);
        reshade::unregister_event<reshade::addon_event::destroy_effect_runtime>(reset);
        reshade::unregister_event<reshade::addon_event::reshade_set_current_preset_path>(preset_loaded);
        reshade::unregister_addon(module);
    }
    return TRUE;
}
