#pragma once
#include "SoundManager/SoundManager.h"
#include <random>

/**
 * SANWhiteNoise.h
 * SAN値に応じて、ホワイトノイズを鳴らすクラス 
 */
class SANCalculation;

class SANWhiteNoise : public IGameObject
{
public:
	~SANWhiteNoise();
	bool Start() override;
	void Update() override;

private:
	/** 次に鳴らすまでの待ち時間を、SAN値に応じた範囲でランダムに決める */
	float DecideNextInterval(float rate);

private:
	SANCalculation* m_san = nullptr;
	SoundSource* m_noiseSound = nullptr;
	float           m_timer = 0.0f;
	float           m_nextInterval = -1.0f;   // 負なら未設定
	std::mt19937    m_random;
};