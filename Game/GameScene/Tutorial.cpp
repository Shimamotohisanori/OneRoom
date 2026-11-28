#include "stdafx.h"
#include "Tutorial.h"
#include "Source/Actor/Player/Player.h"
#include "GameScene/Pause.h"
#include <vector>

namespace
{
	const char* BLACK_SPRITE_PATH = "Assets/sprite/Black/Black.dds";
	const char* ACTION_SPRITE_PATH = "Assets/Effects/Action.dds";

	constexpr float BACK_WIDTH = 1920.0f;
	constexpr float BACK_HEIGHT = 1080.0f;

	/** 背景の透明度(大きいほど暗い) */
	const Vector4 BACK_COLOR = Vector4(1.0f, 1.0f, 1.0f, 0.7f);

	constexpr float ACTION_WIDTH = 500.0f;
	constexpr float ACTION_HEIGHT = 500.0f;
	const Vector3 ACTION_POSITION = Vector3(0.0f, 100.0f, 0.0f);

	const Vector3 TEXT_POSITION = Vector3(-450.0f, -250.0f, 0.0f);
	const Vector3 HINT_POSITION = Vector3(250.0f, -400.0f, 0.0f);
	constexpr float TEXT_SCALE = 1.5f;
	constexpr float HINT_SCALE = 1.0f;

	/** ゲーム開始から、チュートリアルを出すまでの待ち時間(フェードインが終わるのを待つ) */
	constexpr float START_DELAY = 1.0f;

	const wchar_t* HINT_NEXT = L"A: 次へ    B: スキップ";
	const wchar_t* HINT_CLOSE = L"A: 閉じる";

	/** 1ページ分 */
	struct TutorialPage
	{
		const wchar_t* text;	// このページの説明文
		bool hasImage;			// このページで画像を出すか
	};

	const std::vector<TutorialPage> TUTORIAL_PAGES =
	{
		{ L"このマークが出ている物は、Aボタンで調べられる", true },
		{ L"Yボタンで、ライトの点灯・消灯ができる", false },
		{ L"暗い場所や走り続けると、SAN値が減っていく\n明るい場所にいると、少しずつ回復する", false },
		{ L"鍵を3つ集めて、出口を目指そう", false },
	};
}

bool Tutorial::Start()
{
	/** プレイヤーの取得 */
	m_player = FindGO<Player>("Player");

	/** 暗い背景の初期化 */
	m_backSprite.Init(BLACK_SPRITE_PATH, BACK_WIDTH, BACK_HEIGHT);
	m_backSprite.SetPosition(Vector3::Zero);
	m_backSprite.SetMulColor(BACK_COLOR);
	m_backSprite.Update();

	/** 説明用の画像の初期化 */
	m_actionSprite.Init(ACTION_SPRITE_PATH, ACTION_WIDTH, ACTION_HEIGHT);
	m_actionSprite.SetPosition(ACTION_POSITION);
	m_actionSprite.Update();

	/** フォントの初期化 */
	m_textFont.SetPosition(TEXT_POSITION);
	m_textFont.SetScale(TEXT_SCALE);
	m_textFont.SetColor(Vector4::White);

	/** 案内文の初期化 */
	m_hintFont.SetPosition(HINT_POSITION);
	m_hintFont.SetScale(HINT_SCALE);
	m_hintFont.SetColor(Vector4::White);
	return true;
}

void Tutorial::Update()
{
	if (!m_isShowing) { return; }

	if (m_pause == nullptr) {
		m_pause = FindGO<Pause>("Pause");
	}
	if (m_pause != nullptr && m_pause->GetIsPaused()) { return; }

	/** 開始待ちの間は、操作を止めたまま待つ */
	if (m_delayTimer > 0.0f) {
		m_delayTimer -= g_gameTime->GetFrameDeltaTime();
		return;
	}

	/** プレイヤー側の入力はロック中なので、パッドから直接読む */
	if (g_pad[0]->IsTrigger(enButtonB)) {
		Hide();
		return;
	}
	if (g_pad[0]->IsTrigger(enButtonA)) {
		NextPage();
	}
}

void Tutorial::Render(RenderContext& rc)
{
	/** 開始待ちの間は、何も描かない */
	if (!m_isShowing || m_delayTimer > 0.0f) { return; }

	m_backSprite.Draw(rc);
	if (m_isImageVisible) {
		m_actionSprite.Draw(rc);
	}
	m_textFont.Draw(rc);
	m_hintFont.Draw(rc);
}

void Tutorial::Show()
{
	/** 一度だけ表示する */
	if (m_isShown || m_isShowing) { return; }
	m_isShown = true;

	m_pageIndex = 0;
	m_isShowing = true;
	m_delayTimer = START_DELAY;

	/** 開始待ちの間から、移動も、A/B/Y/ポーズも全て禁止する */
	m_wasInputEnabled = m_player->GetIsInputEnabled();
	m_player->SetInputEnabled(false);
	m_player->SetActionLocked(true);

	UpdatePage();
}

void Tutorial::Hide()
{
	if (!m_isShowing) { return; }

	m_isShowing = false;

	/** 表示前の状態に戻す */
	m_player->SetActionLocked(false);
	m_player->SetInputEnabled(m_wasInputEnabled);
}

void Tutorial::NextPage()
{
	/** ページ番号を進める。最後のページなら閉じる */
	m_pageIndex++;

	/** ページ番号が範囲外なら閉じる */
	if (m_pageIndex >= static_cast<int>(TUTORIAL_PAGES.size())) {
		Hide();
		return;
	}
	/** ページを更新する */
	UpdatePage();
}

void Tutorial::UpdatePage()
{
	/** 現在のページの内容を反映する */
	const TutorialPage& page = TUTORIAL_PAGES[m_pageIndex];

	/** 説明文を反映する */
	m_textFont.SetText(page.text);
	m_isImageVisible = page.hasImage;

	/** 次のページがあるかどうかで、案内文を変える */
	const bool isLast = (m_pageIndex + 1 >= static_cast<int>(TUTORIAL_PAGES.size()));
	m_hintFont.SetText(isLast ? HINT_CLOSE : HINT_NEXT);
}