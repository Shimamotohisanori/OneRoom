#include "stdafx.h"
#include "Key.h"
#include "Hint/Hint.h"
namespace
{
	/** 暗い部屋のヒントの表示位置(部屋の見た目に合わせて調整) */
	const Vector3 DARK_ROOM_HINT_POSITION = Vector3(100.0f, 450.0f, 0.0f);

	/** ヒント表示時間 */
	constexpr float HINT_DISPLAY_TIME = 60.0f;

	/** キーの初期数 */
	constexpr int INITIAL_KEY_COUNT = 0;

	/** 暗い部屋の鍵の数 */
	constexpr int DARK_ROOM_KEY_COUNT = 1;

	/** ヒントIDの基準値(鍵ヒント用。紙などのヒントとIDが被らないようにする) */
	constexpr int KEY_HINT_ID_BASE = 0;

	/** 鍵の数に対応するヒントの数 */
	constexpr int KEY_HINT_NUM = 4;

	/** 鍵の数ごとのヒント情報 */
	struct KeyHintData
	{
		const wchar_t* text;	// 表示する文章
		float delay;			// 鍵の数が変わってから表示するまでの時間(秒)
	};

	/** 添字が鍵の数 */
	const KeyHintData KEY_HINTS[KEY_HINT_NUM] =
	{
		{ L"スイッチを押せる物を探そう...",		30.0f },	// 0個
		{ L"明るさが変わると、何かが変わるかも",	60.0f },	// 1個(暗闇の謎へ誘導)
		{ L"どれか一つが正解の受話器だ",			60.0f },	// 2個
		{ L"鍵が集まった。脱出しよう！",			0.0f },		// 3個(すぐ表示)
	};
}

Key::Key()
{
}

Key::~Key()
{
}

bool Key::Start()
{
	m_keyCount = INITIAL_KEY_COUNT;

	/** ヒントの取得 */
	m_hint = FindGO<Hint>("Hint");
	return true;
}

void Key::Update()
{
	/** ヒントが存在しない場合は何もしない */
	if (m_hint == nullptr)
	{
		return;
	}

	/** 範囲外の値ならヒントはなし */
	if (m_keyCount < 0 || m_keyCount >= KEY_HINT_NUM)
	{
		return;
	}

	/** 鍵の数が変わったら、タイマーをリセットして仕切り直す */
	if (m_keyCount != m_prevKeyCount)
	{
		m_prevKeyCount = m_keyCount;
		m_hintTimer = 0.0f;
		m_isHintShown = false;
	}

	/** すでにこの段階のヒントを出したなら何もしない */
	if (m_isHintShown)
	{
		return;
	}

	/** 鍵が増えないまま一定時間たったらヒントを出す */
	m_hintTimer += g_gameTime->GetFrameDeltaTime();
	const KeyHintData& data = KEY_HINTS[m_keyCount];
	if (m_hintTimer >= data.delay)
	{
		const int hintId = KEY_HINT_ID_BASE + m_keyCount;

		if (m_keyCount == DARK_ROOM_KEY_COUNT)
		{
			/** 暗い部屋のヒントだけ表示位置を変える */
			m_hint->Show(hintId, data.text, DARK_ROOM_HINT_POSITION, HINT_DISPLAY_TIME);
		}
		else
		{
			m_hint->Show(hintId, data.text);
		}
		m_isHintShown = true;
	}
}