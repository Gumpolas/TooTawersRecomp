/* env_cache.c -- (Android) getenv answered from a cache (tt_android_force.h): kept per name (by where the name is,
 * checked by its letters), dropped as a whole whenever the environment changes. */
#define TT_ANDROID_NO_ENV_MACROS
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#undef getenv
#undef setenv
#undef unsetenv
#undef putenv

#define EC_N 1024
typedef struct { const void *ptr; unsigned gen; char *val; char name[48]; } EcEnt;
static EcEnt s_ec[EC_N];
static volatile unsigned s_gen = 1;
static pthread_mutex_t s_el = PTHREAD_MUTEX_INITIALIZER;

char *tt_android_getenv(const char *name)
{
    uintptr_t h;
    EcEnt *e;
    char *v;
    size_t n;
    if (!name) return NULL;
    n = strlen(name);
    if (n >= sizeof s_ec[0].name) return getenv(name);
    h = ((uintptr_t)name >> 3) * 2654435761u;
    e = &s_ec[(h ^ (h >> 16)) & (EC_N - 1)];
    pthread_mutex_lock(&s_el);
    if (e->ptr == name && e->gen == s_gen && !strcmp(e->name, name)) { v = e->val; pthread_mutex_unlock(&s_el); return v; }
    v = getenv(name);
    e->ptr = name; e->gen = s_gen; e->val = v; memcpy(e->name, name, n + 1);
    pthread_mutex_unlock(&s_el);
    return v;
}
int tt_android_setenv(const char *name, const char *value, int overwrite)
{
    int r;
    pthread_mutex_lock(&s_el); r = setenv(name, value, overwrite); s_gen++; pthread_mutex_unlock(&s_el);
    return r;
}
int tt_android_unsetenv(const char *name)
{
    int r;
    pthread_mutex_lock(&s_el); r = unsetenv(name); s_gen++; pthread_mutex_unlock(&s_el);
    return r;
}
int tt_android_putenv(char *s)
{
    int r;
    pthread_mutex_lock(&s_el); r = putenv(s); s_gen++; pthread_mutex_unlock(&s_el);
    return r;
}
