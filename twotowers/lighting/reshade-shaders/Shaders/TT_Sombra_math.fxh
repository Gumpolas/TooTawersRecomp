// Variante "Sombra" del acabado SDR del mod. Filtro espacial sobre la imagen
// final: no es DLSS, no crea iluminacion ni geometria y no usa ray tracing.
// Diferencias con TT_Acabado: oscurece de verdad (curva multiplicativa que no
// aplasta el negro), contraste local relativo (tambien visible en sombras),
// paleta apagada que respeta tonos de piel y mascara de HUD segun el aspecto.
#ifndef TT_SOMBRA_MATH
#define TT_SOMBRA_MATH
float TS_Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }

// Posicion horizontal equivalente en una pantalla 16:9 con hud=edges, donde se
// midieron las zonas del HUD. anchor: -1 izquierda, 0 centro, 1 derecha.
// centred: hud=centre (HUD dentro del 4:3 central).
float TS_RefX(float x, float aspect, bool centred, int anchor)
{
    float k = aspect / (16.0 / 9.0);
    float x0 = centred ? 0.5 - 0.5 * (4.0 / 3.0) / aspect : 0.0;
    if (anchor < 0) return (x - x0) * k;
    if (anchor > 0) return 1.0 - ((1.0 - x0) - x) * k;
    return 0.5 + (x - 0.5) * k;
}
float TS_HudMask(float2 uv, float aspect, bool centred)
{
    float l = TS_RefX(uv.x, aspect, centred, -1);
    float r = TS_RefX(uv.x, aspect, centred, 1);
    float c = TS_RefX(uv.x, aspect, centred, 0);
    float in_l = smoothstep(-0.03, -0.01, l);       // fuera del 4:3 en hud=centre no hay HUD
    float in_r = 1.0 - smoothstep(1.01, 1.03, r);
    float health = in_l * (1.0 - smoothstep(0.34, 0.38, l)) * (1.0 - smoothstep(0.23, 0.27, uv.y));
    float orb = in_l * (1.0 - smoothstep(0.15, 0.19, l)) * smoothstep(0.63, 0.68, uv.y);
    float arrows = in_r * smoothstep(0.81, 0.85, r) * smoothstep(0.71, 0.76, uv.y);
    float subs = smoothstep(0.83, 0.88, uv.y) * smoothstep(0.15, 0.20, c) * (1.0 - smoothstep(0.80, 0.85, c));
    return 1.0 - max(max(health, orb), max(arrows, subs));
}

// Peso de piel: tonos calidos con R > G > B y croma moderado.
float TS_Skin(float3 c)
{
    float rg = c.r - c.g, gb = c.g - c.b;
    return saturate(rg * 8.0) * saturate(gb * 8.0) * (1.0 - saturate((rg - 0.35) * 6.0))
         * smoothstep(0.04, 0.12, c.r);
}

float3 TS_FinishPixel(float3 original, float fine_luma, float broad_luma, float2 uv, float aspect,
                      float amount, float clarity, float darkness, float contrast,
                      float saturation, float skin_keep, float split, bool protect_hud, bool hud_centred)
{
    float luma = TS_Luma(original);
    // 1. Contraste local relativo a la luz del entorno, en dos escalas. El limite
    //    de +-30 % evita halos; el termino 0.02 evita amplificar ruido en negro.
    float rel = clamp((luma - fine_luma) / (fine_luma + 0.02), -0.3, 0.3)
              + 0.5 * clamp((luma - broad_luma) / (broad_luma + 0.02), -0.3, 0.3);
    float t = saturate(luma * (1.0 + clarity * 0.5 * rel));
    // 2. Curva oscura: multiplica por un factor que va de m (negro) a 1 (blanco).
    //    Siempre creciente (pendiente m + 2(1-m)t > 0): no invierte ni aplasta
    //    el detalle de las sombras, solo las hace mas profundas en proporcion.
    float m = 1.0 - 0.4 * darkness;
    t = t * lerp(m, 1.0, t);
    // 3. Algo de cuerpo en medios tonos (curva S suave, sin tocar 0 ni 1).
    float s = t * t * (3.0 - 2.0 * t);
    t = lerp(t, s, contrast * 0.35 * smoothstep(0.03, 0.2, t));
    float3 color = original * (t / max(luma, 0.0001));
    color = luma > 0.0001 ? color : original;
    // 4. Paleta apagada; la piel conserva su color para que las caras no queden grises.
    float sat = lerp(saturation, 1.0, skin_keep * TS_Skin(original));
    color = lerp(TS_Luma(color).xxx, color, sat);
    // 5. Sombras levemente frias y luces levemente calidas, con la luminancia intacta.
    float3 tint = lerp(float3(0.94, 0.99, 1.08), float3(1.05, 1.0, 0.92), smoothstep(0.1, 0.7, t));
    tint /= TS_Luma(tint);
    color *= lerp(1.0, tint, split);
    float mask = protect_hud ? TS_HudMask(uv, aspect, hud_centred) : 1.0;
    return lerp(original, saturate(color), amount * mask);
}
#endif
