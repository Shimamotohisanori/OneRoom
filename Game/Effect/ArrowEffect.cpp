#include "stdafx.h"
#include "ArrowEffect.h"
#include "EffectManager/EffectManager.h"

namespace
{
	/** 上下に揺れる幅 */
	constexpr float BOB_HEIGHT = 15.0f;

	/** 上下に揺れる速さ(ラジアン/秒) */
	constexpr float BOB_SPEED = 3.0f;
}

void ArrowEffect::Show(const Vector3& pos, const Vector3& scale)
{
	/** 経過時間を進めて、上下のオフセットを計算する */
	m_time += g_gameTime->GetFrameDeltaTime();
	Vector3 bobPos = pos;
	bobPos.y += sinf(m_time * BOB_SPEED) * BOB_HEIGHT;

	/** すでにエフェクトが存在する場合は位置を更新する */
	if (m_emitter != nullptr) {
		m_emitter->SetPosition(bobPos);
		return;
	}
	m_emitter = NewGO<nsK2EngineLow::EffectEmitter>(0);
	m_emitter->Init((int)EffectID::EffectID_Arrow);
	m_emitter->SetPosition(bobPos);
	m_emitter->SetScale(scale);
	m_emitter->Play();
}

void ArrowEffect::Hide()
{
	m_time = 0.0f;   // 次に出すときは動きを最初から始める

	if (m_emitter == nullptr) { return; }
	if (!m_emitter->IsDead()) {
		m_emitter->Stop();
		DeleteGO(m_emitter);
	}
	m_emitter = nullptr;
}