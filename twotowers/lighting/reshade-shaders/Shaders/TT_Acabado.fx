// Filtro adicional de acabado: conserva una paleta oscura y aumenta contraste local.
// No modifica geometria, no crea iluminacion y no forma parte del modelo DLSS.
#include "ReShade.fxh"
#include "TT_Acabado_math.fxh"
uniform float TT_Finish < ui_label="Acabado adicional"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.0;
uniform float TT_Clarity < ui_label="Claridad de roca y armaduras"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.0;
uniform float TT_Contrast < ui_label="Contraste oscuro"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 0.0;
uniform float TT_ShadowKeep < ui_label="Conservar detalle en sombras"; ui_type="slider"; ui_min=0.0; ui_max=1.0; > = 1.0;
uniform float TT_Saturation < ui_label="Saturacion del acabado"; ui_type="slider"; ui_min=0.5; ui_max=1.5; > = 1.0;
uniform bool TT_ProtectHUD < ui_label="Proteger zonas del HUD y subtitulos (aproximado)"; > = true;
float4 TT_FinishPS(float4 position : SV_Position, float2 uv : TEXCOORD) : SV_Target
{
    float3 original = tex2D(ReShade::BackBuffer, uv).rgb;
    if (TT_Finish <= 0.0) return float4(original, 1.0);
    float2 radius = ReShade::PixelSize * 4.0;
    float3 broad = original * 4.0;
    broad += tex2D(ReShade::BackBuffer, uv + float2(radius.x, 0)).rgb;
    broad += tex2D(ReShade::BackBuffer, uv - float2(radius.x, 0)).rgb;
    broad += tex2D(ReShade::BackBuffer, uv + float2(0, radius.y)).rgb;
    broad += tex2D(ReShade::BackBuffer, uv - float2(0, radius.y)).rgb;
    return float4(TT_FinishPixel(original, TT_Luma(broad / 8.0), uv, TT_Finish,
        TT_Clarity, TT_Contrast, TT_ShadowKeep, TT_Saturation, TT_ProtectHUD), 1.0);
}
technique TT_Acabado < ui_label="Las Dos Torres - acabado adicional (filtro espacial)"; >
{
    pass { VertexShader=PostProcessVS; PixelShader=TT_FinishPS; }
}
