#pragma once
/**
 * ArrowEffect.h
 * 「ここに置く」ことを知らせる矢印エフェクト
 */
class ArrowEffect
{
public:
	ArrowEffect() {}
	~ArrowEffect() { Hide(); }

	/** 表示する(すでに表示中なら位置だけ更新) */
	void Show(const Vector3& pos, const Vector3& scale = Vector3::One);

	/** 消す */
	void Hide();

	/** 表示中か */
	bool IsShowing() const { return m_emitter != nullptr; }

private:
	nsK2EngineLow::EffectEmitter* m_emitter = nullptr;

	/** 上下の動きのための経過時間 */
	float m_time = 0.0f;
};