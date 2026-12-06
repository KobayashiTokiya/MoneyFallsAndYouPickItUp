#include "Skybox.hlsli"

TextureCube<float4> gTexture : register(t0);
SamplerState gSampler : register(s0);

struct PixelShaderOutput
{
    float4 color : SV_TARGET0;
};

PixelShaderOutput main(VertexShaderOutput input)
{
    PixelShaderOutput output;
    float4 texColor = gTexture.Sample(gSampler, input.texcoord);

    if (texColor.r == 0.0f && texColor.g == 0.0f && texColor.b == 0.0f)
    {
        // 高さを 0.0（下）〜 1.0（上）に変換
        float t = saturate(normalize(input.texcoord).y * 0.5f + 0.5f);

        // 下（明るい青みグレー）から上（深いネイビー）へのグラデーション
        float3 bottomColor = float3(0.18f, 0.24f, 0.36f);
        float3 topColor = float3(0.05f, 0.08f, 0.16f);

        texColor = float4(lerp(bottomColor, topColor, t), 1.0f);
    }

    output.color = texColor;
    return output;
}