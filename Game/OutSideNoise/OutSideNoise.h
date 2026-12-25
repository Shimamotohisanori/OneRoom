#pragma once
#include <random>
#include "SoundManager/SoundManager.h"

class OutsideNoise : public IGameObject
{
public:
	/** 外部の雑音を再生する */
	void Init(SoundManager* sound) { m_sound = sound; m_timer = Random(8.0f, 20.0f); }

	/** プレイヤーの座標と向きを設定する */
	void SetListener(const Vector3& pos, const Vector3& front)
	{
		m_playerPos = pos;
		m_front = front;
	}

	/** 更新処理 */
	void Update();


private:
	/** minからmaxまでのランダムな値を返す */
	float Random(float min, float max)
	{
		return std::uniform_real_distribution<float>(min, max)(m_rand);
	}

	/** サウンドマネージャー */
	SoundManager* m_sound = nullptr;

	/** プレイヤーの座標 */
	Vector3 m_playerPos;

	/** プレイヤーの向き */
	Vector3 m_front;

	/** 雑音を再生するまでの時間 */
	float m_timer = 0.0f;

	/** 雑音を再生するまでの時間の最大値 */
	std::mt19937 m_rand{ std::random_device{}() };
};