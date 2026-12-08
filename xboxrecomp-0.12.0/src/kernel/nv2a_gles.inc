/* nv2a_gles.inc -- (Android) the OpenGL 3.3 renderer on OpenGL ES 3.2 (or 3.0 with the base-vertex extension).
 *
 * Included by nv2a_gl.inc after its entry points are declared. gl_load() sees which kind of context it was given
 * (GL_VERSION "OpenGL ES ...") and, on ES, puts these in front of the few calls that differ:
 *   - the shaders' "#version 330 core" becomes "#version 320 es" (or 300 es) with default precisions;
 *   - pictures given or read as BGRA (GL_BGRA / UNSIGNED_INT_8_8_8_8_REV, which ES has not) go as RGBA bytes,
 *     red and blue swapped on the way;
 *   - glClearDepth is glClearDepthf, glDrawBuffer is glDrawBuffers with one buffer;
 *   - what ES does not have is left out: depth clamp, a sampler's LOD bias.
 * The same file is used on a PC with RECOMP_GLES=1 (an ES context from the desktop driver), to test it. */

static int g_gles;          /* the context is OpenGL ES */
static int g_gles_minor;    /* its minor version (3.x) */
static int g_gles_depth_clamp;

static void (APIENTRY *gles_ClearDepthf)(GLfloat);
static void (APIENTRY *gles_DrawBuffers)(GLsizei, const GLenum *);
static void (APIENTRY *gles_real_TexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void *);
static void (APIENTRY *gles_real_TexSubImage2D)(GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const void *);
static void (APIENTRY *gles_real_ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void *);
static void (APIENTRY *gles_real_PixelStorei)(GLenum, GLint);
static void (APIENTRY *gles_real_ShaderSource)(GLuint, GLsizei, const GLchar *const *, const GLint *);
static void (APIENTRY *gles_real_SamplerParameterf)(GLuint, GLenum, GLfloat);
static void (APIENTRY *gles_real_Enable)(GLenum);
static void (APIENTRY *gles_real_Disable)(GLenum);
static void (APIENTRY *gles_real_TexParameteri)(GLenum, GLenum, GLint);
static void (APIENTRY *gles_real_SamplerParameteri)(GLuint, GLenum, GLint);
static GLint g_gles_unpack_row, g_gles_pack_row;

static void APIENTRY gles_ClearDepth(GLdouble d) { gles_ClearDepthf((GLfloat)d); }
static void APIENTRY gles_DrawBuffer(GLenum b) { gles_DrawBuffers(1, &b); }

static int gles_is_bgra(GLenum fmt, GLenum type)
{
    return fmt == GL_BGRA && (type == GL_UNSIGNED_INT_8_8_8_8_REV || type == GL_UNSIGNED_BYTE);
}
/* one buffer for the conversions, grown as needed (only the GL thread converts) */
static uint32_t *gles_scratch(size_t bytes)
{
    static uint32_t *b; static size_t cap;
    if (bytes > cap) { uint32_t *n = (uint32_t *)realloc(b, bytes); if (!n) return NULL; b = n; cap = bytes; }
    return b;
}
/* rows of BGRA words (row length rl words, 0 = w) to tightly packed RGBA bytes */
static void *gles_swap_copy(const void *src, GLsizei w, GLsizei h, GLint rl)
{
    const uint32_t *s = (const uint32_t *)src;
    uint32_t *d, *o;
    GLsizei x, y;
    if (!src || w <= 0 || h <= 0) return NULL;
    if (rl <= 0) rl = w;
    o = d = gles_scratch((size_t)w * h * 4);
    if (!d) return NULL;
    for (y = 0; y < h; y++, s += rl)
        for (x = 0; x < w; x++) { uint32_t v = s[x]; *d++ = (v & 0xFF00FF00u) | ((v >> 16) & 0xFFu) | ((v & 0xFFu) << 16); }
    return o;
}
static void APIENTRY gles_TexImage2D(GLenum t, GLint l, GLint ifmt, GLsizei w, GLsizei h, GLint b, GLenum fmt, GLenum type, const void *px)
{
    if (gles_is_bgra(fmt, type)) {
        void *c = gles_swap_copy(px, w, h, g_gles_unpack_row);
        if (c) gles_real_PixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        gles_real_TexImage2D(t, l, GL_RGBA8, w, h, b, GL_RGBA, GL_UNSIGNED_BYTE, c);
        if (c) gles_real_PixelStorei(GL_UNPACK_ROW_LENGTH, g_gles_unpack_row);
        return;
    }
    gles_real_TexImage2D(t, l, ifmt, w, h, b, fmt, type, px);
}
static void APIENTRY gles_TexSubImage2D(GLenum t, GLint l, GLint x, GLint y, GLsizei w, GLsizei h, GLenum fmt, GLenum type, const void *px)
{
    if (gles_is_bgra(fmt, type)) {
        void *c = gles_swap_copy(px, w, h, g_gles_unpack_row);
        if (!c) return;
        gles_real_PixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        gles_real_TexSubImage2D(t, l, x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, c);
        gles_real_PixelStorei(GL_UNPACK_ROW_LENGTH, g_gles_unpack_row);
        return;
    }
    gles_real_TexSubImage2D(t, l, x, y, w, h, fmt, type, px);
}
static void APIENTRY gles_ReadPixels(GLint x, GLint y, GLsizei w, GLsizei h, GLenum fmt, GLenum type, void *px)
{
    if (gles_is_bgra(fmt, type) && w > 0 && h > 0) {
        uint32_t *c = gles_scratch((size_t)w * h * 4), *d = (uint32_t *)px;
        GLint rl = g_gles_pack_row > 0 ? g_gles_pack_row : w;
        GLsizei i, j;
        if (!c) return;
        gles_real_PixelStorei(GL_PACK_ROW_LENGTH, 0);
        gles_real_ReadPixels(x, y, w, h, GL_RGBA, GL_UNSIGNED_BYTE, c);
        gles_real_PixelStorei(GL_PACK_ROW_LENGTH, g_gles_pack_row);
        for (j = 0; j < h; j++, d += rl)
            for (i = 0; i < w; i++) { uint32_t v = c[(size_t)j * w + i]; d[i] = (v & 0xFF00FF00u) | ((v >> 16) & 0xFFu) | ((v & 0xFFu) << 16); }
        return;
    }
    gles_real_ReadPixels(x, y, w, h, fmt, type, px);
}
static void APIENTRY gles_PixelStorei(GLenum p, GLint v)
{
    if (p == GL_UNPACK_ROW_LENGTH) g_gles_unpack_row = v;
    else if (p == GL_PACK_ROW_LENGTH) g_gles_pack_row = v;
    gles_real_PixelStorei(p, v);
}
/* "#version 330 core" at the start of the first source: the ES version and default precisions */
static void APIENTRY gles_ShaderSource(GLuint s, GLsizei n, const GLchar *const *src, const GLint *len)
{
    static const char v330[] = "#version 330 core\n";
    const char *head = g_gles_minor >= 2
        ? "#version 320 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\n"
        : "#version 300 es\nprecision highp float;\nprecision highp int;\nprecision highp sampler2D;\n";
    const GLchar *v[16];
    GLsizei i;
    if (n <= 0 || n > 15 || len) { gles_real_ShaderSource(s, n, src, len); return; }
    for (i = 0; i < n; i++) v[i] = src[i];
    if (src[0] && !strncmp(src[0], v330, sizeof v330 - 1)) {
        v[0] = src[0] + sizeof v330 - 1;
        memmove(&v[1], &v[0], (size_t)n * sizeof v[0]);
        v[0] = head;
        n++;
    }
    gles_real_ShaderSource(s, n, v, NULL);
}
static void APIENTRY gles_SamplerParameterf(GLuint s, GLenum p, GLfloat v)
{
    if (p == 0x8501 /* GL_TEXTURE_LOD_BIAS: not in ES */) return;
    gles_real_SamplerParameterf(s, p, v);
}
/* GL_CLAMP (0x2900, a desktop GL 1 mode) has no ES counterpart: the edge */
static void APIENTRY gles_TexParameteri(GLenum t, GLenum p, GLint v)
{
    if (v == 0x2900) v = GL_CLAMP_TO_EDGE;
    gles_real_TexParameteri(t, p, v);
}
static void APIENTRY gles_SamplerParameteri(GLuint s, GLenum p, GLint v)
{
    if (v == 0x2900) v = GL_CLAMP_TO_EDGE;
    gles_real_SamplerParameteri(s, p, v);
}
static void APIENTRY gles_Enable(GLenum c)
{
    if (c == GL_DEPTH_CLAMP && !g_gles_depth_clamp) return;
    gles_real_Enable(c);
}
static void APIENTRY gles_Disable(GLenum c)
{
    if (c == GL_DEPTH_CLAMP && !g_gles_depth_clamp) return;
    gles_real_Disable(c);
}

/* which ES context; called by gl_load before the entry points are taken */
static void gles_detect(void)
{
    const GLubyte *(APIENTRY *gs)(GLenum) = (const GLubyte *(APIENTRY *)(GLenum))SDL_GL_GetProcAddress("glGetString");
    const char *v = gs ? (const char *)gs(GL_VERSION) : NULL;
    g_gles = v && !strncmp(v, "OpenGL ES", 9);
    if (g_gles) {
        int a = 3, b = 0;
        const char *p = v + 9;
        while (*p && (*p < '0' || *p > '9')) p++;
        if (sscanf(p, "%d.%d", &a, &b) == 2) g_gles_minor = a > 3 ? 9 : b;
    }
}
/* the entries ES has under other names (or not at all): may be missing when loaded by their GL names */
static int gles_optional(const char *name)
{
    return !strcmp(name, "ClearDepth") || !strcmp(name, "DrawBuffer") || !strcmp(name, "DrawElementsBaseVertex");
}
static void *gles_proc(const char *a, const char *b, const char *c)
{
    void *p = a ? SDL_GL_GetProcAddress(a) : NULL;
    if (!p && b) p = SDL_GL_GetProcAddress(b);
    if (!p && c) p = SDL_GL_GetProcAddress(c);
    return p;
}
static int gles_patch(void)
{
    *(void **)&gles_ClearDepthf = gles_proc("glClearDepthf", NULL, NULL);
    *(void **)&gles_DrawBuffers = gles_proc("glDrawBuffers", NULL, NULL);
    if (!gles_ClearDepthf || !gles_DrawBuffers) { fprintf(stderr, "  [GL] the ES driver lacks glClearDepthf / glDrawBuffers\n"); return 0; }
    p_glClearDepth = gles_ClearDepth;
    p_glDrawBuffer = gles_DrawBuffer;
    /* glDrawElementsBaseVertex: ES 3.2, or the OES / EXT extension on 3.0 / 3.1 (eglGetProcAddress may hand out
     * an entry for a name the driver does not have: the extension decides) */
    if (g_gles_minor < 2) {
        *(void **)&p_glDrawElementsBaseVertex = NULL;
        if (gl_has_ext("GL_OES_draw_elements_base_vertex")) *(void **)&p_glDrawElementsBaseVertex = gles_proc("glDrawElementsBaseVertexOES", NULL, NULL);
        else if (gl_has_ext("GL_EXT_draw_elements_base_vertex")) *(void **)&p_glDrawElementsBaseVertex = gles_proc("glDrawElementsBaseVertexEXT", NULL, NULL);
    }
    if (!p_glDrawElementsBaseVertex) { fprintf(stderr, "  [GL] the ES driver lacks glDrawElementsBaseVertex (ES 3.2 or its extension)\n"); return 0; }
    g_gles_depth_clamp = gl_has_ext("GL_EXT_depth_clamp");
    gles_real_TexImage2D = p_glTexImage2D; p_glTexImage2D = gles_TexImage2D;
    gles_real_TexSubImage2D = p_glTexSubImage2D; p_glTexSubImage2D = gles_TexSubImage2D;
    gles_real_ReadPixels = p_glReadPixels; p_glReadPixels = gles_ReadPixels;
    gles_real_PixelStorei = p_glPixelStorei; p_glPixelStorei = gles_PixelStorei;
    gles_real_ShaderSource = p_glShaderSource; p_glShaderSource = gles_ShaderSource;
    gles_real_SamplerParameterf = p_glSamplerParameterf; p_glSamplerParameterf = gles_SamplerParameterf;
    gles_real_TexParameteri = p_glTexParameteri; p_glTexParameteri = gles_TexParameteri;
    gles_real_SamplerParameteri = p_glSamplerParameteri; p_glSamplerParameteri = gles_SamplerParameteri;
    gles_real_Enable = p_glEnable; p_glEnable = gles_Enable;
    gles_real_Disable = p_glDisable; p_glDisable = gles_Disable;
    fprintf(stderr, "  [GL] OpenGL ES 3.%d: the ES path (BGRA as RGBA, ES shaders)\n", g_gles_minor);
    return 1;
}
