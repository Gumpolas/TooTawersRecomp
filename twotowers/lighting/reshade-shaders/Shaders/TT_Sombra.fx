// Variante "Sombra" del acabado, version 2 (22-12-2026). Va DEBAJO de DLSS5_Feed.
// Sobre la imagen ya tratada por DLSS anade:
//  - sombras de contacto calculadas con la profundidad real de la escena (TS_Contact)
//  - separacion de claros y sombras a gran escala, sin tocar el detalle (TS_Light)
//  - relieve fino, sombras profundas, paleta apagada y tinte frio/calido (como la v1)
//  - HUD devuelto de la imagen original, pixel a pixel (sin recuadros)
// Se adapta a la luz de la escena: los niveles de noche no se aplastan.
// Las texturas DLSS5_Before, DLSS5_Hud y DLSS5_Depth las rellena DLSS5_Feed.fx 2.0.
#include "ReShade.fxh"
#include "TT_Sombra_math.fxh"
uniform float TS_Amount < ui_label="Intensidad de la variante"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.0;
uniform float TS_Contact < ui_label="Sombras de contacto (profundidad)"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TS_ContactRadius < ui_label="Tamano de las sombras de contacto"; ui_type="slider"; ui_min=0.1; ui_max=8.0; > = 1.6;
uniform float TS_Light < ui_label="Claros y sombras a gran escala"; ui_type="slider"; ui_min=0.0; ui_max=1.5; > = 0.7;
uniform float TS_Clarity < ui_label="Relieve (roca, armaduras, ropa)"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.6;
uniform float TS_Darkness < ui_label="Profundidad de sombras"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.5;
uniform float TS_Night < ui_label="Luz extra en escenas oscuras"; ui_type="slider"; ui_min=0.0; ui_max=0.8; > = 0.32;
uniform float TS_Lift < ui_label="Luz general (pasos)"; ui_type="slider"; ui_min=-0.5; ui_max=0.8; > = 0.10;
uniform float TS_ShadowSat < ui_label="Color en las sombras"; ui_type="slider"; ui_min=0.5; ui_max=1.0; > = 1.0;
uniform float TS_Black < ui_label="Negros: quitar el velo gris de DLSS"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.85;
uniform float TS_Contrast < ui_label="Cuerpo en medios tonos"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.3;
uniform float TS_Saturation < ui_label="Saturacion (menos = paleta apagada)"; ui_type="slider"; ui_min=0.5; ui_max=1.2; > = 0.85;
uniform float TS_SkinKeep < ui_label="Conservar color de piel"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.8;
uniform float TS_Split < ui_label="Sombras frias / luces calidas"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.25;
uniform float TS_Vignette < ui_label="Esquinas oscuras"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.25;
uniform bool TS_ProtectHUD < ui_label="Proteger HUD y subtitulos"; > = true;
uniform bool TS_HudCentred < ui_label="El HUD esta centrado (hud=centre)"; > = false;
uniform int TS_Debug < ui_label="Vista de prueba"; ui_type="combo"; ui_items="Nada\0Sombras de contacto\0Luz a gran escala\0HUD\0Profundidad\0"; > = 0;
uniform float TS_FrameTime < source="frametime"; >;

// Compartidas con DLSS5_Feed.fx (mismo nombre, tamano y formato).
texture DLSS5_Depth { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = R32F; };
texture DLSS5_Hud { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = R8; };
#if BUFFER_COLOR_BIT_DEPTH == 16
texture DLSS5_Before { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGBA16F; };
#elif BUFFER_COLOR_BIT_DEPTH == 10
texture DLSS5_Before { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGB10A2; };
#else
texture DLSS5_Before { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGBA8; };
#endif
sampler sTSDepth { Texture = DLSS5_Depth; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };
sampler sTSHud { Texture = DLSS5_Hud; };
sampler sTSBefore { Texture = DLSS5_Before; };

texture TS_AoA { Width = BUFFER_WIDTH / 2; Height = BUFFER_HEIGHT / 2; Format = RG16F; };
texture TS_AoB { Width = BUFFER_WIDTH / 2; Height = BUFFER_HEIGHT / 2; Format = RG16F; };
texture TS_LumA { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R16F; MipLevels = 9; };
texture TS_LumB { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R16F; };
texture TS_LumC { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R16F; };
texture TS_Adapt { Width = 1; Height = 1; Format = R16F; };
texture TS_AdaptOld { Width = 1; Height = 1; Format = R16F; };
texture TS_HudA { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R16F; };
texture TS_HudOld { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R16F; };
texture TS_HudFill { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = R8; };
sampler sHudA { Texture = TS_HudA; };
sampler sHudOld { Texture = TS_HudOld; };
sampler sHudFill { Texture = TS_HudFill; };
sampler sAoA { Texture = TS_AoA; };
sampler sAoB { Texture = TS_AoB; };
sampler sLumA { Texture = TS_LumA; };
sampler sLumB { Texture = TS_LumB; };
sampler sLumC { Texture = TS_LumC; };
sampler sAdapt { Texture = TS_Adapt; };
sampler sAdaptOld { Texture = TS_AdaptOld; };

#define TS_EPS 0.004
#define TS_ASPECT (BUFFER_WIDTH * BUFFER_RCP_HEIGHT)
float TS_HudArea(float2 uv)
{
    float r = TS_RefX(uv.x, TS_ASPECT, TS_HudCentred, 1);
    float top = smoothstep(0.58, 0.62, r) * (1.0 - smoothstep(1.01, 1.03, r)) * (1.0 - smoothstep(0.17, 0.20, uv.y));
    return max(top, 1.0 - TS_HudMask(uv, TS_ASPECT, TS_HudCentred));
}
#include "TT_Luz.fxh"
float TS_Log(float3 c) { return log2(TS_Luma(c) + TS_EPS); }
float TS_Z(float2 uv) { return 1.0 / max(tex2Dlod(sTSDepth, float4(uv, 0, 0)).x, 0.0005); }
float3 TS_Pos(float2 uv, float z) { return float3((uv * 2.0 - 1.0) * float2(TS_ASPECT, 1.0) * 0.5 * z, z); }

// --- Sombras de contacto: 16 muestras en espiral alrededor de cada punto.
float2 AoPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float z = TS_Z(uv);
    float d = 1.0 / z;
    float fade = smoothstep(0.004, 0.012, d);                 // cielo y fondo lejano
    if (fade <= 0.0 || TS_Contact <= 0.0) return float2(1.0, z);
    float3 p = TS_Pos(uv, z);
    float2 e = BUFFER_PIXEL_SIZE * 2.0;
    float3 xr = TS_Pos(uv + float2(e.x, 0), TS_Z(uv + float2(e.x, 0))) - p;
    float3 xl = p - TS_Pos(uv - float2(e.x, 0), TS_Z(uv - float2(e.x, 0)));
    float3 yd = TS_Pos(uv + float2(0, e.y), TS_Z(uv + float2(0, e.y))) - p;
    float3 yu = p - TS_Pos(uv - float2(0, e.y), TS_Z(uv - float2(0, e.y)));
    float3 dx = abs(xr.z) < abs(xl.z) ? xr : xl;
    float3 dy = abs(yd.z) < abs(yu.z) ? yd : yu;
    float3 n = normalize(cross(dy, dx) + float3(0, 0, -1e-7));
    if (dot(n, p) > 0.0) n = -n;
    float R = TS_ContactRadius;
    float r_uv = clamp(R / z, 0.004, 0.16);                   // radio en altura de pantalla (tan = 0.5)
    R = r_uv * z;
    // Ruido entrelazado: el desenfoque 5x5 posterior lo elimina.
    float ang = 6.2831853 * frac(52.9829189 * frac(dot(floor(vp.xy), float2(0.06711056, 0.00583715))));
    float jit = frac(ang * 1.618);
    float occ = 0.0;
    [unroll] for (int i = 0; i < 16; i++)
    {
        float t = (i + jit + 0.25) / 16.25;
        float a = ang + i * 2.3999632;
        float2 o; sincos(a, o.y, o.x);
        float2 q = uv + o * (t * r_uv) * float2(1.0 / TS_ASPECT, 1.0);
        float3 v = TS_Pos(q, TS_Z(q)) - p;
        float vv = dot(v, v);
        float vn = dot(v, n) - 0.0025 * z;
        float f = saturate(1.0 - vv / (R * R * 1.5));
        occ += f * f * saturate(vn / sqrt(vv + 1e-5) * 1.25);
    }
    float ao = saturate(1.0 - occ / 16.0 * 2.6);
    return float2(lerp(1.0, ao, fade), z);
}
float2 AoBlur(sampler s, float2 uv, float2 dir)
{
    float2 c = tex2Dlod(s, float4(uv, 0, 0)).xy;
    float sum = c.x, w = 1.0;
    [unroll] for (int i = -4; i <= 4; i++)
    {
        if (i == 0) continue;
        float2 t = tex2Dlod(s, float4(uv + dir * i, 0, 0)).xy;
        float k = (1.0 - abs(float(i)) / 5.0) * saturate(1.0 - abs(t.y - c.y) / (0.03 * c.y + 1e-4));
        sum += t.x * k; w += k;
    }
    return float2(sum / w, c.y);
}
float2 AoHPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return AoBlur(sAoA, uv, float2(BUFFER_RCP_WIDTH * 2.0, 0)); }
float2 AoVPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return AoBlur(sAoB, uv, float2(0, BUFFER_RCP_HEIGHT * 2.0)); }

// --- Luz a gran escala: luminancia logaritmica desenfocada respetando bordes.
float LumPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float2 p = BUFFER_PIXEL_SIZE;
    return 0.25 * (TS_Log(tex2D(ReShade::BackBuffer, uv + p).rgb) + TS_Log(tex2D(ReShade::BackBuffer, uv - p).rgb)
                 + TS_Log(tex2D(ReShade::BackBuffer, uv + float2(p.x, -p.y)).rgb) + TS_Log(tex2D(ReShade::BackBuffer, uv + float2(-p.x, p.y)).rgb));
}
float LumBlur(sampler s, float2 uv, float2 dir)
{
    float c = tex2Dlod(s, float4(uv, 0, 0)).x, sum = 0.0, w = 0.0;
    [unroll] for (int i = -10; i <= 10; i++)
    {
        float t = tex2Dlod(s, float4(uv + dir * i, 0, 0)).x;
        float k = exp(-i * i / 50.0) * exp(-(t - c) * (t - c) / 3.0);
        sum += t * k; w += k;
    }
    return sum / w;
}
float LumHPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return LumBlur(sLumA, uv, float2(0.0055 / TS_ASPECT, 0)); }
float LumVPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return LumBlur(sLumB, uv, float2(0, 0.0055)); }
float AdaptPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float now = 0.0, w = 0.001;                              // sin contar las bandas negras
    [loop] for (int y = 0; y < 8; y++) [loop] for (int x = 0; x < 12; x++)
    {
        float t = tex2Dlod(sLumA, float4((x + 0.5) / 12.0, (y + 0.5) / 8.0, 0, 5)).x;
        float k = 0.02 + smoothstep(-7.8, -6.8, t);
        now += t * k; w += k;
    }
    now /= w;
    float old = tex2Dfetch(sAdaptOld, int2(0, 0)).x;
    if (old == 0.0 || old != old) return now;                 // primer fotograma
    return lerp(old, now, 1.0 - exp(-TS_FrameTime * 0.001 * 1.2));
}
float AdaptKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dfetch(sAdapt, int2(0, 0)).x; }

// --- HUD: lo que DLSS5_Feed ha visto quieto mientras el fondo se movia. En las zonas
// conocidas la marca tiene memoria (entra rapido, sale despacio: no parpadea) y se
// rellena el interior de los retratos y discos.

sampler sTSMv { Texture = DLSS5_MV; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };
// Con la camara quieta el Feed no puede distinguir el HUD: se conserva lo ultimo visto.
float TS_Moving()
{
    float s = 0.0;
    [loop] for (int i = 0; i < 16; i++)
    {
        float2 q = float2(frac(i * 0.618 + 0.1) * 0.8 + 0.1, (i + 0.5) / 16.0 * 0.5 + 0.3);
        float2 v = tex2Dlod(sTSMv, float4(q, 0, 0)).xy; v *= float2(BUFFER_WIDTH, BUFFER_HEIGHT);
        s += min(sqrt(dot(v, v)), 4.0);
    }
    return smoothstep(0.35, 1.2, s / 16.0);
}
float HudAccPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    if (TS_HudArea(uv) <= 0.0) return 0.0;
    float m = 0.0;
    [unroll] for (int y = 0; y < 4; y++) [unroll] for (int x = 0; x < 4; x++)
        m = max(m, tex2Dlod(sTSHud, float4(uv + (float2(x, y) - 1.5) * BUFFER_PIXEL_SIZE, 0, 0)).x);
    m = smoothstep(0.3, 0.7, m);
    float old = tex2Dlod(sHudOld, float4(uv, 0, 0)).x, dt = min(TS_FrameTime * 0.001, 0.1);
    return clamp(m, old - dt * lerp(0.004, 0.35, TS_Moving()), old + dt * 4.0);
}
float HudKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(sHudA, float4(uv, 0, 0)).x; }
float HudFillPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    if (TS_HudArea(uv) <= 0.0) return 0.0;
    float n = 0.0;
    [unroll] for (int k = 0; k < 16; k++)                     // rodeado de HUD = interior
    {
        float2 o; sincos(k * 0.3926991, o.y, o.x); o.x /= TS_ASPECT;
        float m = 0.0;
        [unroll] for (int i = 1; i <= 24; i++) m = max(m, tex2Dlod(sHudA, float4(uv + o * (i * 0.0046), 0, 0)).x);
        n += smoothstep(0.1, 0.4, m);
    }
    return max(smoothstep(9.5, 12.5, n), smoothstep(0.1, 0.4, tex2Dlod(sHudA, float4(uv, 0, 0)).x));
}
float TS_HudPixel(float2 uv)
{
    float mark = 0.0;
    [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++)
        mark += tex2Dlod(sTSHud, float4(uv + float2(x, y) * 1.5 * BUFFER_PIXEL_SIZE, 0, 0)).x / 9.0;
    return max(smoothstep(0.35, 0.7, mark), TS_HudArea(uv) * tex2D(sHudFill, uv).x);
}

// DLSS 5 sube un poco los negros. Compara la luz media de cada zona oscura con la de
// la imagen original y devuelve la diferencia (en pasos de luz): el detalle no cambia.
float TS_BlackLift(float2 uv, float2 px)
{
    float a = 0.0, b = 0.0;
    [unroll] for (int i = 0; i < 12; i++)
    {
        float2 o; sincos(i * 2.3999632, o.y, o.x);
        float4 q = float4(uv + o * sqrt((i + 0.5) / 12.0) * 9.0 * px, 0, 0);
        a += TS_Luma(tex2Dlod(TL_sBase, q).rgb); b += TS_Luma(tex2Dlod(sTSBefore, q).rgb);
    }
    a /= 12.0; b /= 12.0;
    float dark = 1.0 - smoothstep(0.05, 0.15, b);
    return clamp(log2((b + TS_EPS) / (a + TS_EPS)), -1.6, 0.0) * dark * TS_Black;
}

float4 TT_SombraPS(float4 position : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 original = tex2D(ReShade::BackBuffer, uv).rgb;
    if (TS_Amount <= 0.0) return float4(original, 1.0);
    float3 before = tex2D(sTSBefore, uv).rgb;
    // Fuego, chispas y brillos magicos: emiten luz, no reciben sombra. DLSS los apaga
    // un poco, asi que su color sale de la imagen original.
    float hi = max(before.r, max(before.g, before.b)), lo = min(before.r, min(before.g, before.b));
    float glow = smoothstep(0.30, 0.60, hi) * smoothstep(0.22, 0.45, hi - lo);
    if (TL_Debug > 0) return float4(original, 1.0);
    original = lerp(original, max(original, before), glow);
    float2 px = BUFFER_PIXEL_SIZE * (BUFFER_HEIGHT / 1080.0);
    float luma = TS_Luma(original), L = log2(luma + TS_EPS);
    float fine = 0.0;
    fine += TS_Log(tex2D(ReShade::BackBuffer, uv + float2(px.x, 0) * 1.6).rgb);
    fine += TS_Log(tex2D(ReShade::BackBuffer, uv - float2(px.x, 0) * 1.6).rgb);
    fine += TS_Log(tex2D(ReShade::BackBuffer, uv + float2(0, px.y) * 1.6).rgb);
    fine += TS_Log(tex2D(ReShade::BackBuffer, uv - float2(0, px.y) * 1.6).rgb);
    fine = (fine + L) / 5.0;
    float base = tex2D(sLumC, uv).x;
    float pivot = clamp(tex2Dfetch(sAdapt, int2(0, 0)).x, -5.5, -1.5);
    float day = smoothstep(-4.6, -2.6, pivot);                // 0 = noche, 1 = dia
    // Contacto con la profundidad; en los puntos de mucha luz pesa menos.
    float ao = tex2D(sAoA, uv).x;
    float shade = log2(max(ao, 0.06)) * TS_Contact * lerp(1.0, 0.45, smoothstep(0.35, 0.8, luma));
    // Gran escala, relieve medio y relieve fino por separado (en pasos de luz).
    float big = (base - pivot) * TS_Light * lerp(0.35, 0.65, day);
    float mid = clamp(L - base, -1.2, 1.2) * (TS_Clarity * 0.30 + TS_Contrast * 0.35);
    float tiny = clamp(L - fine, -0.5, 0.5) * TS_Clarity * 0.55;
    float down = lerp(TS_Night, -TS_Darkness, day) + TS_Lift;              // la noche se aclara una pizca
    float2 q = (uv - 0.5) * float2(1.15, 1.0);
    float vig = -TS_Vignette * smoothstep(0.12, 0.55, dot(q, q)) * 1.6;
    float delta = clamp(big + mid + tiny + down + shade + vig + TS_BlackLift(uv, px), -3.0, 1.0);
    delta = lerp(delta, clamp(delta, -0.05, 0.12), glow);
    float target = max(exp2(L + delta) - TS_EPS, 0.0);
    target = target < 0.6 ? target : 0.6 + 0.4 * (1.0 - exp(-(target - 0.6) / 0.4));  // hombro
    float3 color = luma > 0.0002 ? original * (target / luma) : original;
    float over = max(color.r, max(color.g, color.b));
    if (over > 1.0) color = lerp(TS_Luma(color).xxx, color, saturate((1.0 - target) / max(over - target, 1e-4)));
    float sat = lerp(TS_Saturation * lerp(TS_ShadowSat, 1.0, smoothstep(0.02, 0.22, target)), 1.0, max(glow, TS_SkinKeep * TS_Skin(original)));
    color = lerp(TS_Luma(color).xxx, color, sat);
    float3 tint = lerp(float3(0.94, 0.99, 1.08), float3(1.05, 1.0, 0.92), smoothstep(0.06, 0.5, target));
    color *= lerp(1.0, tint / TS_Luma(tint), TS_Split);
    float3 done = lerp(original, saturate(color), TS_Amount);
    // Tramado de 1/255: sin bandas en las sombras.
    float dn = frac(52.9829189 * frac(dot(position.xy, float2(0.06711056, 0.00583715)))) - 0.5;
    done = saturate(done + dn / 255.0);
    float hud = 0.0;
    if (TS_ProtectHUD)
    {
        hud = TS_HudPixel(uv);
        done = lerp(done, before, hud);
    }
    if (TS_Debug == 1) return float4(ao.xxx, 1.0);
    if (TS_Debug == 2) return float4(exp2(base).xxx, 1.0);
    if (TS_Debug == 3) return float4(hud.xxx, 1.0);
    if (TS_Debug == 4) return float4(frac(TS_Z(uv) * 0.1).xxx, 1.0);
    return float4(done, 1.0);
}
technique TT_Sombra < ui_label="Las Dos Torres - Luz y sombra 3 (oclusion, rebote, fuego, contacto y relieve)"; >
{
    pass { VertexShader=PostProcessVS; PixelShader=HudAccPS; RenderTarget=TS_HudA; }
    pass { VertexShader=PostProcessVS; PixelShader=HudKeepPS; RenderTarget=TS_HudOld; }
    pass { VertexShader=PostProcessVS; PixelShader=HudFillPS; RenderTarget=TS_HudFill; }
    TL_PASSES
    pass { VertexShader=PostProcessVS; PixelShader=AoPS; RenderTarget=TS_AoA; }
    pass { VertexShader=PostProcessVS; PixelShader=AoHPS; RenderTarget=TS_AoB; }
    pass { VertexShader=PostProcessVS; PixelShader=AoVPS; RenderTarget=TS_AoA; }
    pass { VertexShader=PostProcessVS; PixelShader=LumPS; RenderTarget=TS_LumA; }
    pass { VertexShader=PostProcessVS; PixelShader=LumHPS; RenderTarget=TS_LumB; }
    pass { VertexShader=PostProcessVS; PixelShader=LumVPS; RenderTarget=TS_LumC; }
    pass { VertexShader=PostProcessVS; PixelShader=AdaptPS; RenderTarget=TS_Adapt; }
    pass { VertexShader=PostProcessVS; PixelShader=AdaptKeepPS; RenderTarget=TS_AdaptOld; }
    pass { VertexShader=PostProcessVS; PixelShader=TT_SombraPS; }
}
