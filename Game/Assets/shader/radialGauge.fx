/*!
 * @brief 円形ゲージ用スプライトシェーダー。
 *        真上から時計回りに fill(0~1) の割合だけ緑にする。
 */

cbuffer cb : register(b0)
{
    float4x4 mvp; // モデルビュープロジェクション行列
    float4 mulColor; // 乗算カラー
};

/** 拡張定数バッファ。GameOverDirector の SGaugeData と並びを合わせる */
cbuffer GaugeCb : register(b1)
{
    float fill; // 溜まった割合(0~1)
    float3 pad;
};

struct VSInput
{
    float4 pos : POSITION;
    float2 uv : TEXCOORD0;
};

struct PSInput
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

Texture2D<float4> colorTexture : register(t0);
sampler Sampler : register(s0);

PSInput VSMain(VSInput In)
{
    PSInput psIn;
    psIn.pos = mul(mvp, In.pos);
    psIn.uv = In.uv;
    return psIn;
}

float4 PSMain(PSInput In) : SV_Target0
{
	/** 中心からの向きを、真上=0、時計回りに増える割合(0~1)にする */
    float2 d = In.uv - 0.5f;
    float t = atan2(d.x, -d.y) / 6.2831853f;
    if (t < 0.0f)
    {
        t += 1.0f;
    }

	/** 溜まっていない部分は描かない */
    clip(fill - t);

	/** ボタンの形(アルファ)はそのまま、色だけ緑寄りにする */
    float4 tex = colorTexture.Sample(Sampler, In.uv);
    float3 green = float3(0.1f, 1.0f, 0.2f);
    return float4(lerp(tex.rgb, green, 0.65f), tex.a) * mulColor;
}