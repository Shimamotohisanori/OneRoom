#include "stdafx.h"
#include "Hint.h"

namespace
{
	/** ヒントの表示位置 */
	const Vector3 HINT_FONT_POSITION = Vector3(370.0f, 450.0f, 0.0f);

	/** ヒントの文字の色(フェード時はアルファ値だけ変える) */
	constexpr float HINT_COLOR_R = 1.0f;
	constexpr float HINT_COLOR_G = 1.0f;
	constexpr float HINT_COLOR_B = 1.0f;

	/** ヒントの文字のスケール */
	constexpr float HINT_FONT_SCALE = 1.25f;

	/** フェードアウトにかける時間(秒) */
	constexpr float FADE_OUT_TIME = 0.5f;

	/** アルファ値の最大・最小 */
	constexpr float ALPHA_MAX = 1.0f;
	constexpr float ALPHA_MIN = 0.0f;
}

bool Hint::Start()
{
	m_font.SetPosition(HINT_FONT_POSITION);
	m_font.SetScale(HINT_FONT_SCALE);
	m_font.SetColor(Vector4::White);
	return true;
}

void Hint::Show(int id, const wchar_t* text, float duration)
{
	/** 表示済みか、他のヒントを表示中なら出さない */
	if (m_shownIds.count(id) > 0 || m_isShowing) { return; }
	m_shownIds.insert(id);

	m_font.SetText(text);
	m_duration = duration;
	m_timer = 0.0f;
	m_isShowing = true;
}

void Hint::Show(int id, const wchar_t* text, const Vector3& position, float duration)
{
	/** 抑制中か、表示済みか、他のヒントを表示中なら出さない */
	if (m_isSuppressed || m_shownIds.count(id) > 0 || m_isShowing) { return; }
	m_shownIds.insert(id);

	m_font.SetPosition(position);
	m_font.SetText(text);
	m_duration = duration;
	m_timer = 0.0f;
	m_isShowing = true;
}

void Hint::SetSuppressed(bool isSuppressed)
{
	/** ヒントの表示を抑制するかどうか */
	m_isSuppressed = isSuppressed;

	/** 抑制を始めたら、今出ているヒントもすぐ消す */
	if (isSuppressed) { m_isShowing = false; }
}

void Hint::Update()
{
	if (!m_isShowing) { return; }

	m_timer += g_gameTime->GetFrameDeltaTime();

	/** 最後の一定時間でフェードアウト */
	const float remain = m_duration - m_timer;
	const float alpha = (std::min)(remain / FADE_OUT_TIME, ALPHA_MAX);
	m_font.SetColor(Vector4(HINT_COLOR_R, HINT_COLOR_G, HINT_COLOR_B, (std::max)(alpha, ALPHA_MIN)));

	if (m_timer >= m_duration) { m_isShowing = false; }
}

void Hint::Render(RenderContext& rc)
{
	if (!m_isShowing) { return; }
	m_font.Draw(rc);
}