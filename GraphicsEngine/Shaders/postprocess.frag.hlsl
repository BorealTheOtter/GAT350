#include "Uniforms.hlsli"
#include "Lighting.hlsli"
 
Texture2D<float4> basemap_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState cubemap_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
};

cbuffer MatUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
};
 
struct Input
{
    float2 texcoord : TEXCOORD0;
    float4 position : SV_Position;
};

float Random(float2 p)
{
    float3 p3 = frac(float3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return frac((p3.x + p3.y) * p3.z);
}

float4 main(Input input) : SV_Target0
{
    uint effects = material.iparams[0];
    
    float2 uv = input.texcoord;
    
    if (effects & PIXELATE)
    {
        uv = floor(uv * 100.0) / 100.0;
    }
        if (effects & WAVE)
            uv.x = uv.x + sin(frame.time + uv.y * 40) * 0.01;
    
    float3 color = basemap_texture.Sample(cubemap_sampler, uv).rgb;
    
        if (effects & GRAYSCALE)
            color = dot(color, float3(0.299, 0.587, 0.114));
        if (effects & INVERT)
            color = float3(1, 1, 1) - color;
        if (effects & TINT)
            color *= material.color.rgb;
        if (effects & POSTERIZE)
        {
            float levels = max(2.0, (float) material.iparams[1]);
            color = floor(color * (levels - 1.0) + 0.5) / (levels - 1.0);
        }
        if (effects & GRAIN)
        {
            float noise = Random(input.position.xy + frame.time);
            color += (noise - 0.5) * 0.25;
        }
        if (effects & SCANLINE && fmod(input.position.y, 3.0) < 1.0)
            color *= 0.75;
    
        if (effects & VIGNETTE)
        {
            float d = distance(uv, float2(0.5, 0.5));
            color *= 1.0 - smoothstep(0.3, 0.8, d);
        }
    
    //brightness
        color *= material.params[1];
    
        return float4(color, 1);
    }
