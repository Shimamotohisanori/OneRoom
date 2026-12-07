#pragma once
/** 
 * Hint.h
 * ヒントの表示を管理するクラス
 */
class Hint : public IGameObject
{
public:
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	/** ヒントを表示する */
	void Show(int id, const wchar_t* text, float duration = 4.0f);
	void Show(int id, const wchar_t* text, const Vector3& position, float duration = 4.0f);

	/** ヒントの表示を止める/再開する(止めると、表示中のヒントも消える) */
	void SetSuppressed(bool isSuppressed);


private:
	/** ヒントの表示を終了する */
	FontRender m_font;

	/** 見せるヒントのID */
	std::set<int> m_shownIds;

	/** ヒントの表示中のタイマー */
	float m_timer = 0.0f;

	/** ヒントの表示時間 */
	float m_duration = 0.0f;

	/** ヒントの表示中かどうか */
	bool  m_isShowing = false;

	/** ヒントを出さない状態か */
	bool m_isSuppressed = false;
};

