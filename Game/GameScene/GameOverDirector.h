#pragma once
/**
 * GameOverDirector.h
 * ゲームオーバー演出クラス
 * SAN値が0になってから、ゲームオーバー画面へ移るまでの演出を行う。
 * 終わると IsFinished() が true になる。次の画面へ進めるのは Game の役目。
 */
class Player;
class GameCamera;
class SoundManager;
class Fade;

class GameOverDirector : public IGameObject
{
public:
	GameOverDirector();
	~GameOverDirector();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	/** 演出が最後まで終わったか */
	bool IsFinished() const { return m_state == EnState::enState_Finished; }

private:
	/** 演出の状態 */
	enum class EnState
	{
		enState_FadeOut,		// 暗転
		enState_Reset,			// 初期位置へ戻す(黒い画面のまま)
		enState_FadeIn,			// 明転
		enState_Dark,			// 暗闇で少し待つ
		enState_LookAround,		// 懐中電灯を点けて、見回す
		enState_BehindSound,	// 背後の音
		enState_TurnBehind,		// ゆっくり振り返る
		enState_BehindHold,		// 後ろには何もいない
		enState_TurnFront,		// 前を向く
		enState_Silence,		// 静寂
		enState_Jumpscare,		// 顔が出てくる
		enState_Blackout,		// 一瞬でブラックアウト
		enState_Finished,		// 終了
	};

	/** 状態を切り替える(切り替え時の処理もここ) */
	void ChangeState(EnState next);

	/** 視点を、指定の向きへゆっくり向け始める */
	void StartTurn(float yaw, float pitch, float duration);

	/** 視点を向ける処理を進める。向き終わったら true */
	bool UpdateTurn(float deltaTime);

	/** 今の yaw / pitch をカメラへ反映する */
	void UpdateCamera();

	/** 顔の位置を更新する(t: 0=下 / 1=最終位置) */
	void UpdateFace(float t);

	/** ゲーム中のUIを消す */
	void HideUI();

private:
	EnState m_state = EnState::enState_FadeOut;

	/** 今の状態になってからの経過時間 */
	float m_stateTimer = 0.0f;

	/** 演出中の視点(度数) */
	float m_yaw = 0.0f;
	float m_pitch = 0.0f;

	/** 視点を向ける処理の、開始/目標/経過 */
	float m_turnFromYaw = 0.0f;
	float m_turnToYaw = 0.0f;
	float m_turnFromPitch = 0.0f;
	float m_turnToPitch = 0.0f;
	float m_turnTime = 0.0f;
	float m_turnDuration = 0.0f;

	/** 見回しの何番目か */
	int m_lookIndex = 0;

	/** 演出中のカメラ位置 */
	Vector3 m_eyePosition = Vector3::Zero;

	/** カメラを演出が操作しているか */
	bool m_isCameraControlled = false;

	/** 顔を表示するか */
	bool m_isFaceVisible = false;

	/** 顔のモデル */
	ModelRender m_faceModel;

	/** 顔が出るときの大きな音 */
	SoundSource* m_scareSE = nullptr;

	/** プレイヤー */
	Player* m_player = nullptr;

	/** ゲームカメラ */
	GameCamera* m_gameCamera = nullptr;

	/** サウンドマネージャー */
	SoundManager* m_soundManager = nullptr;

	/** フェード */
	Fade* m_fade = nullptr;

	/** 顔を照らす専用のライト(懐中電灯の光源より手前の顔にも光を当てるため) */
	SpotLight m_scareLight;
};