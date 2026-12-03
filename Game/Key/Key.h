#pragma once
/**
 * Key.h
 * キークラス
 * ここでキーの操作や状態を管理する。
 */
class Hint;
class Key : public IGameObject
{
public:
	Key();
	~Key();
	bool Start();
	void Update();

	/** キーの数を増やす */
	void AddKey() { m_keyCount++; }

	/** キーの数を取得 */
	int GetKeyCount() const { return m_keyCount; }

private:
	/** ヒント */
	Hint* m_hint = nullptr;

	/** キーの数 */
	int m_keyCount = 0;

	/** 前フレームの鍵の数(変化の検出用) */
	int m_prevKeyCount = -1;

	/** 鍵の数が変わってからの経過時間 */
	float m_hintTimer = 0.0f;

	/** 今の段階のヒントを出し終えたか */
	bool m_isHintShown = false;
};

