#pragma once

/**
 * GaugeSpriteRender.h
 * SpriteInitData(独自シェーダー)で初期化できるスプライトレンダラー。
 * SpriteRender と同じく、2D描画パスから描かれる。
 */
class GaugeSpriteRender : public nsK2Engine::IRenderer
{
public:
	void Init(const SpriteInitData& initData)
	{
		m_sprite.Init(initData);
	}

	void SetPosition(const Vector3& pos) { m_position = pos; }

	void Update()
	{
		m_sprite.Update(m_position, Quaternion::Identity, Vector3::One, Sprite::DEFAULT_PIVOT);
	}

	/** 描画リストへ登録する(描きたいフレームだけ呼ぶ) */
	void Draw(RenderContext& rc);

private:
	/** 2D描画パスから呼ばれる */
	void OnRender2D(RenderContext& rc) override
	{
		m_sprite.Draw(rc);
	}

private:
	Sprite m_sprite;
	Vector3 m_position = Vector3::Zero;
};