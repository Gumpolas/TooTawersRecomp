#ifndef TT_LUZ
#define TT_LUZ
// Las Dos Torres - TT_Luz: iluminacion nueva hecha para este juego. No usa IA.
// Lo incluye TT_Sombra.fx y corre antes que el resto de ese filtro. Todo se calcula con la profundidad real:
//  1. Oclusion ambiental por sectores (32 bits por corte) y luz rebotada con su color.
//  2. Fuego que ilumina: antorchas, hogueras y magia alumbran suelo, paredes y personajes.
//  3. Resplandor de las llamas y rayos de luz que bajan del cielo claro.
//  4. Luna de noche, reflejos en piedra y agua, aire con distancia, humo iluminado por el fuego,
//     calor y chispas sobre las llamas, piel y hojas que dejan pasar la luz.
//  6. Rayos trazados contra la profundidad real: rebote, sombras largas, fuego y reflejos. Valen en cualquier tarjeta.
//  5. Oclusion en dos tamanos, segundo rebote, sombra dentro del relieve, metal que refleja y humo con sombras.
// Metodo de los sectores: Therrien, Levesque y Gilet, "Screen Space Indirect Lighting with
// Visibility Bitmask" (2023). Codigo escrito desde cero.
uniform float TL_Amount < ui_label="Intensidad total"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 1.0;
uniform float TL_AO < ui_label="Oclusion ambiental"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Shape < ui_label="Volumen (luz del cielo desde arriba)"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Relief < ui_label="Relieve de los materiales"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 0.85;
uniform float TL_Shine < ui_label="Brillo de metal y piedra"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_KeyShadow < ui_label="Sombra de la luz principal"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.65;
uniform float TL_Rim < ui_label="Luz en las siluetas"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 0.6;
uniform float TL_Hold < ui_label="Mantener el brillo del juego"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 1.0;
uniform float TL_Lift < ui_label="Claridad del conjunto"; ui_type="slider"; ui_min=0.9; ui_max=1.2; > = 1.03;
uniform float TL_Bounce < ui_label="Luz que rebota"; ui_type="slider"; ui_min=0.0; ui_max=3.0; > = 1.5;
uniform float TL_Radius < ui_label="Alcance"; ui_type="slider"; ui_min=0.5; ui_max=16.0; > = 3.2;
uniform float TL_Thick < ui_label="Grosor de los objetos"; ui_type="slider"; ui_min=0.05; ui_max=4.0; > = 0.8;
uniform float TL_Fire < ui_label="El fuego ilumina"; ui_type="slider"; ui_min=0.0; ui_max=4.0; > = 1.5;
uniform float TL_FireShadow < ui_type = "slider"; ui_min = 0.0; ui_max = 1.0; ui_label = "Sombras de antorchas y hogueras"; > = 0.75;
uniform float TL_FireRange < ui_label="Alcance del fuego"; ui_type="slider"; ui_min=2.0; ui_max=60.0; > = 18.0;
uniform float TL_Bloom < ui_label="Resplandor"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 0.38;
uniform float TL_Rays < ui_label="Rayos de luz"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 0.08;
uniform float TL_Moon < ui_label="Luz de luna"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Reflect < ui_label="Reflejos en piedra y agua"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Air < ui_label="Aire en la distancia"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Smoke < ui_label="Aire iluminado por el fuego"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 0.7;
uniform float TL_Heat < ui_label="Calor sobre las llamas"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Sparks < ui_label="Chispas"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Soft < ui_label="Piel y hojas"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Wide < ui_label="Oclusion grande (rincones, techos, bosque)"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.6;
uniform float TL_Multi < ui_label="Segundo rebote"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.5;
uniform float TL_Micro < ui_label="Sombra dentro del relieve"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Metal < ui_label="El metal refleja lo que le rodea"; ui_type="slider"; ui_min=0.0; ui_max=2.0; > = 1.0;
uniform float TL_Beams < ui_label="Sombras dentro del humo"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.8;
uniform float TL_Rt < ui_label="Rayos trazados: luz que rebota"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 1.0;
uniform float TL_RtSun < ui_label="Rayos trazados: largo de las sombras"; ui_type="slider"; ui_min=1.0; ui_max=30.0; > = 11.0;
uniform int TL_Debug < ui_label="Vista de prueba"; ui_type="combo"; ui_items="Nada\0Oclusion\0Rebote\0Fuego\0Resplandor y rayos\0Normales\0Profundidad\0Sin tratar\0Reflejos y humo\0Volcado\0"; > = 0;
uniform int TL_Frame < source="framecount"; >;
uniform float TL_Time < source="frametime"; >;
uniform float TL_Clock < source="timer"; >;

// Compartidas con DLSS5_Feed.fx y TT_Sombra.fx (mismo nombre, tamano y formato).
texture DLSS5_MV { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RG16F; };
sampler TL_sMV { Texture = DLSS5_MV; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };

#if BUFFER_HEIGHT > 1600   // 4K: la luz a 1/3 (1280x720), es suave y no se nota
#define TL_DIV 3
#else
#define TL_DIV 2
#endif
#define TL_W (BUFFER_WIDTH / TL_DIV)
#define TL_H (BUFFER_HEIGHT / TL_DIV)
#define TL_ASPECT (BUFFER_WIDTH * BUFFER_RCP_HEIGHT)
#define TL_PI 3.14159265
#define EM_W 160
#define EM_H 90
#define CELL_X 16
#define CELL_Y 9
texture TL_BarR { Width = 1; Height = BUFFER_HEIGHT; Format = R16F; };   // lo mas claro de cada fila y columna (bandas de cine)
texture TL_BarC { Width = BUFFER_WIDTH; Height = 1; Format = R16F; };
sampler TL_sBarR { Texture = TL_BarR; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };
sampler TL_sBarC { Texture = TL_BarC; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };
texture TL_NormA { Width = TL_W; Height = TL_H; Format = RGBA16F; };   // normal, z
texture TL_NormB { Width = TL_W; Height = TL_H; Format = RGBA16F; };
texture TL_Rad { Width = TL_W; Height = TL_H; Format = RGBA16F; MipLevels = 7; };   // luz lineal
texture TL_GiA { Width = TL_W; Height = TL_H; Format = RGBA16F; };      // rebote, oclusion
texture TL_Rt0 { Width = TL_W; Height = TL_H; Format = RGBA16F; };     // rayos: luz que traen, camino libre
texture TL_GiB { Width = TL_W; Height = TL_H; Format = RGBA16F; };
texture TL_Hist { Width = TL_W; Height = TL_H; Format = RGBA16F; };
texture TL_HistZ { Width = TL_W; Height = TL_H; Format = RG16F; };      // z, fotogramas acumulados
texture TL_AccZ { Width = TL_W; Height = TL_H; Format = RG16F; };
texture TL_Mess { Width = TL_W; Height = TL_H; Format = R8; MipLevels = 7; };   // donde hay hierba y hojas
texture TL_Em { Width = EM_W; Height = EM_H; Format = RGBA16F; };       // luz del fuego, z
texture TL_CellA { Width = CELL_X; Height = CELL_Y; Format = RGBA32F; };// color total, peso
texture TL_CellB { Width = CELL_X; Height = CELL_Y; Format = RGBA32F; };// posicion x peso
texture TL_CellAOld { Width = CELL_X; Height = CELL_Y; Format = RGBA32F; };
texture TL_CellBOld { Width = CELL_X; Height = CELL_Y; Format = RGBA32F; };
texture TL_List { Width = 12; Height = 2; Format = RGBA32F; };         // las 12 llamas mas fuertes: posicion y color
texture TL_B1 { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = RGBA16F; };
texture TL_B2 { Width = BUFFER_WIDTH / 8; Height = BUFFER_HEIGHT / 8; Format = RGBA16F; };
texture TL_B3 { Width = BUFFER_WIDTH / 16; Height = BUFFER_HEIGHT / 16; Format = RGBA16F; };
texture TL_B4 { Width = BUFFER_WIDTH / 32; Height = BUFFER_HEIGHT / 32; Format = RGBA16F; };
texture TL_B5 { Width = BUFFER_WIDTH / 64; Height = BUFFER_HEIGHT / 64; Format = RGBA16F; };
texture TL_U4 { Width = BUFFER_WIDTH / 32; Height = BUFFER_HEIGHT / 32; Format = RGBA16F; };
texture TL_U3 { Width = BUFFER_WIDTH / 16; Height = BUFFER_HEIGHT / 16; Format = RGBA16F; };
texture TL_U2 { Width = BUFFER_WIDTH / 8; Height = BUFFER_HEIGHT / 8; Format = RGBA16F; };
texture TL_Sky { Width = EM_W; Height = EM_H; Format = RGBA16F; };      // cielo claro
texture TL_Sun { Width = 1; Height = 1; Format = RGBA32F; };            // xy foco, fuerza, luz media
texture TL_SunOld { Width = 1; Height = 1; Format = RGBA32F; };
texture TL_Mean { Width = 1; Height = 1; Format = RGBA32F; };           // cuanto hay que devolver para no oscurecer
texture TL_MeanOld { Width = 1; Height = 1; Format = RGBA32F; };
texture TL_RayA { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = RGBA16F; };
texture TL_RayB { Width = BUFFER_WIDTH / 4; Height = BUFFER_HEIGHT / 4; Format = RGBA16F; };
texture TL_Haze { Width = 1; Height = 1; Format = RGBA32F; };           // color del aire lejano, cuanto fondo se ve
texture TL_HazeOld { Width = 1; Height = 1; Format = RGBA32F; };
texture TL_RefA { Width = TL_W; Height = TL_H; Format = RGBA16F; };     // reflejo, fuerza
texture TL_RefB { Width = TL_W; Height = TL_H; Format = RGBA16F; };
texture TL_ScatB { Width = TL_W; Height = TL_H; Format = RGBA16F; };
texture TL_Scat { Width = TL_W; Height = TL_H; Format = RGBA16F; };     // aire iluminado por el fuego
#if BUFFER_COLOR_BIT_DEPTH == 16
texture TL_Base { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGBA16F; };
#elif BUFFER_COLOR_BIT_DEPTH == 10
texture TL_Base { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGB10A2; };
#else
texture TL_Base { Width = BUFFER_WIDTH; Height = BUFFER_HEIGHT; Format = RGBA8; };
#endif
sampler TL_sBase { Texture = TL_Base; };
#define TL_SMP(n, t) sampler n { Texture = t; AddressU = CLAMP; AddressV = CLAMP; };
#define TL_PNT(n, t) sampler n { Texture = t; MinFilter = POINT; MagFilter = POINT; MipFilter = POINT; };
TL_PNT(TL_sNormA, TL_NormA) TL_PNT(TL_sNormB, TL_NormB) TL_SMP(TL_sRad, TL_Rad)
TL_PNT(TL_sRt0, TL_Rt0) TL_PNT(TL_sGiA, TL_GiA) TL_PNT(TL_sGiB, TL_GiB) TL_SMP(TL_sHist, TL_Hist) TL_PNT(TL_sHistZ, TL_HistZ) TL_PNT(TL_sAccZ, TL_AccZ)
TL_SMP(TL_sMess, TL_Mess) TL_PNT(TL_sEm, TL_Em) TL_SMP(TL_sEmL, TL_Em)
TL_PNT(TL_sCellA, TL_CellA) TL_PNT(TL_sCellB, TL_CellB) TL_PNT(TL_sCellAOld, TL_CellAOld) TL_PNT(TL_sCellBOld, TL_CellBOld)
TL_PNT(TL_sList, TL_List) TL_SMP(TL_sB1, TL_B1) TL_SMP(TL_sB2, TL_B2) TL_SMP(TL_sB3, TL_B3) TL_SMP(TL_sB4, TL_B4) TL_SMP(TL_sB5, TL_B5)
TL_SMP(TL_sU4, TL_U4) TL_SMP(TL_sU3, TL_U3) TL_SMP(TL_sU2, TL_U2)
TL_PNT(TL_sHaze, TL_Haze) TL_PNT(TL_sHazeOld, TL_HazeOld) TL_SMP(TL_sRefA, TL_RefA) TL_SMP(TL_sRefB, TL_RefB) TL_SMP(TL_sScat, TL_Scat) TL_SMP(TL_sScatB, TL_ScatB)
TL_PNT(TL_sMean, TL_Mean) TL_PNT(TL_sMeanOld, TL_MeanOld)
TL_SMP(TL_sSky, TL_Sky) TL_PNT(TL_sSun, TL_Sun) TL_PNT(TL_sSunOld, TL_SunOld) TL_SMP(TL_sRayA, TL_RayA) TL_SMP(TL_sRayB, TL_RayB)

float TL_Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float3 TL_Lin(float3 c) { return pow(saturate(c), 2.2); }
float3 TL_Gam(float3 c) { return pow(max(c, 0.0), 1.0 / 2.2); }
float TL_RawD(float2 uv) { return tex2Dlod(sTSDepth, float4(uv, 0, 0)).x; }
float TL_Zof(float2 uv) { return 1.0 / max(TL_RawD(uv), 0.0005); }
float3 TL_Pos(float2 uv, float z) { return float3((uv * 2.0 - 1.0) * float2(TL_ASPECT, 1.0) * 0.5 * z, z); }
float TL_Near(float z) { return smoothstep(0.004, 0.012, 1.0 / z); }       // 0 = cielo o fondo lejano
float TL_HudAt(float2 uv) { return saturate(max(smoothstep(0.3, 0.7, tex2Dlod(sTSHud, float4(uv, 0, 0)).x), tex2Dlod(sHudFill, float4(uv, 0, 0)).x)); }
float TL_HudSrc(float2 uv, float3 c) { return max(TL_HudAt(uv), saturate(TS_HudArea(uv)) * (1.0 - smoothstep(1.02, 1.25, c.r / max(max(c.g, c.b), 0.01)))); }
float TL_HudWide(float2 uv)
{
    float m = TL_HudAt(uv); float2 e = BUFFER_PIXEL_SIZE * max(1.0, BUFFER_HEIGHT / 1080.0);
    [unroll] for (int i = 0; i < 8; i++) { float2 o; sincos(i * 0.785398, o.y, o.x); m = max(m, TL_HudAt(uv + o * e * (i % 2 ? 1.5 : 3.0))); }
    return m;
}
float TL_IGN(float2 p) { return frac(52.9829189 * frac(dot(p, float2(0.06711056, 0.00583715)))); }
uint TL_Bits(uint v)
{
    v = v - ((v >> 1) & 0x55555555u);
    v = (v & 0x33333333u) + ((v >> 2) & 0x33333333u);
    return (((v + (v >> 4)) & 0x0F0F0F0Fu) * 0x01010101u) >> 24;
}
// Llamas, chispas y magia: muy claras y con mucho color calido (o azul electrico).
float TL_Emits(float3 c)
{
    float hi = max(c.r, max(c.g, c.b)), lo = min(c.r, min(c.g, c.b));
    float warm = smoothstep(0.55, 0.85, c.r) * smoothstep(0.25, 0.50, c.r - c.b) * step(c.b, c.g + 0.05) * smoothstep(0.18, 0.34, c.g);
    float magic = smoothstep(0.70, 0.95, c.b) * smoothstep(0.30, 0.55, c.b - c.r);
    return max(warm, magic * 0.6) * step(0.001, hi - lo);
}

float4 TL_BasePS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(ReShade::BackBuffer, float4(uv, 0, 0)); }
// ---------------- normales ----------------
float4 TL_NormPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float z = TL_Zof(uv);
    float3 p = TL_Pos(uv, z);
    float2 e = BUFFER_PIXEL_SIZE * 2.0;
    float3 xr = TL_Pos(uv + float2(e.x, 0), TL_Zof(uv + float2(e.x, 0))) - p, xl = p - TL_Pos(uv - float2(e.x, 0), TL_Zof(uv - float2(e.x, 0)));
    float3 yd = TL_Pos(uv + float2(0, e.y), TL_Zof(uv + float2(0, e.y))) - p, yu = p - TL_Pos(uv - float2(0, e.y), TL_Zof(uv - float2(0, e.y)));
    float3 dx = abs(xr.z) < abs(xl.z) ? xr : xl, dy = abs(yd.z) < abs(yu.z) ? yd : yu;
    float3 n = normalize(cross(dy, dx) + float3(0, 0, -1e-7));
    return float4(dot(n, p) > 0.0 ? -n : n, z);
}
// 1/z es recta en cualquier plano: si no lo es, hay un borde. Una silueta sola da poco de media; la hierba, mucho.
float TL_MessPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float d = max(TL_RawD(uv), 0.0005), m = 0.0;
    [unroll] for (int i = 0; i < 8; i++)
    {
        float2 o; sincos(i * TL_PI / 8.0, o.y, o.x);
        o *= (2.0 + (i % 4) * 2.5) * BUFFER_RCP_HEIGHT * max(1.0, BUFFER_HEIGHT / 1080.0) * float2(1.0 / TL_ASPECT, 1.0);
        m += smoothstep(0.02, 0.06, abs(TL_RawD(uv + o) + TL_RawD(uv - o) - 2.0 * d) / d);
    }
    return m / 8.0;
}
float TL_MessAt(float2 uv) { return smoothstep(0.16, 0.42, tex2Dlod(TL_sMess, float4(uv, 0, 4.0)).x * 0.6 + tex2Dlod(TL_sMess, float4(uv, 0, 3.0)).x * 0.4); }
// Suaviza las caras planas de los modelos de 2002 sin redondear esquinas.
float4 TL_NormBlur(sampler s, float2 uv, float2 dir)
{
    float4 c = tex2Dlod(s, float4(uv, 0, 0));
    float3 sum = c.xyz;
    [unroll] for (int i = -4; i <= 4; i++)
    {
        if (i == 0) continue;
        float4 t = tex2Dlod(s, float4(uv + dir * i, 0, 0));
        float k = exp(-i * i / 9.0) * saturate(1.0 - abs(t.w - c.w) / (0.02 * c.w)) * smoothstep(0.55, 0.9, dot(t.xyz, c.xyz));
        sum += t.xyz * k;
    }
    return float4(normalize(sum), c.w);
}
float4 TL_NormHPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_NormBlur(TL_sNormA, uv, float2(BUFFER_RCP_WIDTH * 4.0, 0)); }
float4 TL_NormVPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_NormBlur(TL_sNormB, uv, float2(0, BUFFER_RCP_HEIGHT * 4.0)); }

// ---------------- luz de partida ----------------
float4 TL_RadPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 c = tex2Dlod(ReShade::BackBuffer, float4(uv, 0, 0)).rgb;
    float keep = 1.0 - TL_HudAt(uv);
    float em = TL_Emits(c); float3 l = TL_Lin(c);
    float3 again = 0.0;
    float2 pv = uv + tex2Dlod(TL_sMV, float4(uv, 0, 0)).xy * BUFFER_PIXEL_SIZE;
    if (TL_Multi > 0.0 && all(pv == saturate(pv)))
    {
        again = tex2Dlod(TL_sHist, float4(pv, 0, 0)).rgb;
        if (any(again != again)) again = 0.0;
        again = min(again, 1.0) * l / max(max(l.r, max(l.g, l.b)), 0.02) * 0.45 * TL_Multi * (1.0 - em) * TL_Near(TL_Zof(uv));
    }
    return float4((l * (1.0 + 3.0 * em) + again) * keep, TL_Luma(l) * (1.0 - em) * keep);   // a = luz sin las llamas
}

// ---------------- fuego ----------------
float4 TL_EmPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 sum = 0.0; float zmin = 1e4;
    float2 cell = float2(1.0 / EM_W, 1.0 / EM_H);
    [unroll] for (int y = 0; y < 5; y++) [unroll] for (int x = 0; x < 5; x++)
    {
        float2 q = uv + (float2(x + 0.5, y + 0.5) / 5.0 - 0.5) * cell;
        float3 c = tex2Dlod(ReShade::BackBuffer, float4(q, 0, 0)).rgb;
        sum += TL_Lin(c) * TL_Emits(c) * (1.0 - TL_HudSrc(q, c));
        zmin = min(zmin, TL_Zof(uv + (float2(x + 0.5, y + 0.5) / 5.0 - 0.5) * cell * 3.0));   // el palo de la antorcha, no el cielo
    }
    return float4(sum / 25.0, zmin);
}
void TL_CellPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 a : SV_Target0, out float4 b : SV_Target1)
{
    a = 0.0; b = 0.0;
    int2 base = int2(vp.xy) * 10;
    [loop] for (int y = 0; y < 10; y++) [loop] for (int x = 0; x < 10; x++)
    {
        int2 q = base + int2(x, y);
        float4 e = tex2Dfetch(TL_sEm, q);
        float l = TL_Luma(e.rgb);
        if (l < 0.002 || e.w > 150.0) continue;
        float area = e.w / EM_H; area *= area;                 // tamano real de la llama
        a.rgb += e.rgb * area; a.a = max(a.a, l);              // a = pico: una llama tiene nucleo, la hierba clara no
        b += float4(TL_Pos((q + 0.5) / float2(EM_W, EM_H), e.w), 1.0) * l * area;
    }
    float k = 1.0 - exp(-min(TL_Time, 100.0) * 0.001 * 14.0);
    float4 oa = tex2Dfetch(TL_sCellAOld, int2(vp.xy)), ob = tex2Dfetch(TL_sCellBOld, int2(vp.xy));
    if (any(oa != oa) || any(ob != ob)) { oa = 0.0; ob = 0.0; }
    a = lerp(oa, a, k); b = lerp(ob, b, k);
}
void TL_CellKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 a : SV_Target0, out float4 b : SV_Target1)
{
    a = tex2Dfetch(TL_sCellA, int2(vp.xy)); b = tex2Dfetch(TL_sCellB, int2(vp.xy));
}
// Lista corta con las llamas mas fuertes (fila 0 posicion y fuerza, fila 1 color).
float4 TL_ListPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    int want = (int)vp.x; float last = 1e9; int2 at = -1;
    [loop] for (int k = 0; k <= want; k++)
    {
        float best = 1e-5; at = -1;
        [loop] for (int y = 0; y < CELL_Y; y++) [loop] for (int x = 0; x < CELL_X; x++)
        {
            float w = tex2Dfetch(TL_sCellB, int2(x, y)).w * (1.0 + (y * CELL_X + x) * 1e-5);
            if (w > best && w < last) { best = w; at = int2(x, y); }
        }
        if (at.x < 0) return 0.0;
        last = best;
    }
    if (vp.y > 1.0)
    {
        float4 ea = tex2Dfetch(TL_sCellA, at); float3 e = ea.rgb;
        float day = 0.0;
        [loop] for (int v = 0; v < 4; v++) [loop] for (int u = 0; u < 6; u++) day += tex2Dlod(TL_sRad, float4((u + 0.5) / 6.0, (v + 0.5) / 4.0, 0, 6.0)).a / 24.0;
        e *= lerp(2.4, 0.6, smoothstep(0.01, 0.16, day));          // de noche el fuego manda
        return float4(e / (1.0 + 0.6 * TL_Luma(e)), ea.a);       // un incendio entero no quema la imagen
    }
    float4 b = tex2Dfetch(TL_sCellB, at);
    float3 lp = b.xyz / b.w;
    return float4(lp - normalize(lp) * 0.6, b.w);              // la llama esta delante de la pared
}
// Rayo de verdad: avanza por la escena y para en lo primero que toca. Devuelve pantalla, distancia y si choca.
// Los pasos van repartidos por pixeles (1/z es recta en pantalla) y el choque se afina partiendo por la mitad.
float2 TL_ToUv(float3 p) { return p.xy / (p.z * 0.5 * float2(TL_ASPECT, 1.0)) * 0.5 + 0.5; }
float4 TL_Trace(float3 o, float3 dir, float len, int steps, float jit, float thick)
{
    if (dir.z < 0.0) len = min(len, (o.z - 0.35) / -dir.z);
    if (len < 0.05) return 0.0;
    float3 e = o + dir * len;
    float2 a = TL_ToUv(o), d = TL_ToUv(e) - a;
    float ka = 1.0 / o.z, kb = 1.0 / e.z, last = 0.0, zl = o.z;
    float2 lim = (d > 0.0 ? 1.0 - a : a) / max(abs(d), 1e-5);
    float end = min(1.0, min(lim.x, lim.y));
    [loop] for (int k = 0; k < steps; k++)
    {
        float u = (k + jit) / steps, s = pow(u, 1.6) * end;
        float z = 1.0 / lerp(ka, kb, s), gap = z - tex2Dlod(TL_sNormA, float4(a + d * s, 0, 0)).w, dz = abs(z - zl);
        if (gap > 0.02 + 0.005 * z && gap < thick + dz)
        {
            float lo = last, hi = s;
            [loop] for (int b = 0; b < 4; b++)
            {
                float m = (lo + hi) * 0.5;
                if (1.0 / lerp(ka, kb, m) - tex2Dlod(TL_sNormA, float4(a + d * m, 0, 0)).w > 0.02 + 0.005 * z) hi = m; else lo = m;
            }
            z = 1.0 / lerp(ka, kb, hi); gap = z - tex2Dlod(TL_sNormA, float4(a + d * hi, 0, 0)).w;
            if (gap < thick) return float4(a + d * hi, len * hi * kb * z, 1.0);
        }
        last = s; zl = z;
    }
    return 0.0;
}
// Luz de todas las llamas; la sombra se mira hacia una sola, elegida por lo que aporta.
float3 TL_FireAt(float3 p, float3 n, float2 px)
{
    if (TL_Fire <= 0.0) return 0.0;
    float3 sum = 0.0, to = 0.0; float total = 0.0, pick = TL_IGN(px + 11.31 * (TL_Frame % 53)), R2 = TL_FireRange * TL_FireRange;
    [loop] for (int i = 0; i < 12; i++)
    {
        float4 l = tex2Dfetch(TL_sList, int2(i, 0));
        if (l.w <= 0.0) break;
        float3 d = l.xyz - p; float dd = dot(d, d), win = saturate(1.0 - dd / R2);
        float3 e = tex2Dfetch(TL_sList, int2(i, 1)).rgb * (win * win / (1.5 + dd)) * saturate(dot(n, d / sqrt(dd + 1e-5)) * 0.65 + 0.35);
        float w = TL_Luma(e); if (w <= 0.0) continue;
        total += w; sum += e;
        float q = w / total;
        if (pick < q) { to = d; pick /= q; } else pick = (pick - q) / max(1.0 - q, 1e-5);
    }
    if (total <= 1e-5) return 0.0;
    float len = length(to), reach = min(len - 1.0, 16.0), hit = 0.0;
    if (reach > 0.1 && TL_FireShadow > 0.0)
        hit = TL_Trace(p + n * (0.03 + 0.004 * p.z), to / len, reach, 18, TL_IGN(px.yx + 7.77 * (TL_Frame % 47) + 3.0), 1.2).w;
    return sum * 14.0 * TL_Fire * (1.0 - hit * TL_FireShadow);
}

// ---------------- oclusion y rebote ----------------
// Hacia donde esta el cielo visto desde la camara (mira un poco hacia abajo), algo ladeado hacia el claro.
float3 TL_Up()
{
    float4 sun = tex2Dfetch(TL_sSun, int2(0, 0));
    return normalize(float3(clamp((sun.x - 0.5) * 1.2, -0.55, 0.55) * sun.z, -0.93, -0.36));
}
// Luz principal: de arriba, de un lado y un poco desde la camara. El lado sigue al claro del cielo.
float3 TL_Key()
{
    float4 sun = tex2Dfetch(TL_sSun, int2(0, 0));
    return normalize(float3(lerp(-0.45, clamp((sun.x - 0.5) * 2.0, -0.6, 0.6), saturate(sun.z)), -0.70, -0.55));
}
float TL_KeyHit(float3 p, float3 n, float2 px)
{
    float3 dir = TL_Key(), o = p + n * (0.03 + 0.004 * p.z);
    if (dot(n, dir) <= 0.0) return 0.6;
    float j0 = TL_IGN(px + 9.13 * (TL_Frame % 43) + 23.0), j1 = TL_IGN(px.yx + 5.31 * (TL_Frame % 59) + 41.0), reach = TL_RtSun * max(1.0, p.z * 0.03);
    float2 c; sincos(j1 * TL_PI * 2.0, c.y, c.x);
    float3 side0 = normalize(cross(dir, float3(0, 0, 1))), up0 = cross(side0, dir);
    float4 h = TL_Trace(o, normalize(dir + (side0 * c.x + up0 * c.y) * sqrt(frac(j0 * 7.0 + j1)) * 0.07), reach, 28, j0, 1.3 + 0.03 * p.z);   // el foco tiene tamano: penumbra
    float2 m = smoothstep(0.0, 0.05, h.xy) * smoothstep(0.0, 0.05, 1.0 - h.xy);
    float t = saturate(h.z / reach), keep = h.w * m.x * m.y * (1.0 - 0.75 * t * t);
    if (keep <= 0.0) return 0.0;
    // Un personaje o una mata ya llevan la sombra del juego: aqui solo su contacto. La larga, para muros, rocas y techos.
    float zh = tex2Dlod(TL_sNormA, float4(h.xy, 0, 0)).w, far0 = 0.0, far1 = 0.0, lim = zh + 0.6 + 0.03 * zh;
    [unroll] for (int k = 1; k <= 2; k++)
    {
        float w = k * 0.75 / (zh * TL_ASPECT);
        far0 = max(far0, step(lim, tex2Dlod(TL_sNormA, float4(h.x - w, h.y, 0, 0)).w));
        far1 = max(far1, step(lim, tex2Dlod(TL_sNormA, float4(h.x + w, h.y, 0, 0)).w));
    }
    return keep * lerp(1.0, 1.0 - smoothstep(0.35, 1.1, h.z), max(far0 * far1, TL_MessAt(h.xy)));
}
// Dos rayos por punto repartidos por toda la media esfera: traen el color de lo que tocan.
float4 TL_RtPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float4 g = tex2Dlod(TL_sNormA, float4(uv, 0, 0));
    if (TL_Rt <= 0.0 || TL_Near(g.w) <= 0.0) return float4(0, 0, 0, 1);
    float2 px = floor(vp.xy);
    float3 o = TL_Pos(uv, g.w) + g.xyz * (0.04 + 0.005 * g.w), sum = 0.0; float open = 0.0;
    float n1 = TL_IGN(px + 5.588238 * (TL_Frame % 64) + 71.0), n2 = TL_IGN(px.yx + 3.1717 * (TL_Frame % 61) + 113.0), n3 = TL_IGN(px + 8.37 * (TL_Frame % 53) + 7.0);
    float L = 12.0 * max(1.0, g.w * 0.05), amb = tex2Dfetch(TL_sMean, int2(0, 0)).y;
    [loop] for (int i = 0; i < 2; i++)
    {
        float a = frac(n1 + i * 0.618034) * TL_PI * 2.0, c = 1.0 - 2.0 * frac(n2 + i * 0.5), q = sqrt(saturate(1.0 - c * c));
        float3 dir = normalize(g.xyz * 1.001 + float3(q * cos(a), q * sin(a), c));
        float4 h = TL_Trace(o, dir, L, 16, frac(n3 + i * 0.5), 0.7 + 0.03 * g.w);
        if (h.w <= 0.0) { open += 1.0; continue; }
        float3 c0 = tex2Dlod(TL_sRad, float4(h.xy, 0, clamp(log2(1.0 + h.z * 2.0), 1.0, 4.0))).rgb;
        float l0 = TL_Luma(c0);
        c0 *= lerp(0.75, 1.45, smoothstep(amb * 0.8, amb * 2.5 + 0.01, l0)) * min(1.0, 0.8 / max(l0, 1e-3));
        sum += c0 * saturate(dot(tex2Dlod(TL_sNormA, float4(h.xy, 0, 0)).xyz, -dir) * 2.0 + 0.2);
        open += smoothstep(0.0, 1.0, h.z / L);
    }
    return float4(sum, open) * 0.5;
}
float4 TL_GiPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float4 g = tex2Dlod(TL_sNormA, float4(uv, 0, 0));
    float z = g.w, fade = TL_Near(z);
    if (fade <= 0.0) return float4(0, 0, 0, 1);
    float3 n = g.xyz, p = TL_Pos(uv, z) * 0.9985, v = normalize(-p);
    float2 px = floor(vp.xy);
    float n1 = TL_IGN(px + 5.588238 * (TL_Frame % 64)), n2 = TL_IGN(px.yx + 3.1717 * (TL_Frame % 61) + 17.0);
    float amb = tex2Dfetch(TL_sMean, int2(0, 0)).y;
    float3 gi = 0.0; float ao = 0.0, wide = 1.0;
    // Cortes 0 y 1: cerca (pies, pliegues, esquinas). Corte 2: lejos (techos, rocas, bosque).
    [loop] for (int s = 0; s < 3; s++)
    {
        bool far = s == 2;
        if (far && TL_Wide <= 0.0) break;
        float ruv = clamp((far ? TL_Radius * 4.5 : TL_Radius) / z, far ? 0.03 : 0.01, far ? 0.6 : 0.35);   // en alturas de pantalla
        float R = ruv * z, thick = TL_Thick * max(1.0, z * 0.03) * (far ? 1.6 : 1.0);
        float phi = far ? frac(n1 * 7.0 + 0.37) * TL_PI : (s + n1) * TL_PI * 0.5;
        float2 o; sincos(phi, o.y, o.x);
        float3 d3 = float3(o, 0), ortho = d3 - dot(d3, v) * v, axis = normalize(cross(d3, v));
        float3 pn = n - axis * dot(n, axis);
        float pl = max(length(pn), 1e-4);
        float na = sign(dot(ortho, pn)) * acos(clamp(dot(pn, v) / pl, -1.0, 1.0));
        uint occ = 0u;
        [loop] for (int side = -1; side <= 1; side += 2)
        [loop] for (int j = 0; j < 7; j++)
        {
            float t = (j + n2 + 0.08) / 7.1; t *= t;
            float2 q = uv + o * side * (t * ruv + 1.5 * BUFFER_RCP_HEIGHT) * float2(1.0 / TL_ASPECT, 1.0);
            if (any(q != saturate(q))) continue;
            float4 sg = tex2Dlod(TL_sNormA, float4(q, 0, 0));
            float3 dl = TL_Pos(q, sg.w) - p;
            float dd = dot(dl, dl);
            if (sg.w > 250.0) continue;
            float3 l = dl / sqrt(dd + 1e-6);
            float2 a = float2(acos(clamp(dot(l, v), -1.0, 1.0)), acos(clamp(dot(normalize(dl - v * thick), v), -1.0, 1.0)));
            a = saturate((side * a - na + TL_PI * 0.5) / TL_PI);
            float lo = min(a.x, a.y), hi = max(a.x, a.y);
            uint first = (uint)min(floor(lo * 32.0), 31.0), cnt = (uint)clamp(floor((hi - lo) * 32.0 + 0.5), 0.0, 32.0);
            uint m = cnt == 0u ? 0u : ((0xFFFFFFFFu >> (32u - cnt)) << first);
            uint fresh = m & ~occ;
            float w = saturate(1.0 - dd / (R * R * 1.6));
            // La oclusion se apaga con la distancia; la luz, no: solo cae el sector que tapa.
            if (w * w > TL_IGN(px + j * 7.0 + s * 31.0 + TL_Frame % 32)) occ |= m;
            float mip = clamp(log2(t * ruv * TL_H * 0.30), 0.0, 5.0);
            float3 r = tex2Dlod(TL_sRad, float4(q, 0, mip)).rgb;
            float rl = TL_Luma(r);
            r *= lerp(0.75, 1.45, smoothstep(amb * 0.8, amb * 2.5 + 0.01, rl));      // lo que esta al sol rebota mas que lo que ya esta en sombra
            float near0 = far ? smoothstep(TL_Radius * 0.5, TL_Radius * 1.5, sqrt(dd)) : 1.0;   // lo cercano ya lo conto el corte pequeno
            gi += r * (TL_Bits(fresh) / 32.0) * saturate(dot(n, l)) * saturate(dot(sg.xyz, -l) * 1.4 + 0.1) * w * near0 * (far ? 1.3 * (1.0 - 0.8 * TL_Rt) : 1.0);
        }
        float seen = 1.0 - TL_Bits(occ) / 32.0;
        if (far) wide = seen; else ao += seen;
    }
    float4 rt = tex2Dlod(TL_sRt0, float4(uv, 0, 0));
    gi += lerp(rt.rgb, TL_Luma(rt.rgb).xxx, 0.35) * 1.5 * TL_Rt; wide = lerp(wide, rt.a, 0.6 * TL_Rt);
    ao = saturate(ao * 0.5) * lerp(1.0, saturate(wide * 1.25), TL_Wide);
    gi *= TL_Bounce;
    if (z < 40.0) ao *= 1.0 - TL_KeyShadow * smoothstep(40.0, 22.0, z) * TL_KeyHit(TL_Pos(uv, z), n, px);   // a lo lejos el fondo es un decorado: sin sombra de lo cercano
    ao = lerp(ao, 0.5 + 0.5 * ao, smoothstep(0.06, 0.22, tex2Dlod(TL_sMess, float4(uv, 0, 5.0)).x));   // suelo entre matas: sin tiznones
    float3 fire = TL_FireAt(TL_Pos(uv, z), n, px) * lerp(0.5, 1.0, ao);
    if (TL_Debug == 2) fire = 0.0; else if (TL_Debug == 3) gi = 0.0;
    return float4((gi + fire) * fade, lerp(1.0, ao, fade));
}

// Junta varios fotogramas siguiendo el movimiento que ya calcula DLSS5_Feed.
void TL_TempPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 o0 : SV_Target0, out float2 o1 : SV_Target1)
{
    float4 c = tex2Dlod(TL_sGiA, float4(uv, 0, 0)), m1 = 0.0, m2 = 0.0;
    float2 e = float2(1.0 / TL_W, 1.0 / TL_H);
    [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++)
    {
        float4 t = tex2Dlod(TL_sGiA, float4(uv + float2(x, y) * e * 2.0, 0, 0));
        m1 += t / 9.0; m2 += t * t / 9.0;
    }
    float4 dev = sqrt(max(m2 - m1 * m1, 0.0)) * 1.6 + 0.01;
    float z = tex2Dlod(TL_sNormA, float4(uv, 0, 0)).w;
    float2 pv = uv + tex2Dlod(TL_sMV, float4(uv, 0, 0)).xy * BUFFER_PIXEL_SIZE;
    float2 hz = tex2Dlod(TL_sHistZ, float4(pv, 0, 0)).xy;
    float ok = all(pv == saturate(pv)) ? step(abs(hz.x - z), 0.06 * z) : 0.0;
    float len = min(hz.y * ok + 1.0, 14.0);
    float4 h = tex2Dlod(TL_sHist, float4(pv, 0, 0));
    if (any(h != h)) { h = c; len = 1.0; }
    h = clamp(h, m1 - dev, m1 + dev);
    o0 = lerp(h, c, 1.0 / len);
    o1 = float2(z, len);
}
float4 TL_Atrous(sampler s, float2 uv, float stepn)
{
    float4 g = tex2Dlod(TL_sNormA, float4(uv, 0, 0)), sum = tex2Dlod(s, float4(uv, 0, 0));
    float w = 1.0, len = tex2Dlod(TL_sAccZ, float4(uv, 0, 0)).y;
    float2 e = float2(1.0 / TL_W, 1.0 / TL_H) * stepn;
    float3 p = TL_Pos(uv, g.w);
    [unroll] for (int y = -2; y <= 2; y++) [unroll] for (int x = -2; x <= 2; x++)
    {
        if (x == 0 && y == 0) continue;
        float2 q = uv + float2(x, y) * e;
        float4 t = tex2Dlod(TL_sNormA, float4(q, 0, 0));
        float plane = abs(dot(TL_Pos(q, t.w) - p, g.xyz)) / (0.012 * g.w + 1e-4);
        float k = exp(-(x * x + y * y) / 4.5) * exp(-plane * plane) * lerp(0.2, 1.0, pow(saturate(dot(t.xyz, g.xyz)), 8.0));
        sum += tex2Dlod(s, float4(q, 0, 0)) * k; w += k;
    }
    return sum / w;
}
float4 TL_Den1PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Atrous(TL_sGiB, uv, 1.0); }
float4 TL_KeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(TL_sGiA, float4(uv, 0, 0)); }
float2 TL_KeepZPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(TL_sAccZ, float4(uv, 0, 0)).xy; }
float4 TL_Den2PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Atrous(TL_sGiA, uv, 2.0); }
float4 TL_Den3PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Atrous(TL_sGiB, uv, 4.0); }

// ---------------- resplandor ----------------
float4 TL_B1PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 sum = 0.0;
    [unroll] for (int y = 0; y < 2; y++) [unroll] for (int x = 0; x < 2; x++)
    {
        float2 q = uv + (float2(x, y) * 2.0 - 1.0) * BUFFER_PIXEL_SIZE;
        float3 c = tex2Dlod(ReShade::BackBuffer, float4(q, 0, 0)).rgb;
        float l = TL_Luma(c);
        sum += TL_Lin(c) * (TL_Emits(c) * 1.6 + 0.10 * smoothstep(0.72, 0.98, l)) * (1.0 - TL_HudSrc(q, c));
    }
    return float4(sum * 0.25, 1.0);
}
float4 TL_Down(sampler s, float2 uv, float2 e)
{
    float4 c = tex2Dlod(s, float4(uv, 0, 0)) * 4.0;
    c += tex2Dlod(s, float4(uv + e, 0, 0)) + tex2Dlod(s, float4(uv - e, 0, 0)) + tex2Dlod(s, float4(uv + float2(e.x, -e.y), 0, 0)) + tex2Dlod(s, float4(uv + float2(-e.x, e.y), 0, 0));
    return c / 8.0;
}
float4 TL_Tent(sampler s, float2 uv, float2 e)
{
    float4 c = tex2Dlod(s, float4(uv, 0, 0)) * 4.0;
    c += 2.0 * (tex2Dlod(s, float4(uv + float2(e.x, 0), 0, 0)) + tex2Dlod(s, float4(uv - float2(e.x, 0), 0, 0)) + tex2Dlod(s, float4(uv + float2(0, e.y), 0, 0)) + tex2Dlod(s, float4(uv - float2(0, e.y), 0, 0)));
    c += tex2Dlod(s, float4(uv + e, 0, 0)) + tex2Dlod(s, float4(uv - e, 0, 0)) + tex2Dlod(s, float4(uv + float2(e.x, -e.y), 0, 0)) + tex2Dlod(s, float4(uv + float2(-e.x, e.y), 0, 0));
    return c / 16.0;
}
#define PXN(k) (BUFFER_PIXEL_SIZE * (k))
float4 TL_B2PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Down(TL_sB1, uv, PXN(4.0)); }
float4 TL_B3PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Down(TL_sB2, uv, PXN(8.0)); }
float4 TL_B4PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Down(TL_sB3, uv, PXN(16.0)); }
float4 TL_B5PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return TL_Down(TL_sB4, uv, PXN(32.0)); }
float4 TL_U4PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(TL_sB4, float4(uv, 0, 0)) + TL_Tent(TL_sB5, uv, PXN(64.0)) * 0.9; }
float4 TL_U3PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(TL_sB3, float4(uv, 0, 0)) + TL_Tent(TL_sU4, uv, PXN(32.0)) * 0.8; }
float4 TL_U2PS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dlod(TL_sB2, float4(uv, 0, 0)) + TL_Tent(TL_sU3, uv, PXN(16.0)) * 0.7; }

// ---------------- rayos del cielo ----------------
float4 TL_SkyPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 sum = 0.0; float open = 0.0;
    [unroll] for (int y = 0; y < 3; y++) [unroll] for (int x = 0; x < 3; x++)
    {
        float2 q = uv + (float2(x, y) - 1.0) / 3.0 / float2(EM_W, EM_H);
        float3 c = tex2Dlod(ReShade::BackBuffer, float4(q, 0, 0)).rgb;
        float sky = (1.0 - smoothstep(0.0030, 0.0060, TL_RawD(q))) * smoothstep(0.03, 0.10, TL_Luma(c)) * (1.0 - TL_HudAt(q));
        sum += TL_Lin(c) * sky; open += sky;
    }
    return float4(sum, open) / 9.0;
}
float4 TL_SunPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float2 pos = 0.0; float w = 0.0, open = 0.0, top = 0.0;
    [loop] for (int y = 0; y < 18; y++) [loop] for (int x = 0; x < 32; x++)
    {
        float2 q = (float2(x, y) + 0.5) / float2(32, 18);
        float4 s = tex2Dlod(TL_sSky, float4(q, 0, 0));
        float l = TL_Luma(s.rgb), k = l * l * l;
        pos += q * k; w += k; open += s.a / 576.0; top = max(top, l);
    }
    float4 old = tex2Dfetch(TL_sSunOld, int2(0, 0));
    float2 c = w > 1e-7 ? pos / w : old.xy;
    c.y -= 0.12;                                              // la luz viene de algo mas arriba
    float power = smoothstep(0.004, 0.05, open) * (1.0 - 0.6 * smoothstep(0.35, 0.7, open)) * smoothstep(0.02, 0.20, top);
    float4 now = float4(c, power, top);
    if (any(old != old) || old.w == 0.0) return now;
    return lerp(old, now, 1.0 - exp(-min(TL_Time, 100.0) * 0.001 * float4(2.5, 2.5, 3.0, 3.0)));
}
float4 TL_SunKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dfetch(TL_sSun, int2(0, 0)); }
float4 TL_RayPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float4 sun = tex2Dfetch(TL_sSun, int2(0, 0));
    if (TL_Rays <= 0.0 || sun.z <= 0.001) return 0.0;
    float2 d = (sun.xy - uv) * 0.85;
    float j = TL_IGN(floor(vp.xy) + 5.588238 * (TL_Frame % 32));
    float3 sum = 0.0; float w = 0.0;
    [unroll] for (int i = 0; i < 24; i++)
    {
        float t = (i + j) / 24.0, k = exp(-t * 1.6);
        float2 q = uv + d * t;
        sum += tex2Dlod(TL_sSky, float4(q, 0, 0)).rgb * k * step(0.0, q.y); w += k;
    }
    return float4(sum / w * sun.z, 1.0);
}
float4 TL_RayHPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float4 c = 0.0; [unroll] for (int i = -3; i <= 3; i++) c += tex2Dlod(TL_sRayA, float4(uv + float2(i * 4.0 * BUFFER_RCP_WIDTH, 0), 0, 0)) / 7.0; return c;
}
float4 TL_RayVPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float4 c = 0.0; [unroll] for (int i = -3; i <= 3; i++) c += tex2Dlod(TL_sRayB, float4(uv + float2(0, i * 4.0 * BUFFER_RCP_HEIGHT), 0, 0)) / 7.0; return c;
}

// ---------------- aire, reflejos y humo ----------------
// Color de lo que se ve al fondo: es el color que toma el aire.
float4 TL_HazePS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 sum = 0.0; float w = 0.0;
    [loop] for (int y = 0; y < 18; y++) [loop] for (int x = 0; x < 32; x++)
    {
        float2 q = (float2(x, y) + 0.5) / float2(32, 18);
        float k = smoothstep(35.0, 140.0, tex2Dlod(TL_sNormA, float4(q, 0, 0)).w);
        sum += tex2Dlod(TL_sRad, float4(q, 0, 3.0)).rgb * k; w += k;
    }
    float4 now = float4(sum / max(w, 1e-3), smoothstep(0.01, 0.10, w / 576.0)), old = tex2Dfetch(TL_sHazeOld, int2(0, 0));
    if (any(old != old) || old.a == 0.0) return now;
    return lerp(old, now, 1.0 - exp(-min(TL_Time, 100.0) * 0.001 * 2.0));
}
float4 TL_HazeKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dfetch(TL_sHaze, int2(0, 0)); }
void TL_RefPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 o0 : SV_Target0, out float4 o1 : SV_Target1)
{
    o0 = 0.0; o1 = 0.0;
    float4 g = tex2Dlod(TL_sNormA, float4(uv, 0, 0));
    float3 p = TL_Pos(uv, g.w), d = normalize(p);
    // Humo: suma exacta de la luz de cada llama a lo largo de la mirada, hasta la superficie.
    if (TL_Smoke > 0.0)
    {
        float L = min(length(p), 200.0);
        [loop] for (int i = 0; i < 12; i++)
        {
            float4 l = tex2Dfetch(TL_sList, int2(i, 0));
            if (l.w <= 0.0) break;
            float b = dot(l.xyz, d), h = sqrt(max(dot(l.xyz, l.xyz) - b * b, 0.0) + 0.6), win = saturate(1.0 - h / 10.0);
            if (win <= 0.0) continue;
            float open = 1.0;
            if (i < 3 && TL_Beams > 0.0)
            {
                float hit = 0.0, jt = TL_IGN(floor(vp.xy) + 6.13 * (TL_Frame % 41) + i * 19.0);
                [loop] for (int u = 0; u < 5; u++)
                {
                    float3 at = d * clamp(b + ((u + jt) / 5.0 - 0.5) * 5.0, 0.4, L);        // un punto del aire
                    float3 q3 = lerp(at, l.xyz, 0.15 + 0.6 * frac(jt * 5.0 + u * 0.618));   // a medio camino de la llama
                    float2 q = q3.xy / (max(q3.z, 0.3) * 0.5 * float2(TL_ASPECT, 1.0)) * 0.5 + 0.5;
                    float gap = q3.z - tex2Dlod(TL_sNormA, float4(saturate(q), 0, 0)).w;
                    hit += (gap > 0.05 && gap < 1.6) ? 0.2 : 0.0;
                }
                open = 1.0 - hit * TL_Beams;
            }
            o1.rgb += tex2Dfetch(TL_sList, int2(i, 1)).rgb * win * win * open * (atan((L - b) / h) + atan(b / h)) / h;
        }
        o1.rgb *= 0.030 * TL_Smoke;
    }
    if (TL_Reflect <= 0.0 || TL_Near(g.w) <= 0.0) return;
    float flat0 = smoothstep(0.60, 0.88, dot(g.xyz, float3(0, -0.93, -0.36)));
    float nv = saturate(dot(g.xyz, -d)), fres = 0.06 + 0.94 * pow(1.0 - nv, 3.0);
    if (flat0 * fres < 0.01) return;
    float3 r = reflect(d, g.xyz), o = p + g.xyz * (0.03 + 0.004 * g.w);
    float4 h = TL_Trace(o, r, 26.0 + g.w, 40, TL_IGN(floor(vp.xy) + 4.77 * (TL_Frame % 37)), 0.5 + 0.03 * g.w);
    float amt = flat0 * fres * TL_Near(g.w);
    float4 air = tex2Dfetch(TL_sHaze, int2(0, 0));
    float2 m = smoothstep(0.0, 0.10, h.xy) * smoothstep(0.0, 0.10, 1.0 - h.xy);
    float k = h.w * m.x * m.y * (1.0 - 0.8 * saturate(h.z / (26.0 + g.w)));
    float sky = (1.0 - k) * air.a * 0.55 * saturate(-r.y * 2.0 + 0.3);
    o0 = (float4(tex2Dlod(TL_sRad, float4(h.xy, 0, clamp(log2(1.0 + h.z * 0.8), 0.0, 3.5))).rgb, 1.0) * k + float4(air.rgb, 1.0) * sky) * amt;
}
float4 TL_RefBlur(sampler s, float2 uv, float2 dir)
{
    float z = tex2Dlod(TL_sNormA, float4(uv, 0, 0)).w, w = 0.0; float4 sum = 0.0;
    [unroll] for (int i = -4; i <= 4; i++)
    {
        float2 q = uv + dir * i;
        float k = exp(-i * i / 8.0) * (saturate(1.0 - abs(tex2Dlod(TL_sNormA, float4(q, 0, 0)).w - z) / (0.06 * z)) + 1e-3);
        sum += tex2Dlod(s, float4(q, 0, 0)) * k; w += k;
    }
    return sum / w;
}
void TL_RefHPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 a : SV_Target0, out float4 b : SV_Target1)
{
    a = TL_RefBlur(TL_sRefA, uv, float2(BUFFER_RCP_WIDTH * 2.0, 0)); b = TL_RefBlur(TL_sScat, uv, float2(BUFFER_RCP_WIDTH * 4.0, 0));
}
void TL_RefVPS(float4 vp : SV_Position, float2 uv : TEXCOORD, out float4 a : SV_Target0, out float4 b : SV_Target1)
{
    a = TL_RefBlur(TL_sRefB, uv, float2(0, BUFFER_RCP_HEIGHT * 3.0)); b = TL_RefBlur(TL_sScatB, uv, float2(0, BUFFER_RCP_HEIGHT * 4.0));
}
float TL_Hot(float4 e) { return smoothstep(0.03, 0.08, e.a) * smoothstep(1.2, 1.7, e.r / max(e.b, 1e-4)); }   // llama de verdad
float2 TL_Proj(float3 p) { return p.xy / (p.z * 0.5 * float2(TL_ASPECT, 1.0)) * 0.5 + 0.5; }
float2 TL_Hash2(float n) { return frac(sin(float2(n, n + 1.7)) * float2(43758.5453, 22578.1459)); }
// El aire caliente encima de una llama hace temblar lo que hay detras.
float2 TL_HeatAt(float2 uv, float z)
{
    float2 o = 0.0;
    if (TL_Heat <= 0.0) return o;
    float t = TL_Clock * 0.001;
    [loop] for (int i = 0; i < 6; i++)
    {
        float4 l = tex2Dfetch(TL_sList, int2(i, 0));
        if (l.w <= 0.0) break;
        if (l.z < 1.0 || z < l.z - 0.5) continue;
        float hot = TL_Hot(tex2Dfetch(TL_sList, int2(i, 1)));
        if (hot <= 0.0) continue;
        float2 q = (uv - TL_Proj(l.xyz)) * float2(TL_ASPECT, 1.0) * l.z;      // en metros junto a la llama
        float up = -q.y, k = smoothstep(-0.2, 0.5, up) * (1.0 - smoothstep(1.0, 3.2, up)) * exp(-q.x * q.x / (0.25 + 0.15 * max(up, 0.0))) * hot;
        o += float2(sin(q.y * 9.0 + t * 11.0 + i) + 0.6 * sin(q.y * 17.0 + q.x * 5.0 + t * 17.0), 0.5 * sin(q.x * 11.0 + q.y * 6.0 + t * 13.0)) * k / l.z;
    }
    return o * 0.016 * TL_Heat * float2(1.0 / TL_ASPECT, 1.0);
}
// Chispas que suben de cada llama, tapadas por lo que tengan delante.
float3 TL_SparksAt(float2 uv, float z)
{
    float3 sum = 0.0;
    if (TL_Sparks <= 0.0) return sum;
    float t = TL_Clock * 0.001;
    [loop] for (int i = 0; i < 6; i++)
    {
        float4 l = tex2Dfetch(TL_sList, int2(i, 0));
        if (l.w <= 0.0) break;
        float hot = TL_Hot(tex2Dfetch(TL_sList, int2(i, 1)));
        float2 c = (uv - TL_Proj(l.xyz)) * float2(TL_ASPECT, 1.0) * l.z;
        if (l.z < 1.5 || l.z > 60.0 || hot <= 0.0 || c.y > 0.8 || c.y < -4.5 || abs(c.x) > 2.2) continue;
        [loop] for (int k = 0; k < 7; k++)
        {
            float life = t * (0.30 + 0.05 * k) + k * 0.371 + i * 0.197, id = floor(life), a = life - id;
            float2 h = TL_Hash2(id * 7.13 + k * 3.7 + i * 11.9);
            float3 s = l.xyz + float3((h.x - 0.5) * 0.7 + sin(a * 7.0 + h.y * 6.28) * 0.28 * a + (h.y - 0.5) * a, -0.2 - a * (1.6 + 2.4 * h.y), (h.y - 0.5) * 0.6);
            if (s.z > z + 0.2) continue;
            float2 v = (uv - TL_Proj(s)) * float2(TL_ASPECT, 1.0) * s.z;
            float r = max(0.014, 1.1 * BUFFER_RCP_HEIGHT * s.z); v.y *= 0.6;
            float dd = dot(v, v) / (r * r);
            sum += float3(1.0, 0.42, 0.10) * (exp(-dd * 1.2) * 1.4 + 0.06 / (1.0 + dd * 0.35) * step(dd, 90.0) * (1.0 - dd / 90.0)) * saturate(a * 8.0) * (1.0 - a) * (0.6 + 0.4 * sin(t * 23.0 + k * 5.0)) * hot;
        }
    }
    return sum * TL_Sparks;
}

// ---------------- mezcla ----------------
// Cuanto recibe un punto: lo tapado, menos; lo que mira al cielo, mas.
float TL_Mul(float open, float3 n, float3 up, float3 key, float lum, float em, float mess)
{
    open = lerp(open, 0.45 + 0.55 * open, mess);
    float vis = pow(saturate(open), 1.0 + TL_AO * 1.2);
    vis = lerp(1.0, vis, saturate(TL_AO) * lerp(1.0, 0.75, smoothstep(0.45, 0.9, lum)) * (1.0 - em));
    float h = dot(n, up) * 0.5 + 0.5;
    return vis * exp2(((smoothstep(0.05, 1.0, h) - 0.55) * 0.7 + (saturate(dot(n, key) * 0.6 + 0.4) - 0.6) * 0.9) * TL_Shape * (1.0 - em) * (1.0 - 0.75 * mess));
}
// La luz se reparte, no se quita: el conjunto conserva el brillo que tenia.
float4 TL_MeanPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float a = 0.0, b = 0.0, m = 0.0, full = 0.0; float3 up = TL_Up(), key = TL_Key();
    [loop] for (int y = 0; y < 27; y++) [loop] for (int x = 0; x < 48; x++)
    {
        float2 q = (float2(x, y) + 0.5) / float2(48, 27);
        float4 g = tex2Dlod(TL_sNormA, float4(q, 0, 0));
        float3 c = tex2Dlod(ReShade::BackBuffer, float4(q, 0, 0)).rgb;
        float l = pow(TL_Luma(TL_Lin(c)) + 0.0005, 0.6) * TL_Near(g.w) * (1.0 - TL_HudAt(q));
        full += step(0.012, max(c.r, max(c.g, c.b))) / 1296.0;       // parte de la imagen que no es negro puro
        m += tex2Dlod(TL_sRad, float4(q, 0, 2.0)).a / 1296.0;
        a += l; b += l * TL_Mul(tex2Dlod(TL_sGiB, float4(q, 0, 0)).a, g.xyz, up, key, TL_Luma(c), TL_Emits(c), TL_MessAt(q));
    }
    float4 now = float4(clamp((a + 1e-4) / (b + 1e-4) * TL_Lift, 0.85, 1.35), m, smoothstep(0.10, 0.28, full), 1), old = tex2Dfetch(TL_sMeanOld, int2(0, 0));
    if (any(old != old) || old.x == 0.0) return now;
    return lerp(old, now, 1.0 - exp(-min(TL_Time, 100.0) * 0.001 * 2.5));
}
float4 TL_MeanKeepPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target { return tex2Dfetch(TL_sMean, int2(0, 0)); }
float TL_HAt(float2 uv) { return log2(TL_Luma(tex2Dlod(ReShade::BackBuffer, float4(uv, 0, 0)).rgb) + 0.06); }
float TL_BarRPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float row = 0.0;
    [loop] for (int bx = 0; bx < 12; bx++) row = max(row, TL_Luma(TL_Lin(tex2Dlod(ReShade::BackBuffer, float4((bx + 0.5) / 12.0, uv.y, 0, 0)).rgb)));
    return row;
}
float TL_BarCPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float col = 0.0;
    [loop] for (int by = 0; by < 16; by++) col = max(col, TL_Luma(TL_Lin(tex2Dlod(ReShade::BackBuffer, float4(by % 2 == 0 ? uv.x : 1.0 - uv.x, (by + 0.5) / 16.0, 0, 0)).rgb)));
    return col;
}
float4 TL_LuzPS(float4 vp : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 c = tex2Dlod(ReShade::BackBuffer, float4(uv, 0, 0)).rgb;
    if (TL_Amount <= 0.0 || TL_Debug == 7) return float4(c, 1.0);
    if (TL_Debug == 9)
    {
        float dv = floor(sqrt(saturate(TL_RawD(uv) * 0.25)) * 65535.0 + 0.5), dh = floor(dv / 256.0);
        return float4(dh / 255.0, (dv - dh * 256.0) / 255.0, tex2Dlod(sTSHud, float4(uv, 0, 0)).x, 1.0);
    }
    float z = TL_Zof(uv), hud = TL_HudWide(uv);
    float2 warp = TL_HeatAt(uv, z) * (1.0 - hud), hq = uv + warp;
    if (any(warp != 0.0) && TL_Zof(hq) > z * 0.93) c = lerp(tex2Dlod(ReShade::BackBuffer, float4(hq, 0, 0)).rgb, c, TL_HudAt(hq));   // solo tiembla lo de detras
    // De media a completa resolucion sin que la luz se salga de los bordes.
    float2 hs = float2(TL_W, TL_H), f = uv * hs - 0.5, b = floor(f); f -= b;
    float4 gi = 0.0; float w = 0.0, mess = TL_MessAt(uv);
    [unroll] for (int y = 0; y < 2; y++) [unroll] for (int x = 0; x < 2; x++)
    {
        float2 q = (b + float2(x, y) + 0.5) / hs;
        float k = (x ? f.x : 1.0 - f.x) * (y ? f.y : 1.0 - f.y) + 0.01;
        k *= exp(-abs(tex2Dlod(TL_sNormA, float4(q, 0, 0)).w - z) / (0.02 * z)) + 1e-4;
        gi += tex2Dlod(TL_sGiB, float4(q, 0, 0)) * k; w += k;
    }
    gi /= w;
    [branch] if (mess > 0.0 || w < 0.3)
    {
        float4 wide = 0.0;
        [unroll] for (int a = 0; a < 12; a++)
        {
            float2 o; sincos(a * 2.399963, o.y, o.x);
            wide += tex2Dlod(TL_sGiB, float4(uv + o * sqrt(a + 0.5) * 3.2 / hs, 0, 0)) / 12.0;
        }
        gi = lerp(gi, wide, max(mess * 0.85, (1.0 - smoothstep(0.02, 0.3, w)) * 0.8));
    }
    float3 lin = TL_Lin(c);
    float em = TL_Emits(c), lum = TL_Luma(c);
    float around = tex2Dlod(TL_sRad, float4(uv, 0, 4.0)).a;
    // Color propio de la superficie: lo que se ve entre la luz que hay alrededor.
    float3 alb = clamp(lin / (around * 2.2 + 0.012), 0.0, 0.8);
    alb = lerp(alb, max(alb, TL_Luma(alb).xxx), 0.35);
    float4 g = tex2Dlod(TL_sNormA, float4(uv, 0, 0));
    float4 air = tex2Dfetch(TL_sHaze, int2(0, 0)); float3 ag = TL_Gam(air.rgb);
    float fog = air.a * smoothstep(14.0, 50.0, z) * (1.0 - smoothstep(0.35, 0.95, length(tex2Dlod(TL_sRad, float4(uv, 0, 2.0)).rgb - air.rgb) / (TL_Luma(air.rgb) + 0.004)));
    float near = TL_Near(z) * (1.0 - 0.88 * fog);
    float3 key = TL_Key(); float4 mean = tex2Dfetch(TL_sMean, int2(0, 0));
    float vis = lerp(1.0, TL_Mul(gi.a, g.xyz, TL_Up(), key, lum, em, mess) * lerp(1.0, mean.x, TL_Hold), near * lerp(1.0, 0.22, smoothstep(26.0, 42.0, z)));
    // Lo que ya es oscuro se hunde la mitad: de noche no se pierde el detalle.
    float deep = 1.0 - smoothstep(0.006, 0.11, max(around, TL_Luma(lin)));
    if (vis < 1.0) vis = pow(max(vis, 0.02), lerp(1.0, 0.40, deep));
    // Las bandas negras del modo cine se quedan negras.
    // Una fila es banda si esta negra de lado a lado.
    float row = max(TL_Luma(lin), tex2Dlod(TL_sBarR, float4(0.5, uv.y, 0, 0)).x);
    float col = max(TL_Luma(lin), tex2Dlod(TL_sBarC, float4(uv.x, 0.5, 0, 0)).x), lado = min(uv.x, 1.0 - uv.x);
    float bar = smoothstep(0.0006, 0.002, row) * lerp(smoothstep(0.0006, 0.002, col), 1.0, step(0.16, lado));
    // Relieve: el dibujo de la textura se trata como altura y la luz principal lo ilumina de lado.
    float2 e1 = BUFFER_PIXEL_SIZE * max(1.0, BUFFER_HEIGHT / 1080.0), e2 = e1 * 3.0;
    float2 hg = float2(TL_HAt(uv + float2(e1.x, 0)) - TL_HAt(uv - float2(e1.x, 0)), TL_HAt(uv + float2(0, e1.y)) - TL_HAt(uv - float2(0, e1.y))) * 0.6
              + float2(TL_HAt(uv + float2(e2.x, 0)) - TL_HAt(uv - float2(e2.x, 0)), TL_HAt(uv + float2(0, e2.y)) - TL_HAt(uv - float2(0, e2.y))) * 0.4;
    float skin = smoothstep(0.02, 0.10, c.r - c.g) * smoothstep(0.0, 0.06, c.g - c.b) * smoothstep(0.25, 0.45, c.r) * (1.0 - smoothstep(0.30, 0.45, c.r - c.b));
    hg = hg / (1.0 + length(hg)) * TL_Relief * (1.0 - 0.7 * skin) * (1.0 - em) * near * lerp(1.0, 0.25, smoothstep(12.0, 70.0, z)) * (1.0 - 0.7 * mess);
    float3 nb = normalize(g.xyz - float3(hg, 0) * 0.55);
    float lit = saturate(gi.a * 1.3);
    vis *= exp2((dot(nb, key) - dot(g.xyz, key)) * 1.1 * lit);
    if (TL_Micro > 0.0 && near > 0.0 && z < 45.0)
    {
        float2 kd = key.xy / max(length(key.xy), 1e-3) * e1; float h0 = TL_HAt(uv), top0 = 0.0;
        [unroll] for (int mk = 1; mk <= 5; mk++)
        {
            float2 mq = uv + kd * mk * 1.7;
            top0 = max(top0, (TL_HAt(mq) - h0 - mk * 0.10) * step(abs(TL_Zof(mq) - z), 0.03 * z));
        }
        vis *= 1.0 - 0.34 * saturate(top0 * 0.9) * saturate(TL_Micro) * (1.0 - 0.8 * skin) * (1.0 - em) * smoothstep(45.0, 12.0, z) * smoothstep(0.02, 0.10, lum) * lit * (1.0 - mess);
    }
    // Brillo: metal, cuero y piedra (poco color) devuelven la luz en los cantos.
    float top = max(c.r, max(c.g, c.b)), grey = 1.0 - smoothstep(0.12, 0.45, (top - min(c.r, min(c.g, c.b))) / max(top, 0.05));
    float3 hvec = normalize(key + normalize(-TL_Pos(uv, z)));
    float day = smoothstep(0.02, 0.14, mean.y), sh = saturate(dot(nb, hvec)); sh = pow(sh, 18.0) + 0.6 * pow(sh, 70.0);
    float3 shine = lerp(float3(0.72, 0.92, 1.25), float3(1.12, 1.0, 0.84), day) * sh * grey * lit * lit * (0.02 + 0.98 * sqrt(max(TL_Luma(lin), 0.0))) * lerp(0.05, 0.16, day) * TL_Shine * near * (1.0 - em);
    if (TL_Metal > 0.0 && grey > 0.0)
    {
        float3 vd = normalize(TL_Pos(uv, z)), rr = reflect(vd, nb);
        float2 eq = clamp(uv + rr.xy * float2(1.0 / TL_ASPECT, 1.0) * 0.28, 0.02, 0.98);
        float ff = 0.10 + 0.90 * pow(1.0 - saturate(dot(nb, -vd)), 4.0);
        shine += tex2Dlod(TL_sRad, float4(eq, 0, 4.0)).rgb * ff * grey * grey * lit * sqrt(max(TL_Luma(lin), 0.0)) * 0.85 * TL_Metal * near * (1.0 - em) * smoothstep(60.0, 10.0, z) * (1.0 - skin);
    }
    // Con varios rebotes una esquina clara no se queda negra ni gris: sube antes el color que el gris.
    float moonlit = saturate(dot(nb, key) * 0.85 + 0.15); moonlit *= moonlit;
    float3 occ = pow(max(vis, 0.02), lerp(1.0, 0.92, saturate(c / max(max(c.r, max(c.g, c.b)), 0.02))) );
    // Piel: en la sombra la luz entra y sale rojiza. Hojas: el sol las atraviesa.
    occ = lerp(occ, pow(max(occ, 0.02), float3(0.70, 0.92, 1.0)), skin * saturate(TL_Soft) * near);
    float leaf = smoothstep(0.015, 0.08, c.g - c.r) * smoothstep(0.03, 0.12, c.g - c.b) * near * (1.0 - em) * day;
    // Silueta contra algo mas lejano: le llega la luz de lo que tiene detras.
    float2 side = g.xy / max(length(g.xy), 1e-3) * clamp(0.10 / z, 0.002, 0.02) * float2(1.0 / TL_ASPECT, 1.0);
    float zb = TL_Zof(uv + side), rim = saturate((zb - z) / (0.12 * z) - 0.5) * smoothstep(0.25, 0.8, length(g.xy)) * near * TL_Rim * smoothstep(26.0, 10.0, z) * (1.0 - mess);
    float3 back = tex2Dlod(TL_sRad, float4(uv + side * 3.0, 0, 3.0)).rgb;
    float3 add = (gi.rgb + back * rim) * alb * (1.0 - em) * (1.0 - 0.88 * fog);
    float cap = TL_Luma(lin) * 1.5 + 0.05, al2 = TL_Luma(add);
    add *= cap / (cap + al2);                                 // equilibrio: nunca se come la imagen
    add += lin * float3(0.55, 0.62, 0.10) * leaf * lit * TL_Soft * saturate(0.35 - 0.65 * dot(g.xyz, key) + 0.3);
    // Luna: luz fria de arriba y un filo en las siluetas; la noche gana forma sin aclararse toda.
    float night = 1.0 - day;
    float3 moon = float3(0.62, 0.86, 1.30) * night * TL_Moon * near * lerp(1.0, 0.4, smoothstep(14.0, 45.0, z)) * (1.0 - em) * (1.0 - 0.5 * skin);
    moonlit *= sqrt(moonlit);
    add += moon * (alb * 0.032 + lin * 0.50) * moonlit * lit * lit;
    add += moon * (alb * 0.5 + 0.02) * 0.07 * saturate(rim) * saturate(dot(g.xyz, float3(0, -0.8, 0)) + 0.55);
    // Reflejos: solo suelo liso y gris (piedra, metal, agua).
    float4 refl = tex2Dlod(TL_sRefA, float4(uv, 0, 0));
    float slick = max(grey * grey, smoothstep(0.0, 0.08, c.b - c.r)) * (0.55 + 0.45 * smoothstep(-0.05, 0.25, length(hg))) * smoothstep(0.004, 0.03, TL_Luma(lin)) * (1.0 - skin) * (1.0 - em);
    add += max(refl.rgb - lin * refl.a * 0.6, 0.0) * slick * 0.60 * TL_Reflect;
    float3 glow = (TL_Tent(TL_sU2, uv, PXN(8.0)).rgb * 0.35 + tex2Dlod(TL_sB1, float4(uv, 0, 0)).rgb * 0.05) * TL_Bloom;
    float3 ray = tex2Dlod(TL_sRayA, float4(uv, 0, 0)).rgb * TL_Rays * 0.5 * smoothstep(3.0, 40.0, z) * lerp(0.35, 1.0, near);
    float3 smoke = tex2Dlod(TL_sScat, float4(uv, 0, 0)).rgb, spark = TL_SparksAt(uv, z);
    glow = 1.0 - (1.0 - saturate(glow)) * (1.0 - saturate(smoke)) * (1.0 - saturate(spark));
    glow *= 1.0 / (1.0 + 1.2 * TL_Luma(glow)) * (1.0 - 0.75 * smoothstep(0.10, 0.60, TL_Luma(lin)));
    add *= bar; glow *= bar; ray *= bar; shine *= bar;
    float3 r = lin * occ + add + shine;
    float l0 = max(TL_Luma(lin), 1e-4), k0 = max(TL_Luma(r), 1e-5) / l0, clear = smoothstep(0.03, 0.22, l0) * lerp(0.6, 1.0, day) * (1.0 - em);
    r = lerp(r, lin * k0, 0.6 * clear);                       // tope suave
    if (k0 > 1.0) r *= lerp(1.0, (1.0 + (k0 - 1.0) / (1.0 + (k0 - 1.0) * 3.0)) / k0, clear);
    float3 so = r < 0.6 ? r : 0.6 + 0.4 * (1.0 - exp(-(r - 0.6) / 0.4));
    r = max(so, min(r, lin));                                 // sin quemar los claros ni apagar los blancos
    // Aire: lo lejano toma poco a poco el color del fondo y los planos se separan.
    float mist = (1.0 - exp(-max(z - 24.0, 0.0) / 130.0)) * lerp(0.20, 0.17, day) * TL_Air * air.a * near * bar * (1.0 - em);
    r = lerp(r, air.rgb * lerp(float3(0.85, 1.0, 1.25), float3(0.94, 1.0, 1.08), day), mist);
    r = 1.0 - (1.0 - saturate(r)) * (1.0 - saturate(glow)) * (1.0 - saturate(ray));
    float3 done = lerp(c, TL_Gam(r), TL_Amount * (1.0 - hud) * mean.z);          // pantallas de carga y fundidos: imagen original
    if (TL_Debug == 1) return float4(vis.xxx * 0.5, 1.0);
    if (TL_Debug == 2 || TL_Debug == 3) return float4(TL_Gam(gi.rgb), 1.0);
    if (TL_Debug == 4) return float4(TL_Gam(glow + ray), 1.0);
    if (TL_Debug == 5) return float4(tex2Dlod(TL_sNormA, float4(uv, 0, 0)).xyz * float3(0.5, -0.5, -0.5) + 0.5, 1.0);
    if (TL_Debug == 8) return float4(TL_Gam(refl.rgb + smoke + spark), 1.0);
    if (TL_Debug == 6) return float4(frac(z * 0.1), saturate(z / 100.0), saturate(z / 1000.0), 1.0);
    return float4(done + (TL_IGN(vp.xy) - 0.5) / 255.0 * bar, 1.0);
}
#define TL_P(ps, rt) pass { VertexShader = PostProcessVS; PixelShader = ps; RenderTarget = rt; }
#define TL_P2(ps, ra, rb) pass { VertexShader = PostProcessVS; PixelShader = ps; RenderTarget0 = ra; RenderTarget1 = rb; }
#define TL_PASSES \
    TL_P(TL_BasePS, TL_Base) TL_P(TL_MessPS, TL_Mess) TL_P(TL_NormPS, TL_NormA) TL_P(TL_NormHPS, TL_NormB) TL_P(TL_NormVPS, TL_NormA) \
    TL_P(TL_RadPS, TL_Rad) \
    TL_P(TL_EmPS, TL_Em) \
    TL_P2(TL_CellPS, TL_CellA, TL_CellB) TL_P2(TL_CellKeepPS, TL_CellAOld, TL_CellBOld) \
    TL_P(TL_ListPS, TL_List) \
    TL_P(TL_RtPS, TL_Rt0) TL_P(TL_GiPS, TL_GiA) \
    TL_P2(TL_TempPS, TL_GiB, TL_AccZ) \
    TL_P(TL_Den1PS, TL_GiA) TL_P(TL_KeepPS, TL_Hist) TL_P(TL_KeepZPS, TL_HistZ) \
    TL_P(TL_Den2PS, TL_GiB) TL_P(TL_Den3PS, TL_GiA) TL_P(TL_KeepPS, TL_GiB) \
    TL_P(TL_B1PS, TL_B1) TL_P(TL_B2PS, TL_B2) TL_P(TL_B3PS, TL_B3) TL_P(TL_B4PS, TL_B4) TL_P(TL_B5PS, TL_B5) \
    TL_P(TL_U4PS, TL_U4) TL_P(TL_U3PS, TL_U3) TL_P(TL_U2PS, TL_U2) \
    TL_P(TL_SkyPS, TL_Sky) TL_P(TL_SunPS, TL_Sun) TL_P(TL_SunKeepPS, TL_SunOld) \
    TL_P(TL_RayPS, TL_RayA) TL_P(TL_RayHPS, TL_RayB) TL_P(TL_RayVPS, TL_RayA) \
    TL_P(TL_HazePS, TL_Haze) TL_P(TL_HazeKeepPS, TL_HazeOld) \
    TL_P2(TL_RefPS, TL_RefA, TL_Scat) TL_P2(TL_RefHPS, TL_RefB, TL_ScatB) TL_P2(TL_RefVPS, TL_RefA, TL_Scat) \
    TL_P(TL_MeanPS, TL_Mean) TL_P(TL_MeanKeepPS, TL_MeanOld) \
    TL_P(TL_BarRPS, TL_BarR) TL_P(TL_BarCPS, TL_BarC) \
    pass { VertexShader = PostProcessVS; PixelShader = TL_LuzPS; }
#endif
