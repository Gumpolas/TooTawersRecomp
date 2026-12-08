/* (Android) included first in every file of the Android build (the toolchain file's -include). */
#ifndef TT_ANDROID_FORCE_H
#define TT_ANDROID_FORCE_H
/* (no system header here: a file may still define _GNU_SOURCE before its first one) */
#ifdef __cplusplus
extern "C" {
#endif
/* "/proc/self/exe" is the system's app_process here: the game's folder stands in for it (sdl_android.c) */
long tt_android_readlink(const char *path, char *buf, __SIZE_TYPE__ n);   /* (ssize_t, size_t) */
#ifdef __cplusplus
}
#endif
#ifndef TT_ANDROID_NO_READLINK_MACRO
#define readlink(p, b, n) tt_android_readlink(p, b, n)
#endif
/* (performance) getenv kept: the renderer asks for its testing switches on every draw, and bionic's getenv reads the
 * whole environment each time (the game's settings are a hundred and more variables) -- a phone's draw cost a few
 * microseconds in it. Answers kept until the environment is changed (setenv / unsetenv / putenv, all through here). */
#ifndef TT_ANDROID_NO_ENV_MACROS
#ifdef __cplusplus
extern "C" {
#endif
char *getenv(const char *name);   /* (the C library's own, declared before the macros: (getenv)(name) still reaches it) */
int setenv(const char *name, const char *value, int overwrite);
int unsetenv(const char *name);
int putenv(char *s);
char *tt_android_getenv(const char *name);
int tt_android_setenv(const char *name, const char *value, int overwrite);
int tt_android_unsetenv(const char *name);
int tt_android_putenv(char *s);
#ifdef __cplusplus
}
#endif
#define getenv(n) tt_android_getenv(n)
#define setenv(n, v, o) tt_android_setenv(n, v, o)
#define unsetenv(n) tt_android_unsetenv(n)
#define putenv(s) tt_android_putenv(s)
#endif
#endif
