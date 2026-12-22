/* android_main.c -- (Android) the activity: a NativeActivity with no Java of its own.
 *
 * The game's folder is the app's files folder on the shared storage
 * (Android/data/com.twotowers.recomp/files): the game's own files (fonts, languages, heroes ...) are put there
 * from the app at the first start of each version; the disc's files go in its game_files folder, copied there
 * from a PC (the app says so until they are there). Then the game's main() runs on a thread of its own. */
#include <android/asset_manager.h>
#include <android/looper.h>
#include <android/native_activity.h>
#include <android/window.h>
#include <jni.h>
#include <malloc.h>
#include <math.h>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "tt_android.h"

#ifndef TT_ANDROID_VERSION
#define TT_ANDROID_VERSION "dev"
#endif

ANativeActivity *g_tta_act;
char g_tta_dir[512];
static AInputQueue *s_queue;
static int s_started;

extern int main(int argc, char **argv);

/* ---------------- the system's bars hidden (immersive), the screen kept on ---------------- */

static void jni_clear(JNIEnv *env) { if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env); }
static void immersive(ANativeActivity *a)
{
    JNIEnv *env = a->env;
    jobject act = a->clazz, win, dv, lp;
    jclass c;
    jmethodID m;
    c = (*env)->GetObjectClass(env, act);
    m = (*env)->GetMethodID(env, c, "getWindow", "()Landroid/view/Window;");
    if (!m) { jni_clear(env); return; }
    win = (*env)->CallObjectMethod(env, act, m);
    jni_clear(env);
    if (!win) return;
    c = (*env)->GetObjectClass(env, win);
    /* the picture also beside a camera hole in the screen (Android 9+: layoutInDisplayCutoutMode SHORT_EDGES) */
    m = (*env)->GetMethodID(env, c, "getAttributes", "()Landroid/view/WindowManager$LayoutParams;");
    if (m && (lp = (*env)->CallObjectMethod(env, win, m)) != NULL) {
        jclass lc = (*env)->GetObjectClass(env, lp);
        jfieldID f = (*env)->GetFieldID(env, lc, "layoutInDisplayCutoutMode", "I");
        if (f) {
            jmethodID sa = (*env)->GetMethodID(env, c, "setAttributes", "(Landroid/view/WindowManager$LayoutParams;)V");
            (*env)->SetIntField(env, lp, f, 1);
            if (sa) (*env)->CallVoidMethod(env, win, sa, lp);
        }
    }
    jni_clear(env);
    m = (*env)->GetMethodID(env, c, "getDecorView", "()Landroid/view/View;");
    if (!m) { jni_clear(env); return; }
    dv = (*env)->CallObjectMethod(env, win, m);
    jni_clear(env);
    if (!dv) return;
    c = (*env)->GetObjectClass(env, dv);
    m = (*env)->GetMethodID(env, c, "setSystemUiVisibility", "(I)V");
    /* HIDE_NAVIGATION | FULLSCREEN | LAYOUT_STABLE | LAYOUT_HIDE_NAVIGATION | LAYOUT_FULLSCREEN | IMMERSIVE_STICKY */
    if (m) (*env)->CallVoidMethod(env, dv, m, (jint)0x1706);
    jni_clear(env);
}

/* ---------------- the game's own files, from the app ---------------- */

static int mkdirs(const char *path)
{
    char b[600];
    size_t i;
    snprintf(b, sizeof b, "%s", path);
    for (i = 1; b[i]; i++) if (b[i] == '/') { b[i] = 0; mkdir(b, 0775); b[i] = '/'; }
    return mkdir(b, 0775) == 0 || errno == EEXIST;
}
/* assets/files.txt lists the files (a path a line); assets/version.txt is the version, kept in the folder once done */
static void extract_assets(void)
{
    AAssetManager *am = g_tta_act->assetManager;
    AAsset *a;
    char vpath[600], have[64] = "", want[64] = "";
    FILE *f;
    char *list, *line, *save;
    size_t n;
    int done = 0;
    a = AAssetManager_open(am, "version.txt", AASSET_MODE_BUFFER);
    if (a) { int k = AAsset_read(a, want, sizeof want - 1); if (k > 0) want[k] = 0; AAsset_close(a); }
    snprintf(vpath, sizeof vpath, "%s/android_version.txt", g_tta_dir);
    if ((f = fopen(vpath, "r"))) { if (!fgets(have, sizeof have, f)) have[0] = 0; fclose(f); }
    if (want[0] && !strcmp(have, want)) return;
    a = AAssetManager_open(am, "files.txt", AASSET_MODE_BUFFER);
    if (!a) { tta_log("no file list in the app"); return; }
    n = (size_t)AAsset_getLength(a);
    list = (char *)malloc(n + 1);
    if (!list) { AAsset_close(a); return; }
    memcpy(list, AAsset_getBuffer(a), n); list[n] = 0;
    AAsset_close(a);
    tta_log("putting the game's files in %s (version %s)", g_tta_dir, want);
    for (line = strtok_r(list, "\n", &save); line; line = strtok_r(NULL, "\n", &save)) {
        char dst[700], *sl;
        AAsset *src;
        FILE *o;
        char buf[1 << 16];
        int k;
        size_t len = strlen(line);
        if (len && line[len - 1] == '\r') line[--len] = 0;
        if (!len) continue;
        snprintf(dst, sizeof dst, "%s/%s", g_tta_dir, line);
        if ((sl = strrchr(dst, '/'))) { *sl = 0; mkdirs(dst); *sl = '/'; }
        {   /* (g/<path> in the app: the folder's own files, under a name the build tools keep as they are) */
            char an[700];
            snprintf(an, sizeof an, "g/%s", line);
            src = AAssetManager_open(am, an, AASSET_MODE_STREAMING);
        }
        if (!src) { tta_log("missing in the app: %s", line); continue; }
        if (!(o = fopen(dst, "wb"))) { tta_log("cannot write %s: %s", dst, strerror(errno)); AAsset_close(src); continue; }
        while ((k = AAsset_read(src, buf, sizeof buf)) > 0) fwrite(buf, 1, (size_t)k, o);
        fclose(o);
        AAsset_close(src);
        done++;
    }
    free(list);
    if ((f = fopen(vpath, "w"))) { fputs(want, f); fclose(f); }
    tta_log("%d files put in place", done);
}

/* the disc's files: game_files/default.xbe (any case) */
static int have_game_files(void)
{
    char d[600];
    DIR *dd;
    struct dirent *de;
    int ok = 0;
    snprintf(d, sizeof d, "%s/game_files", g_tta_dir);
    if (!(dd = opendir(d))) return 0;
    while ((de = readdir(dd)) != NULL) if (!strcasecmp(de->d_name, "default.xbe")) { ok = 1; break; }
    closedir(dd);
    return ok;
}

/* (1.0) the game's files from a disc image: an .iso in the app's folder, extracted on a thread of its own while a
 * progress screen shows; 1 when the game files are there afterwards */
extern int tt_android_iso_find(const char *game, char *out, int n);
extern int tt_android_iso_install(const char *game, const char *iso, void (*progress)(double, const char *), char *err, int errn);
extern int tta_ui_begin(int *w, int *h);
extern void tta_ui_end(void);
extern void tta_ui_done(void);
extern void tta_ui_box(float cx, float cy, float hw, float hh, float rad, float r, float g, float b, float a);
extern void tta_ui_text(const char *t, float x, float y, float px, float r, float g, float b, float a);
extern void tta_ui_textb(const char *t, float x, float y, float px, float r, float g, float b, float a);
extern float tta_dpi(void);
static char s_iso[600], s_iso_err[400], s_iso_file[200];
static volatile double s_iso_frac;
static volatile int s_iso_state;   /* 1 running, 2 done, 3 failed */
static void iso_progress(double f, const char *what) { s_iso_frac = f; snprintf(s_iso_file, sizeof s_iso_file, "%s", what ? what : ""); }
static void *iso_thread(void *a)
{
    (void)a;
    s_iso_state = tt_android_iso_install(g_tta_dir, s_iso, iso_progress, s_iso_err, sizeof s_iso_err) == 0 ? 2 : 3;
    return NULL;
}
static int have_game_files(void);
static int install_from_iso(void)
{
    pthread_t th;
    const char *name;
    if (!tt_android_iso_find(g_tta_dir, s_iso, sizeof s_iso)) return 0;
    name = strrchr(s_iso, '/'); name = name ? name + 1 : s_iso;
    tta_log("installing the game's files from %s", s_iso);
    s_iso_state = 1; s_iso_frac = 0; s_iso_err[0] = 0;
    if (pthread_create(&th, NULL, iso_thread, NULL) != 0) return 0;
    while (s_iso_state == 1) {
        int w, h;
        float px, cw, x0, y;
        char line[300];
        if (!tta_ui_begin(&w, &h)) { usleep(100000); continue; }
        px = h / 22.0f;
        if (px > tta_dpi() * 0.14f) px = tta_dpi() * 0.14f;
        cw = fminf(w * 0.86f, px * 34.0f); x0 = (w - cw) * 0.5f;
        tta_ui_box(w * 0.5f, h * 0.5f, w * 0.5f + 4, h * 0.5f + 4, 0, 0.067f, 0.071f, 0.082f, 1);
        y = h * 0.5f - px * 3.0f;
        tta_ui_textb("Installing the game from your disc image", x0, y, px * 1.2f, 0.93f, 0.93f, 0.95f, 1);
        y += px * 2.0f;
        tta_ui_text(name, x0, y, px * 0.85f, 0.58f, 0.60f, 0.65f, 1);
        y += px * 1.6f;
        tta_ui_box(w * 0.5f, y, cw * 0.5f, px * 0.35f, px * 0.35f, 0.16f, 0.17f, 0.19f, 1);
        tta_ui_box(x0 + cw * (float)s_iso_frac * 0.5f, y, cw * (float)s_iso_frac * 0.5f, px * 0.35f, px * 0.35f, 0.93f, 0.64f, 0.28f, 1);
        y += px * 1.8f;
        snprintf(line, sizeof line, "%d%%   %s", (int)(s_iso_frac * 100.0 + 0.5), s_iso_file);
        tta_ui_text(line, x0, y, px * 0.85f, 0.58f, 0.60f, 0.65f, 1);
        y += px * 1.6f;
        tta_ui_text("This takes a few minutes. Keep the app open.", x0, y, px * 0.85f, 0.58f, 0.60f, 0.65f, 1);
        tta_ui_end();
        usleep(100000);
    }
    tta_ui_done();
    pthread_join(th, NULL);
    if (s_iso_state == 2 && have_game_files()) {
        char m[900];
        snprintf(m, sizeof m, "The game is installed from %s.\n\nYou can delete the disc image from the phone now to free its space.", name);
        tt_android_message(0, "The Two Towers Recompiled", m, NULL);
        return 1;
    }
    {
        char m[900];
        snprintf(m, sizeof m, "The game could not be installed from %s:\n\n%s", name, s_iso_err[0] ? s_iso_err : "unknown error");
        tt_android_message(0, "The Two Towers Recompiled", m, NULL);
    }
    return 0;
}

static void *game_thread(void *arg)
{
    static char *argv[] = { "twotowers_recomp", NULL };
    const char *base = g_tta_act->externalDataPath ? g_tta_act->externalDataPath : g_tta_act->internalDataPath;
    (void)arg;
    snprintf(g_tta_dir, sizeof g_tta_dir, "%s", base ? base : "/sdcard/TwoTowers");
    mkdirs(g_tta_dir);
    setenv("TT_ANDROID_DIR", g_tta_dir, 1);
    /* (no PC launcher to start for the GLOS69 pack -- the app's own launcher makes it ready -- and textures_custom read once
     * as the game starts, not looked through again every two seconds on the drawing thread: a phone's storage is slow) */
    if (!getenv("RECOMP_ULTRA_BUILDER")) setenv("RECOMP_ULTRA_BUILDER", "", 1);
    if (!getenv("RECOMP_ULTRA_CUSTOM_NOWATCH")) setenv("RECOMP_ULTRA_CUSTOM_NOWATCH", "1", 1);
    {   /* the build's version, for the launcher */
    }
    if (chdir(g_tta_dir) != 0) tta_log("chdir %s: %s", g_tta_dir, strerror(errno));
    {   /* game_files made, so it is there to copy into */
        char gf[600];
        snprintf(gf, sizeof gf, "%s/game_files", g_tta_dir);
        mkdirs(gf);
    }
    extract_assets();
    while (!have_game_files()) {
        char m[1600];
        static int tried_iso;
        if (!tried_iso) { tried_iso = 1; if (install_from_iso()) break; }
        snprintf(m, sizeof m,
                 "The game's disc files are needed (they are not part of this app).\n\n"
                 "Connect the phone to a PC with a USB cable (File transfer), then either:\n\n"
                 "- copy everything in the game_files folder of your Two Towers Recompiled PC install (default.xbe and the "
                 "folders beside it) into Internal storage/Android/data/com.twotowers.recomp/files/game_files, or\n\n"
                 "- copy your disc image (.iso) into Internal storage/Android/data/com.twotowers.recomp/files\n\n"
                 "Then tap OK.");
        if (tt_android_message(0, "The Two Towers Recompiled", m, NULL) != 0) sleep(2);
        tried_iso = 0;   /* (an .iso put there now is tried at once) */
    }
    {   /* the launcher: Play, the mods, the textures, the settings */
        extern int tt_android_launcher(void);
        tt_android_launcher();
    }
    tta_log("starting the game in %s", g_tta_dir);
    main(1, argv);
    tta_log("the game ended");
    ANativeActivity_finish(g_tta_act);
    return NULL;
}

/* ---------------- the activity's callbacks (its main thread) ---------------- */

static int input_cb(int fd, int events, void *data)
{
    AInputQueue *q = (AInputQueue *)data;
    AInputEvent *e = NULL;
    (void)fd; (void)events;
    while (AInputQueue_getEvent(q, &e) >= 0) {
        int h;
        if (AInputQueue_preDispatchEvent(q, e)) continue;
        h = tta_input_event(e);
        AInputQueue_finishEvent(q, e, h);
    }
    return 1;
}
static void on_queue_created(ANativeActivity *a, AInputQueue *q)
{
    (void)a;
    s_queue = q;
    AInputQueue_attachLooper(q, ALooper_forThread(), 1, input_cb, q);
}
static void on_queue_destroyed(ANativeActivity *a, AInputQueue *q)
{
    (void)a;
    AInputQueue_detachLooper(q);
    if (s_queue == q) s_queue = NULL;
}
static void on_window_created(ANativeActivity *a, ANativeWindow *w) { (void)a; tta_window_created(w); }
static void on_window_destroyed(ANativeActivity *a, ANativeWindow *w) { (void)a; tta_window_destroyed(w); }
static void on_window_resized(ANativeActivity *a, ANativeWindow *w) { (void)a; tta_window_created(w); }
static void on_focus(ANativeActivity *a, int on) { if (on) immersive(a); }
static void on_pause(ANativeActivity *a) { (void)a; tta_paused(1); }
static void on_resume(ANativeActivity *a) { (void)a; tta_paused(0); immersive(a); }
static void on_destroy(ANativeActivity *a) { (void)a; tta_log("the app closed"); _exit(0); }

JNIEXPORT jint JNI_OnLoad(JavaVM *vm, void *r) { (void)vm; (void)r; return JNI_VERSION_1_6; }

JNIEXPORT void ANativeActivity_onCreate(ANativeActivity *a, void *saved, size_t n)
{
    (void)saved; (void)n;
    /* (Android 11+) no tags in the top byte of the heap's pointers: the recompiled code keeps host pointers as plain numbers */
    mallopt(-204 /* M_BIONIC_SET_HEAP_TAGGING_LEVEL */, 0 /* M_HEAP_TAGGING_LEVEL_NONE */);
    g_tta_act = a;
    a->callbacks->onNativeWindowCreated = on_window_created;
    a->callbacks->onNativeWindowDestroyed = on_window_destroyed;
    a->callbacks->onNativeWindowResized = on_window_resized;
    a->callbacks->onInputQueueCreated = on_queue_created;
    a->callbacks->onInputQueueDestroyed = on_queue_destroyed;
    a->callbacks->onWindowFocusChanged = on_focus;
    a->callbacks->onPause = on_pause;
    a->callbacks->onResume = on_resume;
    a->callbacks->onDestroy = on_destroy;
    ANativeActivity_setWindowFlags(a, AWINDOW_FLAG_KEEP_SCREEN_ON | AWINDOW_FLAG_FULLSCREEN, 0);
    immersive(a);
    if (!s_started) {
        pthread_t th;
        pthread_attr_t at;
        s_started = 1;
        pthread_attr_init(&at);
        pthread_attr_setstacksize(&at, 8u << 20);
        pthread_attr_setdetachstate(&at, PTHREAD_CREATE_DETACHED);
        pthread_create(&th, &at, game_thread, NULL);
    }
}
