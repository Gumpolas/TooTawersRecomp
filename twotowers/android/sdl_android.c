/* sdl_android.c -- (Android) the part of SDL2 the game uses, done with what Android has: EGL for the window and
 * its OpenGL ES context, the activity's input events for game pads and the touch screen (drawn as controls over
 * the picture), AAudio for the sound. The game is built against SDL2's headers unchanged.
 *
 * Players: pad 0 is the touch controls and the first game pad together (either one plays); a second, third and
 * fourth game pad are players 2-4. The touch controls hide when a game pad is used, and come back at a touch. */
#define TT_ANDROID_NO_READLINK_MACRO
#include "SDL.h"
#undef readlink
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES3/gl3.h>
#include <aaudio/AAudio.h>
#include <android/log.h>
#include <android/keycodes.h>
#include <dlfcn.h>
#include <jni.h>
#include <errno.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "tt_android.h"
#include <android/configuration.h>
#include "gfx_menu.h"
extern int xbox_GfxIndex(int id);
extern int xbox_GfxMenuTap(int x, int y);
extern void xbox_GfxMenuScroll(int rows);
extern int xbox_GfxMenuRowHeight(void);
extern int tt_menu_pointer_active(void);   /* (menus.c) a menu is up: the screen's taps are the pointer's clicks */
/* (the launcher before the game: android_launcher.c) its taps and drags */
volatile int g_tta_launcher;
void tta_launcher_touch(int what, float x, float y);

#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include "stb_truetype.h"   /* (xboxrecomp's copy) */

void tta_log(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    __android_log_vprint(ANDROID_LOG_INFO, "TwoTowers", fmt, a);
    va_end(a);
}

/* ---------------- odds and ends ---------------- */

static char s_err[256] = "";
static void set_err(const char *e) { snprintf(s_err, sizeof s_err, "%s", e); }
const char *SDL_GetError(void) { return s_err; }
void *SDL_memset(void *d, int c, size_t n) { return memset(d, c, n); }
SDL_bool SDL_SetHint(const char *name, const char *value) { (void)name; (void)value; return SDL_TRUE; }
static Uint32 s_inited;
static void pads_watch_start(void);
int SDL_InitSubSystem(Uint32 f) { s_inited |= f; if (f & (SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK)) pads_watch_start(); return 0; }
Uint32 SDL_WasInit(Uint32 f) { return s_inited & f; }

static uint64_t now_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000u + (uint64_t)t.tv_nsec / 1000000u;
}
Uint32 SDL_GetTicks(void)
{
    static uint64_t t0;
    if (!t0) t0 = now_ms();
    return (Uint32)(now_ms() - t0);
}

/* "/proc/self/exe": the game's folder stands in for app_process (tt_android_force.h) */
ssize_t tt_android_readlink(const char *path, char *buf, size_t n)
{
    if (path && !strcmp(path, "/proc/self/exe") && g_tta_dir[0] && buf && n) {
        int k = snprintf(buf, n, "%s/twotowers_recomp", g_tta_dir);
        if (k < 0 || (size_t)k >= n) { errno = ENAMETOOLONG; return -1; }
        return k;   /* (readlink's result has no 0 at the end; the callers add one) */
    }
    return readlink(path, buf, n);
}
/* testing aids of the PC builds that Android has not */
int backtrace(void **b, int n) { (void)b; (void)n; return 0; }

/* ---------------- the window: EGL ---------------- */

struct SDL_Window { int unused; };
static struct SDL_Window s_window;
static pthread_mutex_t s_wl = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t s_wc = PTHREAD_COND_INITIALIZER;
static ANativeWindow *s_nwin;          /* the activity's window (NULL while there is none) */
static ANativeWindow *s_surf_win;      /* the one s_surf was made for */
static EGLDisplay s_dpy = EGL_NO_DISPLAY;
static EGLConfig s_cfg;
static EGLSurface s_surf = EGL_NO_SURFACE, s_pbuf = EGL_NO_SURFACE;
static EGLContext s_ctx = EGL_NO_CONTEXT;   /* the game's */
static int s_surfaceless;
static int s_win_w = 1280, s_win_h = 720;
static volatile int s_game_draws;      /* the game's context has been made current with the window */
static volatile int s_paused;

static int s_have_win_size;
/* the screen's shape, long side over short (the window's, or the configuration's before there is one) */
float tt_android_screen_aspect(void)
{
    int w = s_win_w, h = s_win_h;
    if (!s_have_win_size && g_tta_act) {
        AConfiguration *c = AConfiguration_new();
        AConfiguration_fromAssetManager(c, g_tta_act->assetManager);
        w = AConfiguration_getScreenWidthDp(c); h = AConfiguration_getScreenHeightDp(c);
        AConfiguration_delete(c);
    }
    if (w <= 0 || h <= 0) return 0.0f;
    return w > h ? (float)w / h : (float)h / w;
}
void tta_window_created(ANativeWindow *w)
{
    s_have_win_size = 1;
    pthread_mutex_lock(&s_wl);
    s_nwin = w;
    s_win_w = ANativeWindow_getWidth(w);
    s_win_h = ANativeWindow_getHeight(w);
    pthread_cond_broadcast(&s_wc);
    pthread_mutex_unlock(&s_wl);
    tta_log("window %dx%d", s_win_w, s_win_h);
}
void tta_window_destroyed(ANativeWindow *w)
{
    struct timespec dl;
    (void)w;
    pthread_mutex_lock(&s_wl);
    s_nwin = NULL;
    pthread_cond_broadcast(&s_wc);
    /* the drawing thread lets go of its surface at its next picture; waited for a while (it may be loading) */
    clock_gettime(CLOCK_REALTIME, &dl);
    dl.tv_sec += 2;
    while (s_surf != EGL_NO_SURFACE && s_game_draws)
        if (pthread_cond_timedwait(&s_wc, &s_wl, &dl) != 0) break;
    pthread_mutex_unlock(&s_wl);
}
void tta_paused(int on) { s_paused = on; }

static int egl_setup(void)
{
    static const EGLint ca[] = {
        EGL_RENDERABLE_TYPE, 0x40 /* EGL_OPENGL_ES3_BIT */, EGL_SURFACE_TYPE, EGL_WINDOW_BIT | EGL_PBUFFER_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 0,
        EGL_DEPTH_SIZE, 0, EGL_STENCIL_SIZE, 0, EGL_NONE };
    static const EGLint pa[] = { EGL_WIDTH, 1, EGL_HEIGHT, 1, EGL_NONE };
    EGLint n = 0;
    const char *ex;
    if (s_dpy != EGL_NO_DISPLAY) return 1;
    s_dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (s_dpy == EGL_NO_DISPLAY || !eglInitialize(s_dpy, NULL, NULL)) { set_err("no EGL display"); s_dpy = EGL_NO_DISPLAY; return 0; }
    if (!eglChooseConfig(s_dpy, ca, &s_cfg, 1, &n) || n < 1) { set_err("no EGL config for OpenGL ES 3"); return 0; }
    ex = eglQueryString(s_dpy, EGL_EXTENSIONS);
    s_surfaceless = ex && strstr(ex, "EGL_KHR_surfaceless_context") != NULL;
    s_pbuf = eglCreatePbufferSurface(s_dpy, s_cfg, pa);
    tta_log("EGL %s, surfaceless %d", eglQueryString(s_dpy, EGL_VERSION), s_surfaceless);
    return 1;
}
/* the window's surface, made for the window there is now; with s_wl held. Waits for a window. */
static int surface_for_window_locked(void)
{
    while (!s_nwin) pthread_cond_wait(&s_wc, &s_wl);
    if (s_surf != EGL_NO_SURFACE && s_surf_win == s_nwin) return 1;
    if (s_surf != EGL_NO_SURFACE) { eglDestroySurface(s_dpy, s_surf); s_surf = EGL_NO_SURFACE; }
    {
        EGLint vid = 0;
        eglGetConfigAttrib(s_dpy, s_cfg, EGL_NATIVE_VISUAL_ID, &vid);
        ANativeWindow_setBuffersGeometry(s_nwin, 0, 0, vid);
    }
    s_surf = eglCreateWindowSurface(s_dpy, s_cfg, s_nwin, NULL);
    if (s_surf == EGL_NO_SURFACE) { set_err("eglCreateWindowSurface failed"); return 0; }
    s_surf_win = s_nwin;
    s_win_w = ANativeWindow_getWidth(s_nwin);
    s_win_h = ANativeWindow_getHeight(s_nwin);
    return 1;
}
static void make_current_nosurface(EGLContext c)
{
    if (c == EGL_NO_CONTEXT) eglMakeCurrent(s_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    else if (s_surfaceless) eglMakeCurrent(s_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, c);
    else eglMakeCurrent(s_dpy, s_pbuf, s_pbuf, c);
}

static int s_gl_minor = 2;
int SDL_GL_SetAttribute(SDL_GLattr a, int v)
{
    if (a == SDL_GL_CONTEXT_MINOR_VERSION) s_gl_minor = v;
    return 0;
}
SDL_Window *SDL_CreateWindow(const char *title, int x, int y, int w, int h, Uint32 flags)
{
    (void)title; (void)x; (void)y; (void)w; (void)h; (void)flags;
    if (!egl_setup()) return NULL;
    pthread_mutex_lock(&s_wl);
    if (!surface_for_window_locked()) { pthread_mutex_unlock(&s_wl); return NULL; }
    pthread_mutex_unlock(&s_wl);
    return &s_window;
}
void SDL_DestroyWindow(SDL_Window *w) { (void)w; }
SDL_GLContext SDL_GL_CreateContext(SDL_Window *w)
{
    EGLint at[] = { EGL_CONTEXT_MAJOR_VERSION, 3, EGL_CONTEXT_MINOR_VERSION, 2, EGL_NONE };
    (void)w;
    if (!egl_setup()) return NULL;
    if (s_ctx == EGL_NO_CONTEXT) {
        eglBindAPI(EGL_OPENGL_ES_API);
        s_ctx = eglCreateContext(s_dpy, s_cfg, EGL_NO_CONTEXT, at);
        if (s_ctx == EGL_NO_CONTEXT) { at[3] = 1; s_ctx = eglCreateContext(s_dpy, s_cfg, EGL_NO_CONTEXT, at); }
        if (s_ctx == EGL_NO_CONTEXT) { at[3] = 0; s_ctx = eglCreateContext(s_dpy, s_cfg, EGL_NO_CONTEXT, at); }
        if (s_ctx == EGL_NO_CONTEXT) { set_err("no OpenGL ES 3 context"); return NULL; }
    }
    make_current_nosurface(s_ctx);
    return (SDL_GLContext)s_ctx;
}
void SDL_GL_DeleteContext(SDL_GLContext c) { (void)c; }
int SDL_GL_MakeCurrent(SDL_Window *w, SDL_GLContext c)
{
    (void)w;
    if (!c) { eglMakeCurrent(s_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT); return 0; }
    pthread_mutex_lock(&s_wl);
    if (!surface_for_window_locked()) { pthread_mutex_unlock(&s_wl); return -1; }
    if (!eglMakeCurrent(s_dpy, s_surf, s_surf, (EGLContext)c)) { pthread_mutex_unlock(&s_wl); set_err("eglMakeCurrent failed"); return -1; }
    s_game_draws = 1;
    pthread_mutex_unlock(&s_wl);
    return 0;
}
static int s_swap_iv = 1;
int SDL_GL_SetSwapInterval(int iv)
{
    if (iv < 0) return -1;   /* (no adaptive sync) */
    s_swap_iv = iv;
    if (s_dpy != EGL_NO_DISPLAY) eglSwapInterval(s_dpy, iv);
    return 0;
}
void SDL_GL_GetDrawableSize(SDL_Window *w, int *x, int *y) { (void)w; if (x) *x = s_win_w; if (y) *y = s_win_h; }
void SDL_GetWindowSize(SDL_Window *w, int *x, int *y) { (void)w; if (x) *x = s_win_w; if (y) *y = s_win_h; }
Uint32 SDL_GetWindowFlags(SDL_Window *w) { (void)w; return SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN; }
void *SDL_GL_GetProcAddress(const char *proc)
{
    static void *gles;
    void *p;
    if (!gles) gles = dlopen("libGLESv3.so", RTLD_NOW | RTLD_LOCAL);
    if (!gles) gles = dlopen("libGLESv2.so", RTLD_NOW | RTLD_LOCAL);
    p = gles ? dlsym(gles, proc) : NULL;   /* (the library's own entry first: eglGetProcAddress may answer any name) */
    if (!p) p = (void *)eglGetProcAddress(proc);
    return p;
}

static void overlay_draw(int w, int h);

void SDL_GL_SwapWindow(SDL_Window *win)
{
    EGLContext c = eglGetCurrentContext();
    (void)win;
    pthread_mutex_lock(&s_wl);
    if (s_nwin != s_surf_win || s_surf == EGL_NO_SURFACE) {
        /* the window went away (the app in the background) or was replaced: the surface dropped, the drawing
         * waits here for a window again -- the game holds still meanwhile */
        make_current_nosurface(c);
        if (s_surf != EGL_NO_SURFACE) { eglDestroySurface(s_dpy, s_surf); s_surf = EGL_NO_SURFACE; s_surf_win = NULL; }
        pthread_cond_broadcast(&s_wc);
        if (surface_for_window_locked()) {
            eglMakeCurrent(s_dpy, s_surf, s_surf, c);
            eglSwapInterval(s_dpy, s_swap_iv);
        }
        pthread_mutex_unlock(&s_wl);
        return;
    }
    {   /* (the window's size, as it is now: a tablet's split screen, a foldable opened) */
        EGLint sw = 0, sh = 0;
        if (eglQuerySurface(s_dpy, s_surf, EGL_WIDTH, &sw) && eglQuerySurface(s_dpy, s_surf, EGL_HEIGHT, &sh) && sw > 0 && sh > 0) { s_win_w = sw; s_win_h = sh; }
    }
    pthread_mutex_unlock(&s_wl);
    overlay_draw(s_win_w, s_win_h);
    if (!eglSwapBuffers(s_dpy, s_surf)) {
        EGLint e = eglGetError();
        if (e == EGL_BAD_SURFACE || e == EGL_BAD_NATIVE_WINDOW || e == EGL_CONTEXT_LOST) {
            pthread_mutex_lock(&s_wl);
            make_current_nosurface(c);
            if (s_surf != EGL_NO_SURFACE) { eglDestroySurface(s_dpy, s_surf); s_surf = EGL_NO_SURFACE; s_surf_win = NULL; }
            pthread_cond_broadcast(&s_wc);
            pthread_mutex_unlock(&s_wl);
        }
    }
}

/* display modes: the screen as it is */
int SDL_GetDesktopDisplayMode(int i, SDL_DisplayMode *m)
{
    (void)i;
    if (!m) return -1;
    memset(m, 0, sizeof *m);
    m->format = SDL_PIXELFORMAT_RGB888; m->w = s_win_w; m->h = s_win_h; m->refresh_rate = 60;
    return 0;
}
int SDL_GetWindowDisplayIndex(SDL_Window *w) { (void)w; return 0; }
SDL_DisplayMode *SDL_GetClosestDisplayMode(int i, const SDL_DisplayMode *m, SDL_DisplayMode *c)
{
    (void)m;
    if (!c || SDL_GetDesktopDisplayMode(i, c) != 0) return NULL;
    return c;
}
int SDL_SetWindowDisplayMode(SDL_Window *w, const SDL_DisplayMode *m) { (void)w; (void)m; return 0; }
int SDL_SetWindowFullscreen(SDL_Window *w, Uint32 f) { (void)w; (void)f; return 0; }
void SDL_SetWindowSize(SDL_Window *w, int x, int y) { (void)w; (void)x; (void)y; }
int SDL_GetDisplayUsableBounds(int i, SDL_Rect *r)
{
    (void)i;
    if (!r) return -1;
    r->x = 0; r->y = 0; r->w = s_win_w; r->h = s_win_h;
    return 0;
}
int SDL_ShowCursor(int t) { (void)t; return 0; }
int SDL_SetRelativeMouseMode(SDL_bool on) { (void)on; return 0; }

/* the CPU picture's renderer: not on Android (the game draws with OpenGL ES) */
SDL_Renderer *SDL_CreateRenderer(SDL_Window *w, int i, Uint32 f) { (void)w; (void)i; (void)f; set_err("no SDL renderer on Android"); return NULL; }
SDL_Texture *SDL_CreateTexture(SDL_Renderer *r, Uint32 f, int a, int w, int h) { (void)r; (void)f; (void)a; (void)w; (void)h; return NULL; }
int SDL_UpdateTexture(SDL_Texture *t, const SDL_Rect *r, const void *p, int pitch) { (void)t; (void)r; (void)p; (void)pitch; return -1; }
int SDL_GetRendererOutputSize(SDL_Renderer *r, int *w, int *h) { (void)r; if (w) *w = s_win_w; if (h) *h = s_win_h; return 0; }
int SDL_SetRenderDrawColor(SDL_Renderer *r, Uint8 a, Uint8 b, Uint8 c, Uint8 d) { (void)r; (void)a; (void)b; (void)c; (void)d; return 0; }
int SDL_RenderClear(SDL_Renderer *r) { (void)r; return 0; }
int SDL_RenderCopy(SDL_Renderer *r, SDL_Texture *t, const SDL_Rect *s, const SDL_Rect *d) { (void)r; (void)t; (void)s; (void)d; return 0; }
void SDL_RenderPresent(SDL_Renderer *r) { (void)r; }

/* ---------------- events ---------------- */

#define EVQ 128
static SDL_Event s_evq[EVQ];
static unsigned s_evh, s_evt;
static pthread_mutex_t s_el = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t s_ec = PTHREAD_COND_INITIALIZER;
static Uint32 s_next_user = SDL_USEREVENT;

int SDL_PushEvent(SDL_Event *e)
{
    if (!e) return -1;
    pthread_mutex_lock(&s_el);
    if (s_evt - s_evh < EVQ) { s_evq[s_evt++ % EVQ] = *e; pthread_cond_signal(&s_ec); }
    pthread_mutex_unlock(&s_el);
    return 1;
}
int SDL_PollEvent(SDL_Event *e)
{
    int got = 0;
    pthread_mutex_lock(&s_el);
    if (s_evh != s_evt) { if (e) *e = s_evq[s_evh % EVQ]; if (e) s_evh++; got = 1; }
    pthread_mutex_unlock(&s_el);
    return got;
}
int SDL_WaitEventTimeout(SDL_Event *e, int ms)
{
    struct timespec dl;
    int got;
    clock_gettime(CLOCK_REALTIME, &dl);
    dl.tv_sec += ms / 1000;
    dl.tv_nsec += (long)(ms % 1000) * 1000000L;
    if (dl.tv_nsec >= 1000000000L) { dl.tv_sec++; dl.tv_nsec -= 1000000000L; }
    pthread_mutex_lock(&s_el);
    while (s_evh == s_evt) if (pthread_cond_timedwait(&s_ec, &s_el, &dl) != 0) break;
    got = s_evh != s_evt;
    if (got && e) *e = s_evq[s_evh++ % EVQ];
    pthread_mutex_unlock(&s_el);
    return got;
}
Uint32 SDL_RegisterEvents(int n)
{
    Uint32 r;
    pthread_mutex_lock(&s_el);
    r = s_next_user; s_next_user += (Uint32)n;
    pthread_mutex_unlock(&s_el);
    return r;
}
static void push_key(SDL_Scancode sc, int down)
{
    SDL_Event e;
    memset(&e, 0, sizeof e);
    e.type = down ? SDL_KEYDOWN : SDL_KEYUP;
    e.key.state = down ? SDL_PRESSED : SDL_RELEASED;
    e.key.keysym.scancode = sc;
    e.key.keysym.sym = SDL_SCANCODE_TO_KEYCODE(sc);
    SDL_PushEvent(&e);
}

/* ---------------- game pads and the touch controls ---------------- */

#define NPP 4
typedef struct { int32_t dev; int used; uint32_t btn; int16_t ax[SDL_CONTROLLER_AXIS_MAX]; float hat_x, hat_y; char name[64];
                 int motors;                       /* its vibration motors (0: none), as the system lists them */
                 uint16_t want_lo, want_hi; uint32_t want_ms; int dirty; } PhysPad;   /* rumble asked for, not yet sent */
static PhysPad s_pp[NPP];
static pthread_mutex_t s_pl = PTHREAD_MUTEX_INITIALIZER;
static uint32_t s_touch_btn;                    /* touch controls' buttons (bits by SDL button) */
static int16_t s_touch_ax[SDL_CONTROLLER_AXIS_MAX];
static uint64_t s_hold_until[SDL_CONTROLLER_BUTTON_MAX];   /* a short press held long enough to be seen */
static uint32_t s_hold_btn;
static volatile int s_show_touch = 1;
static uint64_t s_pad_used_ms;

struct _SDL_GameController { int k; };
static struct _SDL_GameController s_gc[NPP];

static int pp_index(int32_t dev, int make)
{
    int k;
    for (k = 0; k < NPP; k++) if (s_pp[k].used && s_pp[k].dev == dev) return k;
    if (!make) return -1;
    for (k = 0; k < NPP; k++) if (!s_pp[k].used) { memset(&s_pp[k], 0, sizeof s_pp[k]); s_pp[k].used = 1; s_pp[k].dev = dev; tta_log("game pad %d: device %d", k + 1, dev); return k; }
    return -1;
}
/* the system's game pads, looked at once a second (InputDevice, through JNI): each pad in a slot as it is plugged
 * in (a 4-port USB adapter: players 1-4), its slot let go when it is unplugged, its name for the log */
static int s_sdk;
static pthread_cond_t s_rumble_cv = PTHREAD_COND_INITIALIZER;
static void *pads_thread(void *arg)
{
    JNIEnv *env = NULL;
    JavaVM *vm = g_tta_act ? g_tta_act->vm : NULL;
    jclass cls; jmethodID m_ids, m_get, m_src, m_name, m_virt;
    jmethodID m_getvib = NULL, m_hasvib = NULL, m_getvm = NULL, m_vmids = NULL;
    (void)arg;
    if (!vm || (*vm)->AttachCurrentThread(vm, &env, NULL) != 0 || !env) return NULL;
    cls = (*env)->FindClass(env, "android/view/InputDevice");
    if (!cls) { (*env)->ExceptionClear(env); (*vm)->DetachCurrentThread(vm); return NULL; }
    cls = (jclass)(*env)->NewGlobalRef(env, cls);
    m_ids = (*env)->GetStaticMethodID(env, cls, "getDeviceIds", "()[I");
    m_get = (*env)->GetStaticMethodID(env, cls, "getDevice", "(I)Landroid/view/InputDevice;");
    m_src = (*env)->GetMethodID(env, cls, "getSources", "()I");
    m_name = (*env)->GetMethodID(env, cls, "getName", "()Ljava/lang/String;");
    m_virt = (*env)->GetMethodID(env, cls, "isVirtual", "()Z");
    if (!m_ids || !m_get || !m_src || !m_name || !m_virt) { (*env)->ExceptionClear(env); (*vm)->DetachCurrentThread(vm); return NULL; }
    {   /* (2.0.5) a pad's vibration motors, for rumble: Android 12+ lists each (VibratorManager), older ones one Vibrator */
        jclass cv = (*env)->FindClass(env, "android/os/Vibrator"), cb = (*env)->FindClass(env, "android/os/Build$VERSION");
        if (cb) { jfieldID f = (*env)->GetStaticFieldID(env, cb, "SDK_INT", "I"); if (f) s_sdk = (*env)->GetStaticIntField(env, cb, f); }
        m_getvib = (*env)->GetMethodID(env, cls, "getVibrator", "()Landroid/os/Vibrator;");
        if (cv) m_hasvib = (*env)->GetMethodID(env, cv, "hasVibrator", "()Z");
        if (s_sdk >= 31) {
            jclass cm = (*env)->FindClass(env, "android/os/VibratorManager");
            m_getvm = (*env)->GetMethodID(env, cls, "getVibratorManager", "()Landroid/os/VibratorManager;");
            if (cm) m_vmids = (*env)->GetMethodID(env, cm, "getVibratorIds", "()[I");
        }
        (*env)->ExceptionClear(env);
    }
    for (;;) {
        int32_t present[16]; char names[16][64]; int motors[16];
        int np = 0, k, j;
        jintArray ids = (jintArray)(*env)->CallStaticObjectMethod(env, cls, m_ids);
        if (ids && !(*env)->ExceptionCheck(env)) {
            jsize n = (*env)->GetArrayLength(env, ids);
            jint *v = (*env)->GetIntArrayElements(env, ids, NULL);
            for (j = 0; j < n && np < 16; j++) {
                jobject d = (*env)->CallStaticObjectMethod(env, cls, m_get, v[j]);
                jint src;
                if (!d || (*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); continue; }
                src = (*env)->CallIntMethod(env, d, m_src);
                if (!(*env)->CallBooleanMethod(env, d, m_virt)
                    && ((src & AINPUT_SOURCE_GAMEPAD) == AINPUT_SOURCE_GAMEPAD || (src & AINPUT_SOURCE_JOYSTICK) == AINPUT_SOURCE_JOYSTICK)) {
                    jstring s = (jstring)(*env)->CallObjectMethod(env, d, m_name);
                    const char *c = s ? (*env)->GetStringUTFChars(env, s, NULL) : NULL;
                    present[np] = v[j];
                    snprintf(names[np], sizeof names[np], "%s", c ? c : "Game pad");
                    motors[np] = 0;
                    if (m_getvm && m_vmids) {
                        jobject vm2 = (*env)->CallObjectMethod(env, d, m_getvm);
                        if (vm2 && !(*env)->ExceptionCheck(env)) {
                            jintArray vi = (jintArray)(*env)->CallObjectMethod(env, vm2, m_vmids);
                            if (vi && !(*env)->ExceptionCheck(env)) { motors[np] = (*env)->GetArrayLength(env, vi); (*env)->DeleteLocalRef(env, vi); }
                            (*env)->DeleteLocalRef(env, vm2);
                        }
                        (*env)->ExceptionClear(env);
                    }
                    if (!motors[np] && m_getvib && m_hasvib) {
                        jobject vb = (*env)->CallObjectMethod(env, d, m_getvib);
                        if (vb && !(*env)->ExceptionCheck(env)) { motors[np] = (*env)->CallBooleanMethod(env, vb, m_hasvib) ? 1 : 0; (*env)->DeleteLocalRef(env, vb); }
                        (*env)->ExceptionClear(env);
                    }
                    if (c) (*env)->ReleaseStringUTFChars(env, s, c);
                    if (s) (*env)->DeleteLocalRef(env, s);
                    np++;
                }
                (*env)->DeleteLocalRef(env, d);
            }
            (*env)->ReleaseIntArrayElements(env, ids, v, JNI_ABORT);
            (*env)->DeleteLocalRef(env, ids);
        } else (*env)->ExceptionClear(env);
        pthread_mutex_lock(&s_pl);
        for (k = 0; k < NPP; k++) if (s_pp[k].used) {   /* unplugged: its slot let go */
            for (j = 0; j < np && present[j] != s_pp[k].dev; j++) {}
            if (j == np) { tta_log("game pad %d unplugged: %s", k + 1, s_pp[k].name); s_pp[k].used = 0; }
        }
        for (j = 0; j < np; j++) {   /* plugged in: a slot, in the order they come */
            k = pp_index(present[j], 1);
            if (k >= 0 && strcmp(s_pp[k].name, names[j])) { snprintf(s_pp[k].name, sizeof s_pp[k].name, "%s", names[j]); tta_log("game pad %d: %s (rumble motors: %d)", k + 1, names[j], motors[j]); }
            if (k >= 0) s_pp[k].motors = motors[j];
        }
        pthread_mutex_unlock(&s_pl);
        sleep(1);
    }
    return NULL;
}
typedef struct {
    jclass cls_dev, cls_vib, cls_eff; jmethodID m_get, m_getvib, m_getvm, m_ids, m_vmget, m_has, m_amp, m_vibrate, m_cancel, m_oneshot;
    int sdk;
} RumbleJ;
/* a pad's vibrators: up to two (local references, freed by the caller) */
static int rumble_vibrators(JNIEnv *env, const RumbleJ *J, int32_t dev, jobject out[2])
{
    jobject d = (*env)->CallStaticObjectMethod(env, J->cls_dev, J->m_get, (jint)dev);
    int n = 0;
    out[0] = out[1] = NULL;
    if (!d || (*env)->ExceptionCheck(env)) { (*env)->ExceptionClear(env); return 0; }
    if (J->sdk >= 31 && J->m_getvm && J->m_ids && J->m_vmget) {   /* Android 12+: each motor */
        jobject vm = (*env)->CallObjectMethod(env, d, J->m_getvm);
        if (vm && !(*env)->ExceptionCheck(env)) {
            jintArray ids = (jintArray)(*env)->CallObjectMethod(env, vm, J->m_ids);
            if (ids && !(*env)->ExceptionCheck(env)) {
                jsize c = (*env)->GetArrayLength(env, ids), i;
                jint *v = (*env)->GetIntArrayElements(env, ids, NULL);
                for (i = 0; i < c && n < 2; i++) {
                    jobject vb = (*env)->CallObjectMethod(env, vm, J->m_vmget, v[i]);
                    if (vb && !(*env)->ExceptionCheck(env)) out[n++] = vb; else (*env)->ExceptionClear(env);
                }
                (*env)->ReleaseIntArrayElements(env, ids, v, JNI_ABORT);
                (*env)->DeleteLocalRef(env, ids);
            } else (*env)->ExceptionClear(env);
            (*env)->DeleteLocalRef(env, vm);
        } else (*env)->ExceptionClear(env);
    }
    if (!n) {   /* one vibrator for the pad (older Android, or a pad listed as one) */
        jobject vb = (*env)->CallObjectMethod(env, d, J->m_getvib);
        if (vb && !(*env)->ExceptionCheck(env)) {
            if ((*env)->CallBooleanMethod(env, vb, J->m_has)) out[n++] = vb; else (*env)->DeleteLocalRef(env, vb);
        } else (*env)->ExceptionClear(env);
    }
    (*env)->DeleteLocalRef(env, d);
    return n;
}
static void rumble_one(JNIEnv *env, const RumbleJ *J, jobject vb, uint16_t level, uint32_t ms)
{
    if (!level || !ms) { (*env)->CallVoidMethod(env, vb, J->m_cancel); }
    else {
        jint amp = (jint)(1 + (uint32_t)level * 254u / 65535u);
        jobject eff;
        if (!(*env)->CallBooleanMethod(env, vb, J->m_amp)) amp = -1;   /* (DEFAULT_AMPLITUDE: on or off only) */
        eff = (*env)->CallStaticObjectMethod(env, J->cls_eff, J->m_oneshot, (jlong)(ms > 5000 ? 5000 : ms), amp);
        if (eff && !(*env)->ExceptionCheck(env)) { (*env)->CallVoidMethod(env, vb, J->m_vibrate, eff); (*env)->DeleteLocalRef(env, eff); }
    }
    if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
}
static int s_rumble_log;
static void *rumble_thread(void *arg)
{
    JNIEnv *env = NULL;
    JavaVM *vm = g_tta_act ? g_tta_act->vm : NULL;
    RumbleJ J;
    jclass c;
    (void)arg;
    memset(&J, 0, sizeof J);
    if (!vm || (*vm)->AttachCurrentThread(vm, &env, NULL) != 0 || !env) return NULL;
    c = (*env)->FindClass(env, "android/os/Build$VERSION");
    if (c) { jfieldID f = (*env)->GetStaticFieldID(env, c, "SDK_INT", "I"); if (f) J.sdk = (*env)->GetStaticIntField(env, c, f); }
    (*env)->ExceptionClear(env);
    J.cls_dev = (jclass)(*env)->NewGlobalRef(env, (*env)->FindClass(env, "android/view/InputDevice"));
    J.cls_vib = (jclass)(*env)->NewGlobalRef(env, (*env)->FindClass(env, "android/os/Vibrator"));
    J.cls_eff = (jclass)(*env)->NewGlobalRef(env, (*env)->FindClass(env, "android/os/VibrationEffect"));
    (*env)->ExceptionClear(env);
    if (!J.cls_dev || !J.cls_vib || !J.cls_eff) { tta_log("rumble: no vibrator classes"); (*vm)->DetachCurrentThread(vm); return NULL; }
    J.m_get = (*env)->GetStaticMethodID(env, J.cls_dev, "getDevice", "(I)Landroid/view/InputDevice;");
    J.m_getvib = (*env)->GetMethodID(env, J.cls_dev, "getVibrator", "()Landroid/os/Vibrator;");
    J.m_has = (*env)->GetMethodID(env, J.cls_vib, "hasVibrator", "()Z");
    J.m_amp = (*env)->GetMethodID(env, J.cls_vib, "hasAmplitudeControl", "()Z");
    J.m_vibrate = (*env)->GetMethodID(env, J.cls_vib, "vibrate", "(Landroid/os/VibrationEffect;)V");
    J.m_cancel = (*env)->GetMethodID(env, J.cls_vib, "cancel", "()V");
    J.m_oneshot = (*env)->GetStaticMethodID(env, J.cls_eff, "createOneShot", "(JI)Landroid/os/VibrationEffect;");
    (*env)->ExceptionClear(env);
    if (J.sdk >= 31) {
        jclass cvm = (*env)->FindClass(env, "android/os/VibratorManager");
        J.m_getvm = (*env)->GetMethodID(env, J.cls_dev, "getVibratorManager", "()Landroid/os/VibratorManager;");
        if (cvm) { J.m_ids = (*env)->GetMethodID(env, cvm, "getVibratorIds", "()[I");
                   J.m_vmget = (*env)->GetMethodID(env, cvm, "getVibrator", "(I)Landroid/os/Vibrator;"); }
        (*env)->ExceptionClear(env);
    }
    if (!J.m_get || !J.m_getvib || !J.m_has || !J.m_amp || !J.m_vibrate || !J.m_cancel || !J.m_oneshot) {
        tta_log("rumble: vibrator methods not found"); (*env)->ExceptionClear(env); (*vm)->DetachCurrentThread(vm); return NULL;
    }
    for (;;) {
        int k, work = 0;
        int32_t dev[NPP]; uint16_t lo[NPP], hi[NPP]; uint32_t ms[NPP]; int go[NPP];
        pthread_mutex_lock(&s_pl);
        for (k = 0; k < NPP; k++) if (s_pp[k].dirty) work = 1;
        if (!work) {
            struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts); ts.tv_sec += 1;
            pthread_cond_timedwait(&s_rumble_cv, &s_pl, &ts);
        }
        for (k = 0; k < NPP; k++) {
            go[k] = s_pp[k].used && s_pp[k].dirty;
            dev[k] = s_pp[k].dev; lo[k] = s_pp[k].want_lo; hi[k] = s_pp[k].want_hi; ms[k] = s_pp[k].want_ms;
            s_pp[k].dirty = 0;
        }
        pthread_mutex_unlock(&s_pl);
        for (k = 0; k < NPP; k++) if (go[k]) {
            jobject vb[2];
            int n = rumble_vibrators(env, &J, dev[k], vb);
            if (n == 2) { rumble_one(env, &J, vb[0], lo[k], ms[k]); rumble_one(env, &J, vb[1], hi[k], ms[k]); }
            else if (n == 1) rumble_one(env, &J, vb[0], lo[k] > hi[k] ? lo[k] : hi[k], ms[k]);
            if (s_rumble_log < 20) { s_rumble_log++; tta_log("rumble: pad %d, %d motor(s), %u / %u for %u ms", k + 1, n, lo[k], hi[k], ms[k]); }
            if (vb[0]) (*env)->DeleteLocalRef(env, vb[0]);
            if (vb[1]) (*env)->DeleteLocalRef(env, vb[1]);
        }
    }
    return NULL;
}
static void rumble_start(void)
{
    static int started;
    pthread_t th;
    if (started || !g_tta_act) return;
    started = 1;
    if (pthread_create(&th, NULL, rumble_thread, NULL) == 0) pthread_detach(th);
}
static void pads_watch_start(void)
{
    static int started;
    pthread_t th;
    if (started || !g_tta_act) return;
    started = 1;
    if (pthread_create(&th, NULL, pads_thread, NULL) == 0) pthread_detach(th);
}
static int npads(void) { int k, n = 0; for (k = 0; k < NPP; k++) if (s_pp[k].used) n = k + 1; return n < 1 ? 1 : n; }

int SDL_NumJoysticks(void) { return npads(); }
/* (a slot whose pad was unplugged is no pad until another takes it; slot 0, the touch controls, always is) */
SDL_bool SDL_IsGameController(int i) { return i == 0 || (i > 0 && i < NPP && s_pp[i].used) ? SDL_TRUE : SDL_FALSE; }
SDL_JoystickID SDL_JoystickGetDeviceInstanceID(int i) { return i + 1; }
SDL_GameControllerType SDL_GameControllerTypeForIndex(int i) { (void)i; return SDL_CONTROLLER_TYPE_XBOXONE; }
SDL_GameController *SDL_GameControllerOpen(int i)
{
    if (i < 0 || i >= NPP) return NULL;
    s_gc[i].k = i;
    return (SDL_GameController *)&s_gc[i];
}
void SDL_GameControllerClose(SDL_GameController *c) { (void)c; }
SDL_bool SDL_GameControllerGetAttached(SDL_GameController *c)
{
    int k = ((struct _SDL_GameController *)c)->k;
    return k == 0 || (k < NPP && s_pp[k].used) ? SDL_TRUE : SDL_FALSE;
}
SDL_Joystick *SDL_GameControllerGetJoystick(SDL_GameController *c) { return (SDL_Joystick *)c; }
SDL_JoystickID SDL_JoystickInstanceID(SDL_Joystick *j) { return ((struct _SDL_GameController *)j)->k + 1; }
SDL_GameControllerType SDL_GameControllerGetType(SDL_GameController *c) { (void)c; return SDL_CONTROLLER_TYPE_XBOXONE; }
const char *SDL_GameControllerName(SDL_GameController *c)
{
    static const char *nm[NPP] = { "Touch controls / game pad 1", "Game pad 2", "Game pad 3", "Game pad 4" };
    static char both[96];
    int k = ((struct _SDL_GameController *)c)->k & 3;
    if (s_pp[k].used && s_pp[k].name[0]) {
        if (k == 0) { snprintf(both, sizeof both, "Touch controls + %s", s_pp[0].name); return both; }
        return s_pp[k].name;
    }
    return nm[k];
}
/* (2.0.5) rumble: a pad's own vibration motors (Android's InputDevice vibrators: wired and Bluetooth pads whose driver
 * has them -- Xbox, DualShock 4, DualSense and others), sent by a thread of its own (rumble_thread) so the game never waits
 * on Java. Two motors (Android 12 and newer lists them): the strong one the low frequency, the other the high */
static void rumble_start(void);
SDL_bool SDL_GameControllerHasRumble(SDL_GameController *c)
{
    int k = ((struct _SDL_GameController *)c)->k;
    return k >= 0 && k < NPP && s_pp[k].used && s_pp[k].motors > 0 ? SDL_TRUE : SDL_FALSE;
}
int SDL_GameControllerRumble(SDL_GameController *c, Uint16 l, Uint16 h, Uint32 ms)
{
    int k = ((struct _SDL_GameController *)c)->k;
    if (k < 0 || k >= NPP) return -1;
    rumble_start();
    pthread_mutex_lock(&s_pl);
    if (!s_pp[k].used || s_pp[k].motors <= 0) { pthread_mutex_unlock(&s_pl); return -1; }
    s_pp[k].want_lo = l; s_pp[k].want_hi = h; s_pp[k].want_ms = ms; s_pp[k].dirty = 1;
    pthread_cond_signal(&s_rumble_cv);
    pthread_mutex_unlock(&s_pl);
    return 0;
}
int SDL_GameControllerSetLED(SDL_GameController *c, Uint8 r, Uint8 g, Uint8 b) { (void)c; (void)r; (void)g; (void)b; return -1; }
void SDL_GameControllerUpdate(void) { }
int SDL_GameControllerEventState(int s) { (void)s; return 0; }
int SDL_JoystickEventState(int s) { (void)s; return 0; }
Uint8 SDL_GameControllerGetButton(SDL_GameController *c, SDL_GameControllerButton b)
{
    int k = ((struct _SDL_GameController *)c)->k;
    uint32_t bits;
    if ((unsigned)b >= 32) return 0;
    pthread_mutex_lock(&s_pl);
    bits = s_pp[k].used ? s_pp[k].btn : 0;
    if (s_pp[k].used) {   /* a pad's hat as its d-pad */
        if (s_pp[k].hat_x < -0.5f) bits |= 1u << SDL_CONTROLLER_BUTTON_DPAD_LEFT;
        if (s_pp[k].hat_x > 0.5f) bits |= 1u << SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
        if (s_pp[k].hat_y < -0.5f) bits |= 1u << SDL_CONTROLLER_BUTTON_DPAD_UP;
        if (s_pp[k].hat_y > 0.5f) bits |= 1u << SDL_CONTROLLER_BUTTON_DPAD_DOWN;
    }
    if (k == 0) {
        uint64_t t = now_ms();
        int i;
        bits |= s_touch_btn;
        for (i = 0; i < SDL_CONTROLLER_BUTTON_MAX; i++) if ((s_hold_btn >> i) & 1) { if (t < s_hold_until[i]) bits |= 1u << i; else s_hold_btn &= ~(1u << i); }
    }
    pthread_mutex_unlock(&s_pl);
    return (Uint8)((bits >> b) & 1);
}
Sint16 SDL_GameControllerGetAxis(SDL_GameController *c, SDL_GameControllerAxis a)
{
    int k = ((struct _SDL_GameController *)c)->k, v = 0;
    if ((unsigned)a >= SDL_CONTROLLER_AXIS_MAX) return 0;
    pthread_mutex_lock(&s_pl);
    if (s_pp[k].used) v = s_pp[k].ax[a];
    if (k == 0 && abs(s_touch_ax[a]) > abs(v)) v = s_touch_ax[a];
    pthread_mutex_unlock(&s_pl);
    return (Sint16)v;
}
static void hold(int b, int ms)   /* with s_pl held */
{
    s_hold_btn |= 1u << b;
    s_hold_until[b] = now_ms() + (uint64_t)ms;
}

/* the F10 menu's Phone page: the touch controls shown (0 automatic, 1 always, 2 off), their size and opacity */
static int touch_mode(void) { int m = xbox_GfxIndex(GFX_TOUCH); return m < 0 || m > 2 ? 0 : m; }
static float touch_size(void) { static const float k[4] = { 0.8f, 1.0f, 1.2f, 1.4f }; int i = xbox_GfxIndex(GFX_TOUCHSIZE); return i >= 0 && i < 4 ? k[i] : 1.0f; }
static float touch_alpha(void) { static const float k[4] = { 0.5f, 1.0f, 1.5f, 2.2f }; int i = xbox_GfxIndex(GFX_TOUCHALPHA); return i >= 0 && i < 4 ? k[i] : 1.0f; }

/* the touch controls' layout, in pixels of the window (u: a tenth of its height) */
enum { C_STICK, C_A, C_B, C_X, C_Y, C_WHITE, C_BLACK, C_LT, C_RT, C_BACK, C_START, C_MENU, C_N };
typedef struct { float x, y, hw, hh, rad; int btn; const char *label; float r, g, b; } Ctl;
static Ctl s_ctl[C_N];
static int s_lay_w, s_lay_h;
static float s_u, s_lay_k;
static void layout(int w, int h)
{
    float tta_dpi(void);
    float base = (float)h / 10.0f, k = touch_size(), u, cx, cy;
    if (base > tta_dpi() * 0.30f) base = tta_dpi() * 0.30f;   /* (a tablet: the controls a thumb's size, not a tenth of a big screen) */
    u = base * k;
    if (w == s_lay_w && h == s_lay_h && k == s_lay_k) return;
    s_lay_w = w; s_lay_h = h; s_u = u; s_lay_k = k;
    memset(s_ctl, 0, sizeof s_ctl);
#define SETC(i, X, Y, HW, HH, R, B, L, cr, cg, cb) do { Ctl *q = &s_ctl[i]; q->x = X; q->y = Y; q->hw = HW; q->hh = HH; q->rad = R; q->btn = B; q->label = L; q->r = cr; q->g = cg; q->b = cb; } while (0)
    SETC(C_STICK, 2.9f * u, h - 2.9f * u, 1.7f * u, 1.7f * u, 1.7f * u, -1, "", 0.8f, 0.8f, 0.8f);
    cx = w - 2.9f * u; cy = h - 2.7f * u;
    SETC(C_A, cx, cy + 1.3f * u, 0.72f * u, 0.72f * u, 0.72f * u, SDL_CONTROLLER_BUTTON_A, "A", 0.25f, 0.75f, 0.25f);
    SETC(C_B, cx + 1.3f * u, cy, 0.72f * u, 0.72f * u, 0.72f * u, SDL_CONTROLLER_BUTTON_B, "B", 0.85f, 0.2f, 0.2f);
    SETC(C_X, cx - 1.3f * u, cy, 0.72f * u, 0.72f * u, 0.72f * u, SDL_CONTROLLER_BUTTON_X, "X", 0.2f, 0.45f, 0.95f);
    SETC(C_Y, cx, cy - 1.3f * u, 0.72f * u, 0.72f * u, 0.72f * u, SDL_CONTROLLER_BUTTON_Y, "Y", 0.95f, 0.8f, 0.15f);
    /* the Xbox pad's white and black buttons: SDL's shoulders here, as the PC builds map them */
    SETC(C_WHITE, cx - 2.4f * u, cy - 2.2f * u, 0.5f * u, 0.5f * u, 0.5f * u, SDL_CONTROLLER_BUTTON_LEFTSHOULDER, "W", 0.92f, 0.92f, 0.92f);
    SETC(C_BLACK, cx - 1.1f * u, cy - 2.7f * u, 0.5f * u, 0.5f * u, 0.5f * u, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, "K", 0.15f, 0.15f, 0.15f);
    SETC(C_LT, 1.6f * u, 1.2f * u, 1.3f * u, 0.6f * u, 0.35f * u, 100 + SDL_CONTROLLER_AXIS_TRIGGERLEFT, "LT", 0.6f, 0.6f, 0.6f);
    SETC(C_RT, w - 1.6f * u, 1.2f * u, 1.3f * u, 0.6f * u, 0.35f * u, 100 + SDL_CONTROLLER_AXIS_TRIGGERRIGHT, "RT", 0.6f, 0.6f, 0.6f);
    SETC(C_BACK, w * 0.5f - 1.9f * u, 0.75f * u, 0.85f * u, 0.38f * u, 0.38f * u, SDL_CONTROLLER_BUTTON_BACK, "BACK", 0.6f, 0.6f, 0.6f);
    SETC(C_START, w * 0.5f + 1.9f * u, 0.75f * u, 0.85f * u, 0.38f * u, 0.38f * u, SDL_CONTROLLER_BUTTON_START, "START", 0.6f, 0.6f, 0.6f);
    SETC(C_MENU, w * 0.5f, 0.75f * u, 0.5f * u, 0.38f * u, 0.38f * u, 200, "F10", 0.45f, 0.45f, 0.6f);
#undef SETC
}
static int ctl_hit(const Ctl *c, float x, float y, float grow)
{
    float dx = fabsf(x - c->x), dy = fabsf(y - c->y);
    if (c->hw == c->hh && c->rad == c->hw) return dx * dx + dy * dy <= (c->rad * grow) * (c->rad * grow);
    return dx <= c->hw * grow && dy <= c->hh * grow;
}

static int s_msg_waiting;
static volatile int s_msg_ok;
#define NTP 10
typedef struct { int32_t id; int on, role; float x, y, ox, oy; } TPtr;   /* role 0: buttons, 1: the stick, 2: the menus' pointer */
static void push_mouse(int what, float x, float y)   /* 0 moved, 1 pressed, 2 let go */
{
    SDL_Event e;
    memset(&e, 0, sizeof e);
    if (what == 0) { e.type = SDL_MOUSEMOTION; e.motion.x = (Sint32)x; e.motion.y = (Sint32)y; }
    else { e.type = what == 1 ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP; e.button.button = SDL_BUTTON_LEFT; e.button.state = what == 1 ? SDL_PRESSED : SDL_RELEASED;
           e.button.x = (Sint32)x; e.button.y = (Sint32)y; e.button.clicks = 1; }
    SDL_PushEvent(&e);
}
static TPtr s_tp[NTP];
static int s_menu_down;
static void touch_recompute(void)   /* with s_pl held */
{
    uint32_t b = 0;
    int i, j, menu = 0;
    int16_t ax[SDL_CONTROLLER_AXIS_MAX];
    memset(ax, 0, sizeof ax);
    for (i = 0; i < NTP; i++) {
        TPtr *p = &s_tp[i];
        if (!p->on || p->role == 2) continue;
        if (p->role == 1) {
            float r = s_ctl[C_STICK].rad, dx = (p->x - p->ox) / r, dy = (p->y - p->oy) / r, m = sqrtf(dx * dx + dy * dy);
            if (m > 1.0f) { dx /= m; dy /= m; }
            ax[SDL_CONTROLLER_AXIS_LEFTX] = (int16_t)(dx * 32767.0f);
            ax[SDL_CONTROLLER_AXIS_LEFTY] = (int16_t)(dy * 32767.0f);
            if (tt_menu_pointer_active()) {   /* (in the menus the stick is a d-pad too: every list and page answers that) */
                if (dy < -0.6f) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_UP;
                if (dy > 0.6f) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_DOWN;
                if (dx < -0.6f) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_LEFT;
                if (dx > 0.6f) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
            }
            continue;
        }
        for (j = C_A; j < C_N; j++) {
            const Ctl *c = &s_ctl[j];
            if (!ctl_hit(c, p->x, p->y, 1.25f)) continue;
            if (c->btn >= 200) menu = 1;
            else if (c->btn >= 100) ax[c->btn - 100] = 32767;
            else b |= 1u << c->btn;
        }
    }
    for (j = 0; j < SDL_CONTROLLER_BUTTON_MAX; j++)   /* a tap: held at least 80 ms */
        if (((b >> j) & 1) && !((s_touch_btn >> j) & 1)) hold(j, 80);
    s_touch_btn = b;
    memcpy(s_touch_ax, ax, sizeof ax);
    if (menu != s_menu_down) { s_menu_down = menu; push_key(SDL_SCANCODE_F10, menu); }
}
/* the settings panel (F10) by touch: a tap changes, a drag scrolls */
static int menu_touch(const AInputEvent *e)
{
    static float dx0, dy0, lasty, acc;
    static int dragging, down;
    int32_t what = AMotionEvent_getAction(e) & AMOTION_EVENT_ACTION_MASK;
    float x = AMotionEvent_getX(e, 0), y = AMotionEvent_getY(e, 0);
    int lh = xbox_GfxMenuRowHeight();
    if (lh < 8) lh = 8;
    if (what == AMOTION_EVENT_ACTION_DOWN) { down = 1; dragging = 0; dx0 = x; dy0 = y; lasty = y; acc = 0; }
    else if (what == AMOTION_EVENT_ACTION_MOVE && down) {
        if (!dragging && fabsf(y - dy0) > lh * 0.6f) dragging = 1;
        if (dragging) {
            acc += lasty - y; lasty = y;
            while (acc >= lh) { xbox_GfxMenuScroll(1); acc -= lh; }
            while (acc <= -lh) { xbox_GfxMenuScroll(-1); acc += lh; }
        }
    } else if (what == AMOTION_EVENT_ACTION_UP && down) {
        down = 0;
        if (!dragging) xbox_GfxMenuTap((int)dx0, (int)dy0);
    } else if (what == AMOTION_EVENT_ACTION_CANCEL) down = 0;
    return 1;
}
static void touch_event(const AInputEvent *e)
{
    int32_t act = AMotionEvent_getAction(e), what = act & AMOTION_EVENT_ACTION_MASK;
    size_t n = AMotionEvent_getPointerCount(e), i, pi = (size_t)((act & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT);
    int k;
    if (g_tta_launcher) {
        tta_launcher_touch(what == AMOTION_EVENT_ACTION_DOWN ? 0 : what == AMOTION_EVENT_ACTION_MOVE ? 1 : what == AMOTION_EVENT_ACTION_UP ? 2 : 3,
                           AMotionEvent_getX(e, 0), AMotionEvent_getY(e, 0));
        return;
    }
    if (xbox_GfxMenuIsOpen()) {   /* (the touch controls let go while the panel is up) */
        pthread_mutex_lock(&s_pl);
        memset(s_tp, 0, sizeof s_tp); touch_recompute();
        pthread_mutex_unlock(&s_pl);
        menu_touch(e);
        return;
    }
    if (touch_mode() == 2 && !s_msg_waiting) {   /* (touch controls off) */
        pthread_mutex_lock(&s_pl);
        memset(s_tp, 0, sizeof s_tp); touch_recompute();
        pthread_mutex_unlock(&s_pl);
        return;
    }
    pthread_mutex_lock(&s_pl);
    layout(s_win_w, s_win_h);
    if (!s_show_touch) { s_show_touch = 1; }
    if (what == AMOTION_EVENT_ACTION_DOWN || what == AMOTION_EVENT_ACTION_POINTER_DOWN) {
        size_t ix = what == AMOTION_EVENT_ACTION_DOWN ? 0 : pi;
        int32_t id = AMotionEvent_getPointerId(e, ix);
        float x = AMotionEvent_getX(e, ix), y = AMotionEvent_getY(e, ix);
        if (what == AMOTION_EVENT_ACTION_DOWN) for (k = 0; k < NTP; k++) s_tp[k].on = 0;
        for (k = 0; k < NTP; k++) if (!s_tp[k].on) break;
        if (k < NTP) {
            int on_btn = 0, j, stick_taken = 0;
            for (j = C_A; j < C_N; j++) if (ctl_hit(&s_ctl[j], x, y, 1.25f)) on_btn = 1;
            for (j = 0; j < NTP; j++) if (s_tp[j].on && s_tp[j].role == 1) stick_taken = 1;
            s_tp[k].on = 1; s_tp[k].id = id; s_tp[k].x = x; s_tp[k].y = y;
            if (tt_menu_pointer_active() && !on_btn) {
                /* a menu: a touch on the stick (where it rests) is the stick, anywhere else the pointer -- a tap is a click */
                const Ctl *c = &s_ctl[C_STICK];
                float ddx = x - c->x, ddy = y - c->y;
                int on_stick = !stick_taken && ddx * ddx + ddy * ddy <= c->rad * c->rad * 1.7f;
                s_tp[k].role = on_stick ? 1 : 2;
                if (on_stick) { s_tp[k].ox = c->x; s_tp[k].oy = c->y; }
                else { push_mouse(0, x, y); push_mouse(1, x, y); }
            } else {
            /* the stick: where the left thumb comes down in the left part of the screen (below the triggers) */
            s_tp[k].role = !on_btn && !stick_taken && x < s_win_w * 0.45f && y > s_win_h * 0.22f;
            if (s_tp[k].role == 1) { s_tp[k].ox = x; s_tp[k].oy = y; }
            }
        }
    } else if (what == AMOTION_EVENT_ACTION_MOVE) {
        for (i = 0; i < n; i++) {
            int32_t id = AMotionEvent_getPointerId(e, i);
            for (k = 0; k < NTP; k++) if (s_tp[k].on && s_tp[k].id == id) {
                s_tp[k].x = AMotionEvent_getX(e, i); s_tp[k].y = AMotionEvent_getY(e, i);
                if (s_tp[k].role == 2) push_mouse(0, s_tp[k].x, s_tp[k].y);
                if (s_tp[k].role == 1) {   /* the stick's centre follows a thumb that goes past its edge */
                    float r = s_ctl[C_STICK].rad, dx = s_tp[k].x - s_tp[k].ox, dy = s_tp[k].y - s_tp[k].oy, m = sqrtf(dx * dx + dy * dy);
                    if (m > r * 1.4f) { s_tp[k].ox = s_tp[k].x - dx / m * r * 1.4f; s_tp[k].oy = s_tp[k].y - dy / m * r * 1.4f; }
                }
            }
        }
    } else if (what == AMOTION_EVENT_ACTION_UP || what == AMOTION_EVENT_ACTION_CANCEL) {
        for (k = 0; k < NTP; k++) { if (s_tp[k].on && s_tp[k].role == 2) push_mouse(2, s_tp[k].x, s_tp[k].y); s_tp[k].on = 0; }
    } else if (what == AMOTION_EVENT_ACTION_POINTER_UP) {
        int32_t id = AMotionEvent_getPointerId(e, pi);
        for (k = 0; k < NTP; k++) if (s_tp[k].on && s_tp[k].id == id) { if (s_tp[k].role == 2) push_mouse(2, s_tp[k].x, s_tp[k].y); s_tp[k].on = 0; }
    }
    touch_recompute();
    pthread_mutex_unlock(&s_pl);
}

static int key_to_button(int32_t kc)
{
    switch (kc) {
    case AKEYCODE_BUTTON_A: return SDL_CONTROLLER_BUTTON_A;
    case AKEYCODE_BUTTON_B: return SDL_CONTROLLER_BUTTON_B;
    case AKEYCODE_BUTTON_X: return SDL_CONTROLLER_BUTTON_X;
    case AKEYCODE_BUTTON_Y: return SDL_CONTROLLER_BUTTON_Y;
    case AKEYCODE_BUTTON_L1: return SDL_CONTROLLER_BUTTON_LEFTSHOULDER;
    case AKEYCODE_BUTTON_R1: return SDL_CONTROLLER_BUTTON_RIGHTSHOULDER;
    case AKEYCODE_BUTTON_THUMBL: return SDL_CONTROLLER_BUTTON_LEFTSTICK;
    case AKEYCODE_BUTTON_THUMBR: return SDL_CONTROLLER_BUTTON_RIGHTSTICK;
    case AKEYCODE_BUTTON_START: return SDL_CONTROLLER_BUTTON_START;
    case AKEYCODE_BUTTON_SELECT: return SDL_CONTROLLER_BUTTON_BACK;
    case AKEYCODE_BUTTON_MODE: return SDL_CONTROLLER_BUTTON_GUIDE;
    case AKEYCODE_DPAD_UP: return SDL_CONTROLLER_BUTTON_DPAD_UP;
    case AKEYCODE_DPAD_DOWN: return SDL_CONTROLLER_BUTTON_DPAD_DOWN;
    case AKEYCODE_DPAD_LEFT: return SDL_CONTROLLER_BUTTON_DPAD_LEFT;
    case AKEYCODE_DPAD_RIGHT: return SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
    case AKEYCODE_DPAD_CENTER: return SDL_CONTROLLER_BUTTON_A;
    }
    return -1;
}
static SDL_Scancode key_to_scancode(int32_t kc)
{
    if (kc >= AKEYCODE_A && kc <= AKEYCODE_Z) return (SDL_Scancode)(SDL_SCANCODE_A + (kc - AKEYCODE_A));
    if (kc >= AKEYCODE_1 && kc <= AKEYCODE_9) return (SDL_Scancode)(SDL_SCANCODE_1 + (kc - AKEYCODE_1));
    if (kc >= AKEYCODE_F1 && kc <= AKEYCODE_F12) return (SDL_Scancode)(SDL_SCANCODE_F1 + (kc - AKEYCODE_F1));
    switch (kc) {
    case AKEYCODE_0: return SDL_SCANCODE_0;
    case AKEYCODE_ENTER: return SDL_SCANCODE_RETURN;
    case AKEYCODE_ESCAPE: return SDL_SCANCODE_ESCAPE;
    case AKEYCODE_SPACE: return SDL_SCANCODE_SPACE;
    case AKEYCODE_TAB: return SDL_SCANCODE_TAB;
    case AKEYCODE_DEL: return SDL_SCANCODE_BACKSPACE;
    case AKEYCODE_SHIFT_LEFT: return SDL_SCANCODE_LSHIFT;
    case AKEYCODE_SHIFT_RIGHT: return SDL_SCANCODE_RSHIFT;
    case AKEYCODE_CTRL_LEFT: return SDL_SCANCODE_LCTRL;
    case AKEYCODE_CTRL_RIGHT: return SDL_SCANCODE_RCTRL;
    case AKEYCODE_ALT_LEFT: return SDL_SCANCODE_LALT;
    case AKEYCODE_ALT_RIGHT: return SDL_SCANCODE_RALT;
    }
    return SDL_SCANCODE_UNKNOWN;
}
static int16_t ax16(float v) { if (v > 1.0f) v = 1.0f; if (v < -1.0f) v = -1.0f; return (int16_t)(v * 32767.0f); }

int tta_input_event(AInputEvent *e)
{
    int32_t type = AInputEvent_getType(e), src = AInputEvent_getSource(e), dev = AInputEvent_getDeviceId(e);
    int is_pad = (src & AINPUT_SOURCE_GAMEPAD) == AINPUT_SOURCE_GAMEPAD || (src & AINPUT_SOURCE_JOYSTICK) == AINPUT_SOURCE_JOYSTICK
              || ((src & AINPUT_SOURCE_DPAD) == AINPUT_SOURCE_DPAD && (src & AINPUT_SOURCE_KEYBOARD) != AINPUT_SOURCE_KEYBOARD);
    /* (2.0.5: a keyboard's arrows come as a d-pad too, and took a player's pad slot -- a keyboard stays a keyboard) */
    if (type == AINPUT_EVENT_TYPE_MOTION) {
        if ((src & AINPUT_SOURCE_TOUCHSCREEN) == AINPUT_SOURCE_TOUCHSCREEN) {
            int32_t w = AMotionEvent_getAction(e) & AMOTION_EVENT_ACTION_MASK;
            if (s_msg_waiting && w == AMOTION_EVENT_ACTION_UP) s_msg_ok = 1;
            touch_event(e);
            return 1;
        }
        if ((src & AINPUT_SOURCE_JOYSTICK) == AINPUT_SOURCE_JOYSTICK) {
            int k;
            float lt, rt;
            pthread_mutex_lock(&s_pl);
            k = pp_index(dev, 1);
            if (k >= 0) {
                PhysPad *p = &s_pp[k];
                p->ax[SDL_CONTROLLER_AXIS_LEFTX] = ax16(AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_X, 0));
                p->ax[SDL_CONTROLLER_AXIS_LEFTY] = ax16(AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_Y, 0));
                {   /* the right stick: Z / RZ on most pads (Xbox, PlayStation, most USB ones), RX / RY on some */
                    float zx = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_Z, 0), zy = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_RZ, 0);
                    float rx = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_RX, 0), ry = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_RY, 0);
                    if (fabsf(rx) + fabsf(ry) > fabsf(zx) + fabsf(zy)) { zx = rx; zy = ry; }
                    p->ax[SDL_CONTROLLER_AXIS_RIGHTX] = ax16(zx);
                    p->ax[SDL_CONTROLLER_AXIS_RIGHTY] = ax16(zy);
                }
                lt = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_LTRIGGER, 0);
                rt = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_RTRIGGER, 0);
                if (lt <= 0.0f) lt = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_BRAKE, 0);
                if (rt <= 0.0f) rt = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_GAS, 0);
                p->ax[SDL_CONTROLLER_AXIS_TRIGGERLEFT] = ax16(lt);
                p->ax[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] = ax16(rt);
                p->hat_x = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_HAT_X, 0);
                p->hat_y = AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_HAT_Y, 0);
                if (fabsf(AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_X, 0)) > 0.5f || fabsf(AMotionEvent_getAxisValue(e, AMOTION_EVENT_AXIS_Y, 0)) > 0.5f
                    || lt > 0.5f || rt > 0.5f || fabsf(p->hat_x) > 0.5f || fabsf(p->hat_y) > 0.5f) { s_show_touch = 0; s_pad_used_ms = now_ms(); }
            }
            pthread_mutex_unlock(&s_pl);
            return 1;
        }
        return 0;
    }
    if (type == AINPUT_EVENT_TYPE_KEY) {
        int32_t kc = AKeyEvent_getKeyCode(e), act = AKeyEvent_getAction(e), b = key_to_button(kc);
        int down = act == AKEY_EVENT_ACTION_DOWN;
        if (act == AKEY_EVENT_ACTION_MULTIPLE) return 0;
        if (kc == AKEYCODE_VOLUME_UP || kc == AKEYCODE_VOLUME_DOWN || kc == AKEYCODE_VOLUME_MUTE) return 0;   /* (the system's) */
        if (s_msg_waiting && !down && (kc == AKEYCODE_BUTTON_A || kc == AKEYCODE_BUTTON_START || kc == AKEYCODE_ENTER || kc == AKEYCODE_DPAD_CENTER)) s_msg_ok = 1;
        if (kc == AKEYCODE_BACK && !is_pad) {   /* the phone's back gesture: Start (the pause menu) */
            if (down && AKeyEvent_getRepeatCount(e) == 0) { pthread_mutex_lock(&s_pl); hold(SDL_CONTROLLER_BUTTON_START, 150); pthread_mutex_unlock(&s_pl); }
            return 1;
        }
        if (is_pad && (b >= 0 || kc == AKEYCODE_BUTTON_L2 || kc == AKEYCODE_BUTTON_R2 || kc == AKEYCODE_BACK)) {
            int k;
            pthread_mutex_lock(&s_pl);
            k = pp_index(dev, 1);
            if (k >= 0) {
                PhysPad *p = &s_pp[k];
                if (kc == AKEYCODE_BACK) b = SDL_CONTROLLER_BUTTON_B;   /* (some pads send their B as Back) */
                if (kc == AKEYCODE_BUTTON_L2) p->ax[SDL_CONTROLLER_AXIS_TRIGGERLEFT] = down ? 32767 : 0;
                else if (kc == AKEYCODE_BUTTON_R2) p->ax[SDL_CONTROLLER_AXIS_TRIGGERRIGHT] = down ? 32767 : 0;
                else if (down) p->btn |= 1u << b; else p->btn &= ~(1u << b);
                if (down) { s_show_touch = 0; s_pad_used_ms = now_ms(); }
            }
            pthread_mutex_unlock(&s_pl);
            return 1;
        }
        {
            SDL_Scancode sc = key_to_scancode(kc);
            if (sc != SDL_SCANCODE_UNKNOWN) {
                if (AKeyEvent_getRepeatCount(e) == 0 || !down) push_key(sc, down);
                return 1;
            }
        }
    }
    return 0;
}

/* ---------------- drawing: the touch controls, and the message screen ---------------- */

static GLuint s_ov_prog, s_ov_vbo, s_ov_vao, s_font_tex;
static GLint s_ov_loc_scr;
static stbtt_bakedchar s_glyph[2][96];   /* 0: the regular face, 1: the bold one (one atlas, side by side) */
static float s_font_px;
static GLuint s_img_tex;                    /* (the launcher's picture) */
static int s_img_w, s_img_h;
static int s_font_ok = -1;
typedef struct { float x, y, u, v, r, g, b, a, mode, hw, hh, rad; } OvVert;
#define OVMAX 6000
static OvVert s_ov[OVMAX];
static int s_ovn;

static const char s_ov_vs[] =
"#version 300 es\n"
"layout(location=0) in vec2 p; layout(location=1) in vec2 uv; layout(location=2) in vec4 col; layout(location=3) in vec4 prm;\n"
"uniform vec2 scr; out vec2 v_uv; out vec4 v_col; out vec4 v_prm;\n"
"void main() { gl_Position = vec4(p.x / scr.x * 2.0 - 1.0, 1.0 - p.y / scr.y * 2.0, 0.0, 1.0); v_uv = uv; v_col = col; v_prm = prm; }\n";
static const char s_ov_fs[] =
"#version 300 es\n"
"precision mediump float;\n"
"uniform sampler2D fnt; uniform sampler2D img; in vec2 v_uv; in vec4 v_col; in vec4 v_prm; out vec4 o;\n"
"void main() {\n"
"  if (v_prm.x < 0.5) { o = vec4(v_col.rgb, v_col.a * texture(fnt, v_uv).r); return; }\n"
"  if (v_prm.x > 3.5) { vec4 t = texture(img, v_uv); o = vec4(t.rgb, t.a * v_col.a); return; }\n"
"  vec2 q = abs(v_uv) - v_prm.yz + vec2(v_prm.w);\n"
"  float d = length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - v_prm.w;\n"
"  float a = clamp(0.5 - d, 0.0, 1.0);\n"
"  if (v_prm.x > 2.5) { o = vec4(v_col.rgb, v_col.a * a); return; }\n"   /* 3: flat */
"  if (v_prm.x > 1.5) { float t = max(1.5, min(v_prm.y, v_prm.z) * 0.07); a *= clamp(d + t + 0.5, 0.0, 1.0); o = vec4(v_col.rgb, v_col.a * a); return; }\n"   /* 2: a ring */
"  float rim = clamp(d + 3.5, 0.0, 1.0);\n"
"  vec3 c = mix(v_col.rgb, vec3(1.0), rim * 0.35);\n"
"  o = vec4(c, v_col.a * a);\n"
"}\n";

static GLuint ov_shader(GLenum t, const char *src)
{
    GLuint s = glCreateShader(t);
    GLint ok = 0;
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[512]; glGetShaderInfoLog(s, sizeof log, NULL, log); tta_log("overlay shader: %s", log); }
    return s;
}
static unsigned char *file_read(const char *path, long *n)
{
    FILE *f = fopen(path, "rb");
    unsigned char *d;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); *n = ftell(f); fseek(f, 0, SEEK_SET);
    d = (unsigned char *)malloc((size_t)*n);
    if (d && fread(d, 1, (size_t)*n, f) != (size_t)*n) { free(d); d = NULL; }
    fclose(f);
    return d;
}
/* the system's own face (Roboto), or the game's bundled one */
static void font_load(void)
{
    static const char *const reg[] = { "/system/fonts/Roboto-Regular.ttf", "/system/fonts/RobotoStatic-Regular.ttf", "/system/fonts/DroidSans.ttf", NULL };
    static const char *const bold[] = { "/system/fonts/Roboto-Medium.ttf", "/system/fonts/RobotoStatic-Medium.ttf", "/system/fonts/Roboto-Bold.ttf", "/system/fonts/DroidSans-Bold.ttf", NULL };
    char own[600], app[2][600];
    unsigned char *atlas = (unsigned char *)calloc(2048, 1024), *bmp = (unsigned char *)calloc(1024, 1024);
    int f, ok = 0;
    s_font_ok = 0;
    s_font_px = 64.0f;
    snprintf(own, sizeof own, "%s/fonts/Carlito-Bold.ttf", g_tta_dir);
    snprintf(app[0], sizeof app[0], "%s/fonts/Roboto-Regular.ttf", g_tta_dir);   /* (the app's own: the same on every device) */
    snprintf(app[1], sizeof app[1], "%s/fonts/Roboto-Medium.ttf", g_tta_dir);
    if (!atlas || !bmp) { free(atlas); free(bmp); return; }
    for (f = 0; f < 2; f++) {
        const char *const *list = f ? bold : reg;
        unsigned char *data = NULL;
        long n = 0;
        int i, y;
        data = file_read(app[f], &n);
        for (i = 0; list[i] && !data; i++) data = file_read(list[i], &n);
        if (!data) data = file_read(own, &n);
        if (!data) continue;
        memset(bmp, 0, 1024 * 1024);
        if (stbtt_BakeFontBitmap(data, 0, s_font_px, bmp, 1024, 1024, 32, 96, s_glyph[f]) > 0) {
            for (y = 0; y < 1024; y++) memcpy(atlas + (size_t)y * 2048 + f * 1024, bmp + (size_t)y * 1024, 1024);
            ok++;
        }
        free(data);
    }
    if (ok == 2) {
        glGenTextures(1, &s_font_tex);
        glBindTexture(GL_TEXTURE_2D, s_font_tex);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, 2048, 1024, 0, GL_RED, GL_UNSIGNED_BYTE, atlas);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        s_font_ok = 1;
    }
    free(bmp); free(atlas);
}
static int ov_init(void)
{
    GLuint vs, fs;
    GLint ok = 0;
    if (s_ov_prog) return 1;
    vs = ov_shader(GL_VERTEX_SHADER, s_ov_vs);
    fs = ov_shader(GL_FRAGMENT_SHADER, s_ov_fs);
    s_ov_prog = glCreateProgram();
    glAttachShader(s_ov_prog, vs); glAttachShader(s_ov_prog, fs);
    glLinkProgram(s_ov_prog);
    glGetProgramiv(s_ov_prog, GL_LINK_STATUS, &ok);
    glDeleteShader(vs); glDeleteShader(fs);
    if (!ok) { glDeleteProgram(s_ov_prog); s_ov_prog = 0; tta_log("overlay program did not link"); return 0; }
    s_ov_loc_scr = glGetUniformLocation(s_ov_prog, "scr");
    glUseProgram(s_ov_prog);
    glUniform1i(glGetUniformLocation(s_ov_prog, "fnt"), 0);
    glUniform1i(glGetUniformLocation(s_ov_prog, "img"), 1);
    glGenBuffers(1, &s_ov_vbo);
    glGenVertexArrays(1, &s_ov_vao);
    glBindVertexArray(s_ov_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_ov_vbo);
    glEnableVertexAttribArray(0); glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(OvVert), (void *)0);
    glEnableVertexAttribArray(1); glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(OvVert), (void *)8);
    glEnableVertexAttribArray(2); glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(OvVert), (void *)16);
    glEnableVertexAttribArray(3); glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(OvVert), (void *)32);
    if (s_font_ok < 0) font_load();
    return 1;
}
static void ov_quad(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1,
                    float r, float g, float b, float a, float mode, float hw, float hh, float rad)
{
    OvVert q[4];
    static const int ix[6] = { 0, 1, 2, 2, 1, 3 };
    int i;
    if (s_ovn + 6 > OVMAX) return;
    q[0] = (OvVert){ x0, y0, u0, v0, r, g, b, a, mode, hw, hh, rad };
    q[1] = (OvVert){ x1, y0, u1, v0, r, g, b, a, mode, hw, hh, rad };
    q[2] = (OvVert){ x0, y1, u0, v1, r, g, b, a, mode, hw, hh, rad };
    q[3] = (OvVert){ x1, y1, u1, v1, r, g, b, a, mode, hw, hh, rad };
    for (i = 0; i < 6; i++) s_ov[s_ovn++] = q[ix[i]];
}
static void ov_shape(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a)
{
    float m = 2.0f;
    ov_quad(cx - hw - m, cy - hh - m, cx + hw + m, cy + hh + m, -hw - m, -hh - m, hw + m, hh + m, r, g, b, a, 1.0f, hw, hh, rad);
}
static float ov_text_wf(int font, const char *s, float px)
{
    float x = 0, y = 0, k = px / s_font_px;
    stbtt_aligned_quad q;
    if (s_font_ok <= 0) return 0;
    for (; *s; s++) if (*s >= 32 && *s < 127) stbtt_GetBakedQuad(s_glyph[font], 1024, 1024, *s - 32, &x, &y, &q, 1);
    return x * k;
}
static void ov_textf(int font, const char *s, float x, float y, float px, float r, float g, float b, float a)   /* y: the baseline */
{
    float k = px / s_font_px, cx = 0, cy = 0;
    stbtt_aligned_quad q;
    if (s_font_ok <= 0) return;
    for (; *s; s++) {
        if (*s < 32 || *s >= 127) continue;
        stbtt_GetBakedQuad(s_glyph[font], 1024, 1024, *s - 32, &cx, &cy, &q, 1);
        ov_quad(x + q.x0 * k, y + q.y0 * k, x + q.x1 * k, y + q.y1 * k, (q.s0 + font) * 0.5f, q.t0, (q.s1 + font) * 0.5f, q.t1, r, g, b, a, 0.0f, 0, 0, 0);
    }
}
static float ov_text_w(const char *s, float px) { return ov_text_wf(1, s, px); }
static void ov_text(const char *s, float x, float y, float px, float r, float g, float b, float a) { ov_textf(1, s, x, y, px, r, g, b, a); }
static void ov_flush(int w, int h)
{
    if (!s_ovn) return;
    glUseProgram(s_ov_prog);
    glUniform2f(s_ov_loc_scr, (float)w, (float)h);
    glBindVertexArray(s_ov_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s_ov_vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(s_ovn * sizeof(OvVert)), s_ov, GL_STREAM_DRAW);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, s_img_tex);
    glBindSampler(1, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, s_font_tex);
    glBindSampler(0, 0);
    glDrawArrays(GL_TRIANGLES, 0, s_ovn);
    s_ovn = 0;
}

static void overlay_draw(int w, int h)
{
    GLint prog, vao, abuf, atex, tex0, smp0, fb, vp[4], bsrc, bdst, bsrca, bdsta, beq, beqa;
    GLboolean blend, depth, scis, sten, cull, cm[4], dm;
    int i;
    uint32_t btn;
    int16_t lt, rt;
    TPtr tp[NTP];
    float ak;
    int tm = touch_mode();
    if (tm == 2 || (tm == 0 && !s_show_touch) || xbox_GfxMenuIsOpen()) return;
    ak = touch_alpha();
    /* the renderer's state kept as it was */
    glGetIntegerv(GL_CURRENT_PROGRAM, &prog); glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &vao); glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &abuf);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &atex); glActiveTexture(GL_TEXTURE0); glGetIntegerv(GL_TEXTURE_BINDING_2D, &tex0); glGetIntegerv(GL_SAMPLER_BINDING, &smp0);
    glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &fb); glGetIntegerv(GL_VIEWPORT, vp);
    glGetIntegerv(GL_BLEND_SRC_RGB, &bsrc); glGetIntegerv(GL_BLEND_DST_RGB, &bdst); glGetIntegerv(GL_BLEND_SRC_ALPHA, &bsrca); glGetIntegerv(GL_BLEND_DST_ALPHA, &bdsta);
    glGetIntegerv(GL_BLEND_EQUATION_RGB, &beq); glGetIntegerv(GL_BLEND_EQUATION_ALPHA, &beqa);
    blend = glIsEnabled(GL_BLEND); depth = glIsEnabled(GL_DEPTH_TEST); scis = glIsEnabled(GL_SCISSOR_TEST); sten = glIsEnabled(GL_STENCIL_TEST); cull = glIsEnabled(GL_CULL_FACE);
    glGetBooleanv(GL_COLOR_WRITEMASK, cm); glGetBooleanv(GL_DEPTH_WRITEMASK, &dm);
    if (!ov_init()) return;
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
    glViewport(0, 0, w, h);
    glEnable(GL_BLEND); glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA); glBlendEquation(GL_FUNC_ADD);
    glDisable(GL_DEPTH_TEST); glDisable(GL_SCISSOR_TEST); glDisable(GL_STENCIL_TEST); glDisable(GL_CULL_FACE);
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

    pthread_mutex_lock(&s_pl);
    layout(w, h);
    btn = s_touch_btn | s_hold_btn; lt = s_touch_ax[SDL_CONTROLLER_AXIS_TRIGGERLEFT]; rt = s_touch_ax[SDL_CONTROLLER_AXIS_TRIGGERRIGHT];
    memcpy(tp, s_tp, sizeof tp);
    pthread_mutex_unlock(&s_pl);
    {   /* the stick: its ring where a thumb holds it, or where it rests */
        const Ctl *c = &s_ctl[C_STICK];
        float bx = c->x, by = c->y, kx = c->x, ky = c->y;
        for (i = 0; i < NTP; i++) if (tp[i].on && tp[i].role == 1) {
            float dx = tp[i].x - tp[i].ox, dy = tp[i].y - tp[i].oy, m = sqrtf(dx * dx + dy * dy);
            bx = tp[i].ox; by = tp[i].oy;
            if (m > c->rad) { dx *= c->rad / m; dy *= c->rad / m; }
            kx = bx + dx; ky = by + dy;
        }
        ov_shape(bx, by, c->rad, c->rad, c->rad, 0.15f, 0.15f, 0.15f, fminf(0.28f * ak, 0.9f));
        ov_shape(kx, ky, c->rad * 0.45f, c->rad * 0.45f, c->rad * 0.45f, 0.85f, 0.85f, 0.85f, fminf(0.45f * ak, 0.95f));
    }
    for (i = C_A; i < C_N; i++) {
        const Ctl *c = &s_ctl[i];
        int on = c->btn >= 200 ? s_menu_down : c->btn >= 100 ? ((c->btn - 100) == SDL_CONTROLLER_AXIS_TRIGGERLEFT ? lt : rt) > 0 : (int)((btn >> c->btn) & 1);
        float a = fminf((on ? 0.7f : 0.38f) * ak, 0.95f), px = c->hh * 1.1f, tw;
        if (c->hh < 0.45f * s_u) px = c->hh * 1.25f;
        ov_shape(c->x, c->y, c->hw, c->hh, c->rad, c->r * (on ? 1.0f : 0.8f), c->g * (on ? 1.0f : 0.8f), c->b * (on ? 1.0f : 0.8f), a);
        tw = ov_text_w(c->label, px);
        ov_text(c->label, c->x - tw * 0.5f, c->y + px * 0.34f, px, 1.0f, 1.0f, 1.0f, fminf((on ? 0.95f : 0.7f) * (ak < 1.0f ? ak : 1.0f), 1.0f));
    }
    ov_flush(w, h);

    glUseProgram((GLuint)prog); glBindVertexArray((GLuint)vao); glBindBuffer(GL_ARRAY_BUFFER, (GLuint)abuf);
    glBindTexture(GL_TEXTURE_2D, (GLuint)tex0); glBindSampler(0, (GLuint)smp0); glActiveTexture((GLenum)atex);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, (GLuint)fb); glViewport(vp[0], vp[1], vp[2], vp[3]);
    glBlendFuncSeparate((GLenum)bsrc, (GLenum)bdst, (GLenum)bsrca, (GLenum)bdsta); glBlendEquationSeparate((GLenum)beq, (GLenum)beqa);
    if (blend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
    if (depth) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (scis) glEnable(GL_SCISSOR_TEST); else glDisable(GL_SCISSOR_TEST);
    if (sten) glEnable(GL_STENCIL_TEST); else glDisable(GL_STENCIL_TEST);
    if (cull) glEnable(GL_CULL_FACE); else glDisable(GL_CULL_FACE);
    glColorMask(cm[0], cm[1], cm[2], cm[3]); glDepthMask(dm);
}

/* ---------------- screens of the app's own before the game (the launcher, messages) ---------------- */

/* drawn on the calling thread with a context of its own; the drawing objects are that context's (made again by
 * ov_init, dropped after) */
static EGLContext s_ui_ctx = EGL_NO_CONTEXT;
static int s_ui_w, s_ui_h;
int tta_ui_begin(int *w, int *h)
{
    EGLint at[] = { EGL_CONTEXT_MAJOR_VERSION, 3, EGL_NONE };
    if (s_game_draws || !egl_setup()) return 0;
    if (s_ui_ctx == EGL_NO_CONTEXT) {
        eglBindAPI(EGL_OPENGL_ES_API);
        s_ui_ctx = eglCreateContext(s_dpy, s_cfg, EGL_NO_CONTEXT, at);
        if (s_ui_ctx == EGL_NO_CONTEXT) return 0;
        s_ov_prog = 0; s_ov_vbo = 0; s_ov_vao = 0; s_font_tex = 0; s_font_ok = -1; s_img_tex = 0;
    }
    pthread_mutex_lock(&s_wl);
    if (!surface_for_window_locked()) { pthread_mutex_unlock(&s_wl); return 0; }
    eglMakeCurrent(s_dpy, s_surf, s_surf, s_ui_ctx);
    s_ui_w = s_win_w; s_ui_h = s_win_h;
    pthread_mutex_unlock(&s_wl);
    if (!ov_init()) return 0;
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, s_ui_w, s_ui_h);
    glClearColor(0.06f, 0.05f, 0.04f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    if (w) *w = s_ui_w;
    if (h) *h = s_ui_h;
    return 1;
}
void tta_ui_text(const char *t, float x, float y, float px, float r, float g, float b, float a) { ov_textf(0, t, x, y, px, r, g, b, a); }
float tta_ui_text_w(const char *t, float px) { return ov_text_wf(0, t, px); }
void tta_ui_textb(const char *t, float x, float y, float px, float r, float g, float b, float a) { ov_textf(1, t, x, y, px, r, g, b, a); }
float tta_ui_text_wb(const char *t, float px) { return ov_text_wf(1, t, px); }
void tta_ui_box(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a)   /* flat */
{
    float m = 2.0f;
    ov_quad(cx - hw - m, cy - hh - m, cx + hw + m, cy + hh + m, -hw - m, -hh - m, hw + m, hh + m, r, g, b, a, 3.0f, hw, hh, rad);
}
void tta_ui_ring(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a)
{
    float m = 2.0f;
    ov_quad(cx - hw - m, cy - hh - m, cx + hw + m, cy + hh + m, -hw - m, -hh - m, hw + m, hh + m, r, g, b, a, 2.0f, hw, hh, rad);
}
/* the launcher's picture (RGBA), drawn at x, y, s x s */
void tta_ui_image_set(const unsigned char *rgba, int w, int h)
{
    if (!s_img_tex) glGenTextures(1, &s_img_tex);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, s_img_tex);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4); glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glActiveTexture(GL_TEXTURE0);
    s_img_w = w; s_img_h = h;
}
int tta_ui_image_ready(void) { return s_img_tex != 0; }
void tta_ui_image(float x, float y, float s, float a)
{
    ov_quad(x, y, x + s, y + s, 0, 0, 1, 1, 1, 1, 1, a, 4.0f, 0, 0, 0);
}
void tta_ui_end(void)
{
    ov_flush(s_ui_w, s_ui_h);
    eglSwapBuffers(s_dpy, s_surf);
}
void tta_ui_done(void)
{
    if (s_ui_ctx == EGL_NO_CONTEXT) return;
    eglMakeCurrent(s_dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(s_dpy, s_ui_ctx);
    s_ui_ctx = EGL_NO_CONTEXT;
    s_ov_prog = 0; s_ov_vbo = 0; s_ov_vao = 0; s_font_tex = 0; s_font_ok = -1; s_img_tex = 0;
}
/* the screen's dots an inch (160 when unknown) */
float tta_dpi(void)
{
    static float d;
    if (!d) {
        if (g_tta_act) {
            AConfiguration *c = AConfiguration_new();
            AConfiguration_fromAssetManager(c, g_tta_act->assetManager);
            d = (float)AConfiguration_getDensity(c);
            AConfiguration_delete(c);
        }
        if (d < 100.0f || d > 1000.0f) d = 160.0f;
    }
    return d;
}
/* a pad's buttons (the first pad's: A, B, Start, the d-pad), for the screens before the game */
uint32_t tta_pad_buttons(void)
{
    uint32_t b;
    pthread_mutex_lock(&s_pl);
    b = s_pp[0].used ? s_pp[0].btn : 0;
    if (s_pp[0].used) {
        if (s_pp[0].hat_y < -0.5f || s_pp[0].ax[SDL_CONTROLLER_AXIS_LEFTY] < -20000) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_UP;
        if (s_pp[0].hat_y > 0.5f || s_pp[0].ax[SDL_CONTROLLER_AXIS_LEFTY] > 20000) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_DOWN;
        if (s_pp[0].hat_x < -0.5f || s_pp[0].ax[SDL_CONTROLLER_AXIS_LEFTX] < -20000) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_LEFT;
        if (s_pp[0].hat_x > 0.5f || s_pp[0].ax[SDL_CONTROLLER_AXIS_LEFTX] > 20000) b |= 1u << SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
    }
    pthread_mutex_unlock(&s_pl);
    return b;
}

void tta_ui_box(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a);
/* a message with an OK button, drawn until it is tapped. When the game already draws in the window, only logged. */
int tt_android_message(unsigned flags, const char *title, const char *msg, void *win)
{
    int ok = 0;
    (void)flags; (void)win;
    tta_log("[%s] %s", title ? title : "", msg ? msg : "");
    if (s_game_draws) return -1;
    s_msg_ok = 0; s_msg_waiting = 1;
    while (!s_msg_ok) {
        int w, h, line;
        float px, x0, y, maxw;
        const char *p;
        if (!tta_ui_begin(&w, &h)) break;
        ok = 1;
        px = h / 22.0f;
        if (px > tta_dpi() * 0.14f) px = tta_dpi() * 0.14f;   /* (a tablet: not huge) */
        {   /* a card in the middle: the title, the text, OK */
            float cw = fminf(w * 0.86f, px * 34.0f), cx0 = (w - cw) * 0.5f, ch, cy0, by;
            char lines[40][512];
            int nl = 0;
            x0 = cx0 + px * 1.6f; maxw = cw - px * 3.2f;
            p = msg ? msg : "";
            for (line = 0; *p && nl < 40; line++) {   /* (wrapped at spaces, its own line breaks kept) */
                int n = 0, lastsp = -1;
                char *buf = lines[nl];
                while (p[n] && p[n] != '\n' && n < 511) {
                    buf[n] = p[n]; buf[n + 1] = 0;
                    if (p[n] == ' ') lastsp = n;
                    if (ov_text_wf(0, buf, px) > maxw && lastsp > 0) { n = lastsp; break; }
                    n++;
                }
                buf[n] = 0; nl++;
                p += n;
                if (*p == '\n' || *p == ' ') p++;
            }
            ch = px * (1.6f + (title ? 2.4f : 0) + nl * 1.45f + 3.6f);
            if (ch > h * 0.94f) ch = h * 0.94f;
            cy0 = (h - ch) * 0.5f;
            tta_ui_box(w * 0.5f, h * 0.5f, w * 0.5f + 4, h * 0.5f + 4, 0, 0.067f, 0.071f, 0.082f, 1);
            tta_ui_box(w * 0.5f, cy0 + ch * 0.5f, cw * 0.5f, ch * 0.5f, px * 0.7f, 0.11f, 0.115f, 0.13f, 1);
            y = cy0 + px * 2.4f;
            if (title) { ov_textf(1, title, x0, y, px * 1.3f, 0.93f, 0.93f, 0.95f, 1.0f); y += px * 2.4f; }
            for (line = 0; line < nl; line++) {
                ov_textf(0, lines[line], x0, y, px, 0.78f, 0.79f, 0.82f, 1.0f);
                y += px * 1.45f;
            }
            by = cy0 + ch - px * 1.9f;
            tta_ui_box(cx0 + cw - px * 4.0f, by, px * 2.6f, px * 1.0f, px * 0.35f, 0.93f, 0.64f, 0.28f, 1);
            ov_textf(1, "OK", cx0 + cw - px * 4.0f - ov_text_wf(1, "OK", px) * 0.5f, by + px * 0.36f, px, 0.09f, 0.08f, 0.07f, 1);
        }
        tta_ui_end();
        usleep(50000);
    }
    tta_ui_done();
    s_msg_waiting = 0;
    return ok ? 0 : -1;
}

/* ---------------- sound: AAudio, fed from a ring the game queues into ---------------- */

#define ARING (1u << 15)   /* frames (stereo, 16-bit) */
static int16_t s_ar[ARING * 2];
static volatile uint32_t s_ar_w, s_ar_r;
static AAudioStream *s_as;
static volatile int s_as_lost;
static pthread_mutex_t s_al = PTHREAD_MUTEX_INITIALIZER;

static aaudio_data_callback_result_t a_cb(AAudioStream *st, void *ud, void *data, int32_t nf)
{
    int16_t *o = (int16_t *)data;
    uint32_t r = __atomic_load_n(&s_ar_r, __ATOMIC_ACQUIRE), w = __atomic_load_n(&s_ar_w, __ATOMIC_ACQUIRE), have = w - r, i;
    (void)st; (void)ud;
    if (have > (uint32_t)nf) have = (uint32_t)nf;
    for (i = 0; i < have; i++) { uint32_t k = (r + i) & (ARING - 1); o[i * 2] = s_ar[k * 2]; o[i * 2 + 1] = s_ar[k * 2 + 1]; }
    if (have < (uint32_t)nf) memset(o + have * 2, 0, (size_t)(nf - (int32_t)have) * 4);
    __atomic_store_n(&s_ar_r, r + have, __ATOMIC_RELEASE);
    return AAUDIO_CALLBACK_RESULT_CONTINUE;
}
static void a_err(AAudioStream *st, void *ud, aaudio_result_t e) { (void)st; (void)ud; tta_log("audio stream error %d", (int)e); s_as_lost = 1; }
static int a_open(void)
{
    AAudioStreamBuilder *b;
    if (AAudio_createStreamBuilder(&b) != AAUDIO_OK) return 0;
    AAudioStreamBuilder_setFormat(b, AAUDIO_FORMAT_PCM_I16);
    AAudioStreamBuilder_setChannelCount(b, 2);
    AAudioStreamBuilder_setSampleRate(b, 48000);
    AAudioStreamBuilder_setPerformanceMode(b, AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);
    AAudioStreamBuilder_setDataCallback(b, a_cb, NULL);
    AAudioStreamBuilder_setErrorCallback(b, a_err, NULL);
    if (AAudioStreamBuilder_openStream(b, &s_as) != AAUDIO_OK) { AAudioStreamBuilder_delete(b); s_as = NULL; set_err("AAudio: no output stream"); return 0; }
    AAudioStreamBuilder_delete(b);
    tta_log("audio: %d Hz, %d ch, burst %d", AAudioStream_getSampleRate(s_as), AAudioStream_getChannelCount(s_as), AAudioStream_getFramesPerBurst(s_as));
    s_as_lost = 0;
    if (!s_paused) AAudioStream_requestStart(s_as);
    return 1;
}
static int s_as_paused;
static void a_check(void)   /* a lost stream (headphones unplugged) opened again; paused with the app */
{
    pthread_mutex_lock(&s_al);
    if (s_as && s_as_lost) { AAudioStream_close(s_as); s_as = NULL; a_open(); }
    if (s_as && s_paused != s_as_paused) {
        s_as_paused = s_paused;
        if (s_paused) AAudioStream_requestPause(s_as); else AAudioStream_requestStart(s_as);
    }
    pthread_mutex_unlock(&s_al);
}
SDL_AudioDeviceID SDL_OpenAudioDevice(const char *dev, int cap, const SDL_AudioSpec *want, SDL_AudioSpec *have, int ch)
{
    int ok;
    (void)dev; (void)cap; (void)ch;
    if (want && (want->freq != 48000 || want->channels != 2 || want->format != AUDIO_S16SYS)) { set_err("only 48 kHz stereo 16-bit here"); return 0; }
    pthread_mutex_lock(&s_al);
    ok = s_as || a_open();
    pthread_mutex_unlock(&s_al);
    if (!ok) return 0;
    if (have && want) *have = *want;
    return 1;
}
void SDL_PauseAudioDevice(SDL_AudioDeviceID d, int on) { (void)d; (void)on; }
void SDL_CloseAudioDevice(SDL_AudioDeviceID d)
{
    (void)d;
    pthread_mutex_lock(&s_al);
    if (s_as) { AAudioStream_requestStop(s_as); AAudioStream_close(s_as); s_as = NULL; }
    pthread_mutex_unlock(&s_al);
}
SDL_AudioStatus SDL_GetAudioDeviceStatus(SDL_AudioDeviceID d) { (void)d; return s_as ? SDL_AUDIO_PLAYING : SDL_AUDIO_STOPPED; }
const char *SDL_GetCurrentAudioDriver(void) { return "AAudio"; }
Uint32 SDL_GetQueuedAudioSize(SDL_AudioDeviceID d)
{
    (void)d;
    a_check();
    return (__atomic_load_n(&s_ar_w, __ATOMIC_ACQUIRE) - __atomic_load_n(&s_ar_r, __ATOMIC_ACQUIRE)) * 4u;
}
int SDL_QueueAudio(SDL_AudioDeviceID d, const void *data, Uint32 len)
{
    const int16_t *s = (const int16_t *)data;
    uint32_t n = len / 4u, w = __atomic_load_n(&s_ar_w, __ATOMIC_ACQUIRE), r = __atomic_load_n(&s_ar_r, __ATOMIC_ACQUIRE), room = ARING - (w - r), i;
    (void)d;
    if (s_paused) return 0;   /* (in the background: dropped) */
    if (n > room) n = room;
    for (i = 0; i < n; i++) { uint32_t k = (w + i) & (ARING - 1); s_ar[k * 2] = s[i * 2]; s_ar[k * 2 + 1] = s[i * 2 + 1]; }
    __atomic_store_n(&s_ar_w, w + n, __ATOMIC_RELEASE);
    return 0;
}
