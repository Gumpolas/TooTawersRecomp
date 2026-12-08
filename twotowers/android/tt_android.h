/* tt_android.h -- (Android) what android_main.c (the activity) and sdl_android.c (the SDL2 the game is built
 * against, done here with EGL, AAudio and the activity's input) share. */
#ifndef TT_ANDROID_H
#define TT_ANDROID_H
#include <android/native_activity.h>
#include <android/native_window.h>
#include <android/input.h>
#include <pthread.h>
#include <stdint.h>

extern ANativeActivity *g_tta_act;
extern char g_tta_dir[512];          /* the game's folder: the app's files folder on the shared storage */

/* the window, from the activity's callbacks (the main thread) to the drawing thread */
void tta_window_created(ANativeWindow *w);
void tta_window_destroyed(ANativeWindow *w);
void tta_focus(int on);
void tta_paused(int on);

/* the activity's input events; 1 when used */
int tta_input_event(AInputEvent *e);

/* a message on the screen with a button; returns when it is tapped (or a pad's A / Start is pressed).
 * Drawn on the calling thread (with a context of its own) when the game is not drawing yet. */
int tt_android_message(unsigned flags, const char *title, const char *msg, void *win);

void tta_log(const char *fmt, ...);
#endif
