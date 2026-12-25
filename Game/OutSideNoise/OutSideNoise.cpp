#include "stdafx.h"
#include "OutsideNoise.h"
#include <algorithm>
#include <cmath>

namespace
{
	/** 建物の外壁の座標（自分のマップに合わせて変更）*/
	const float MIN_X = -500.0f, MAX_X = 500.0f;
	const float MIN_Z = -500.0f, MAX_Z = 500.0f;
	const float OUTSIDE_MAX = 300.0f;     /** 壁から外へ最大どれだけ離すか */
	const float HEARING_RANGE = 1500.0f;  /** この距離で最小音量 */
}

void OutsideNoise::Update()
{
	if (m_sound == nullptr) { return; }

	m_timer -= g_gameTime->GetFrameDeltaTime();
	if (m_timer > 0.0f) { return; }

	/** 次に鳴るまでの秒数 */
	m_timer = Random(8.0f, 30.0f);

	/** 建物の外周から1点を選び、外側へずらす */
	const float w = MAX_X - MIN_X, d = MAX_Z - MIN_Z;
	float t = Random(0.0f, 2.0f * (w + d));
	const float off = Random(20.0f, OUTSIDE_MAX);
	float x, z;
	if (t < w) { x = MIN_X + t;           z = MIN_Z - off; }
	else if (t < 2 * w) { x = MIN_X + (t - w);     z = MAX_Z + off; }
	else if (t < 2 * w + d) { x = MIN_X - off;         z = MIN_Z + (t - 2 * w); }
	else { x = MAX_X + off;         z = MIN_Z + (t - 2 * w - d); }

	/** 遠いほど小さくする */
	const float dist = std::hypot(x - m_playerPos.x, z - m_playerPos.z);
	const float rate = (std::min)(dist / HEARING_RANGE, 1.0f);
	const float volume = m_sound->GetSEVolume() * (1.0f - 0.75f * rate) * Random(0.7f, 1.0f);

	const SoundSE se = Random(0.0f, 1.0f) < 0.5f ? enKnockMuffledSE : enScratchMuffledSE;
	SoundSource* source = m_sound->PlayingSE(se, false);
	source->SetVolume(volume);

	/** プレイヤーから見た音の方向（ - 1:左 ～ + 1 : 右）*/
	const float dx = x - m_playerPos.x, dz = z - m_playerPos.z;
	const float len = std::hypot(dx, dz) * std::hypot(m_front.x, m_front.z);
	float pan = 0.0f;
	if (len > 0.001f)
	{
		pan = (dx * m_front.z - dz * m_front.x) / len;
	}

	/** 左右の音量を決める */
	const float angle = (pan * 0.9f + 1.0f) * 3.14159265f / 4.0f;
	const int in = source->GetNumInputChannel();
	const int out = g_soundEngine->GetNumChannel();
	if (in > 2 || out < 2 || out > 8) { return; }
	
	/** オーディオ出力マトリクス */
	/** 左右のスピーカーに音を分配する */
	float matrix[16] = {};

	/** 左スピーカー */
	matrix[0] = std::cos(angle);

	/** 右スピーカー */
	matrix[in + (in == 2 ? 1 : 0)] = std::sin(angle); 
	source->GetXAudio2SourceVoice()->SetOutputMatrix(nullptr, in, out, matrix);
}