#include "stdafx.h"
#include "SANWhiteNoise.h"
#include "SANCalculation.h"
#include "sound/SoundSource.h"

namespace
{
	/** このSAN値以下からホワイトノイズが鳴り始める */
	constexpr float NOISE_START_SAN = 70.0f;

	/** rate=0(鳴り始め)のときの間隔の範囲(秒) */
	constexpr float INTERVAL_MIN_FAR = 8.0f;
	constexpr float INTERVAL_MAX_FAR = 20.0f;

	/** rate=1(SAN値0)のときの間隔の範囲(秒)。差がなくなる */
	constexpr float INTERVAL_MIN_NEAR = 1.0f;
	constexpr float INTERVAL_MAX_NEAR = 1.0f;

	/** 低SANほど音量・ピッチも少し上げる(不要なら1.0固定でOK) */
	constexpr float VOLUME_SCALE_MIN = 0.0f;
	constexpr float VOLUME_SCALE_MAX = 1.0f;

	/** WhiteNoiseSE.wav の長さ(秒) */
	constexpr float NOISE_LENGTH = 1.0f;

	float Lerp(float a, float b, float t) { return a + (b - a) * t; }
}

SANWhiteNoise::~SANWhiteNoise()
{
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	if (sound != nullptr) { sound->StopSE(m_noiseSound); }
}

bool SANWhiteNoise::Start()
{
	m_san = FindGO<SANCalculation>("SANCalculation");

	std::random_device rd;
	m_random.seed(rd());
	return true;
}

float SANWhiteNoise::DecideNextInterval(float rate)
{
	/** 下限と上限をそれぞれSAN値に応じて近づける */
	const float minInterval = Lerp(INTERVAL_MIN_FAR, INTERVAL_MIN_NEAR, rate);
	const float maxInterval = Lerp(INTERVAL_MAX_FAR, INTERVAL_MAX_NEAR, rate);

	std::uniform_real_distribution<float> dist(minInterval, maxInterval);
	return dist(m_random);
}

void SANWhiteNoise::Update()
{
	if (m_san == nullptr) { return; }

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	if (sound == nullptr) { return; }

	/** 1回分の長さだけ鳴らしたら止める */
	if (m_noiseSound != nullptr)
	{
		m_playTimer += g_gameTime->GetFrameDeltaTime();
		if (m_playTimer >= NOISE_LENGTH) { sound->StopSE(m_noiseSound); }
	}

	/** SAN値が0以下(ゲームオーバー)なら、鳴っている音も止めて何も鳴らさない */
	if (m_san->GetSANValue() <= 0)
	{
		sound->StopSE(m_noiseSound);
		m_timer = 0.0f;
		m_nextInterval = -1.0f;
		return;
	}

	/** SAN値が低いほど1.0に近づく */
	float rate = (NOISE_START_SAN - static_cast<float>(m_san->GetSANValue())) / NOISE_START_SAN;
	rate = max(0.0f, min(1.0f, rate));

	/** SAN値が十分高ければ鳴らさない */
	if (rate <= 0.0f)
	{
		m_timer = 0.0f;
		m_nextInterval = -1.0f;
		return;
	}

	/** 次の間隔が未設定なら決める */
	if (m_nextInterval < 0.0f)
	{
		m_nextInterval = DecideNextInterval(rate);
	}

	m_timer += g_gameTime->GetFrameDeltaTime();
	if (m_timer < m_nextInterval) { return; }

	/** 鳴らす(ループなし) */
	if (m_noiseSound != nullptr) { sound->StopSE(m_noiseSound); }
	m_noiseSound = sound->PlayingSE(enWhiteNoiseSE, true);
	m_playTimer = 0.0f;
	if (m_noiseSound != nullptr)
	{
		/** SE音量の設定を土台にして、SANに応じた倍率を掛ける */
		m_noiseSound->SetVolume(sound->GetSEVolume() * Lerp(VOLUME_SCALE_MIN, VOLUME_SCALE_MAX, rate));
	}

	/** タイマーをリセットして、次の間隔をその時のSAN値で決め直す */
	m_timer = 0.0f;
	m_nextInterval = DecideNextInterval(rate);
}