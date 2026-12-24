// Acabado SDR propio del mod. Filtro espacial adicional; no es DLSS ni ray tracing.
#ifndef TT_ACABADO_MATH
#define TT_ACABADO_MATH
float TT_Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float TT_HudMask(float2 uv)
{
    float health = (1.0 - smoothstep(0.34, 0.38, uv.x)) * (1.0 - smoothstep(0.23, 0.27, uv.y));
    float orb = (1.0 - smoothstep(0.15, 0.19, uv.x)) * smoothstep(0.63, 0.68, uv.y);
    float arrows = smoothstep(0.81, 0.85, uv.x) * smoothstep(0.71, 0.76, uv.y);
    float subs = smoothstep(0.83, 0.88, uv.y) * smoothstep(0.15, 0.20, uv.x) * (1.0 - smoothstep(0.80, 0.85, uv.x));
    return 1.0 - max(max(health, orb), max(arrows, subs));
}
float3 TT_FinishPixel(float3 original, float wide_luma, float2 uv, float amount,
                      float clarity, float contrast, float shadow_keep, float saturation, bool protect_hud)
{
    float luma = TT_Luma(original);
    float target = luma + clarity * clamp(luma - wide_luma, -0.055, 0.055);
    float curve = target * target * (3.0 - 2.0 * target);
    target = lerp(target, curve, contrast * 0.45 * smoothstep(0.025, 0.25, luma));
    target = max(target, luma * lerp(0.65, 1.0, shadow_keep));
    target = lerp(luma, target, smoothstep(0.002, 0.03, luma));
    float3 color = original * (target / max(luma, 0.0001));
    color = lerp(target.xxx, color, saturation);
    float mask = protect_hud ? TT_HudMask(uv) : 1.0;
    return lerp(original, saturate(color), amount * mask);
}
#endif
