#pragma once
/**
 * Tutorial.h
 * ゲーム開始時に、基本ルールを一度だけまとめて説明するクラス。
 * 表示中はプレイヤーの行動を全て禁止し、SAN値の変化も止まる。
 * Aボタンでページを進め、Bボタンでスキップできる
 */
class Player;
class Pause;
class Tutorial : public IGameObject
{
public:
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	/** チュートリアルを開始する。2回目以降は何もしない */
	void Show();

	/** 表示中のチュートリアルを今すぐ閉じる */
	void Hide();

	/** チュートリアル中か(開始待ちの間も含む) */
	bool IsShowing() const { return m_isShowing; }

private:
	/** ページを更新する */
	void UpdatePage();

	/** 次のページに進む。最後なら閉じる */
	void NextPage();

private:
	/** 表示中のページ番号 */
	int m_pageIndex = 0;

	/** 開始までの待ち時間(秒) */
	float m_delayTimer = 0.0f;

	/** 一度表示したか */
	bool m_isShown = false;

	/** チュートリアル中か */
	bool m_isShowing = false;

	/** 表示前の入力有効状態(閉じたときに戻す) */
	bool m_wasInputEnabled = true;

	/** このページで画像を出すか */
	bool m_isImageVisible = false;

	/** 暗い背景 */
	SpriteRender m_backSprite;

	/** 説明用の画像 */
	SpriteRender m_actionSprite;

	/** 本文と案内 */
	FontRender m_textFont;
	FontRender m_hintFont;

	Player* m_player = nullptr;
	Pause* m_pause = nullptr;
};