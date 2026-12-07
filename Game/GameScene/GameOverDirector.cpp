#include "stdafx.h"
#include "GameOverDirector.h"
#include "Fade.h"
#include "GameCamera/GameCamera.h"
#include "Source/Actor/Player/Player.h"
#include "Source/Actor/Stage/LightObject/LightObject.h"
#include "SoundManager/SoundManager.h"
#include "SAN/SANUI.h"
#include "SAN/SANRedEffect.h"
#include "Key/KeyUI/KeyUI.h"
#include "IntroductionUI/IntroductionUI.h"
#include "Hint/Hint.h"

namespace
{
	/** 見回しの目標。yaw / pitch(度数)と、そこへ向くまでの秒数 */
	struct LookPoint
	{
		float yaw;
		float pitch;
		float time;
	};
	const LookPoint LOOK_POINTS[] =
	{
		{ 40.0f, -5.0f, 1.4f },	// 右を見る
		{ -45.0f,-5.0f, 2.2f },	// 左を見る
		{ 20.0f, -5.0f, 1.6f },	// 少し右を見る
		{ 0.0f,  0.0f, 1.0f },	// 正面に戻る
	};
	constexpr int LOOK_POINT_NUM = sizeof(LOOK_POINTS) / sizeof(LOOK_POINTS[0]);

	/** 顔のモデル */
	const char* FACE_MODEL_PATH = "Assets/modelData/Monster/Monster.tkm";

	/** Bボタンの画像パス */
	const char* B_BUTTON_SPRITE_PATH = "Assets/sprite/Button/BButton.dds";

	/** ゲージのシェーダー */
	const char* GAUGE_FX_FILE_PATH = "Assets/shader/radialGauge.fx";

	/** Bボタンの画像の表示位置 */
	const Vector3 B_BUTTON_POSITION = Vector3(850.0f, -450.0f, 0.0f);

	/** 全身モデルなので、顔を大きく見せるにはスケールを上げる */
	const Vector3 FACE_SCALE = Vector3(1.0f, 1.0f, 1.0f);

	/** 演出をする位置(廊下の中間あたり)。プレイヤー座標なので、Yは歩いているときの値に合わせる */
	const Vector3 DIRECTION_POSITION = Vector3(50.0f, 0.0f, 150.0f);

	/** 顔を照らすライトの設定 */
	const Vector3 SCARE_LIGHT_COLOR = Vector3(0.5f, 0.5f, 0.5f);
	constexpr float SCARE_LIGHT_RANGE = 250.0f;
	constexpr float SCARE_LIGHT_ANGLE_DEG = 70.0f;
	constexpr float SCARE_LIGHT_POW = 1.0f;

	constexpr float DEG_TO_RAD = 3.14159265f / 180.0f;

	/** Bボタン画像の横幅 */
	constexpr float B_BUTTON_WIDTH = 100.0f;

	/** Bボタン画像の高さ */
	constexpr float B_BUTTON_HEIGHT = 100.0f;

	/** カメラの高さ(GameCamera の CAMERA_HEIGHT_ADJUSTMENT と同じ値にする) */
	constexpr float CAMERA_HEIGHT = 70.0f;

	/** 初期位置での向き(度数)。最初に正面を向いている向き */
	constexpr float START_YAW = 0.0f;

	/** 振り返ったときの向き */
	constexpr float BEHIND_YAW = 180.0f;

	/** 顔のモデルのカメラからの距離 */
	constexpr float FACE_Z_OFFSET = -50.0f;

	/** 各状態の時間(秒) */
	constexpr float FADE_OUT_TIME = 1.5f;
	constexpr float RESET_TIME = 0.5f;
	constexpr float FADE_IN_TIME = 1.5f;
	constexpr float DARK_WAIT_TIME = 0.8f;
	constexpr float BEHIND_SOUND_DELAY = 1.5f;
	constexpr float TURN_BEHIND_TIME = 4.0f;
	constexpr float BEHIND_HOLD_TIME = 1.5f;
	constexpr float TURN_FRONT_TIME = 2.5f;
	constexpr float SILENCE_TIME = 2.0f;
	constexpr float JUMPSCARE_TIME = 1.0f;
	constexpr float FACE_RISE_TIME = 0.25f;
	constexpr float BLACKOUT_FADE_TIME = 0.02f;
	constexpr float BLACKOUT_HOLD_TIME = 1.5f;

	/** モデルの原点(足元)から顔の中心までの高さ(スケール1.0のとき)。3ds Maxで測る */
	constexpr float FACE_HEIGHT_IN_MODEL = 0.0f;

	/** カメラから顔までの距離(懐中電灯の光源は約42前なので、それより先に置く) */
	constexpr float FACE_DISTANCE = 8.5f;

	/** 目線からの顔の高さ(0で目線と同じ高さ)。出てくる前と、最終位置 */
	constexpr float FACE_START_Y = -150.0f;
	constexpr float FACE_END_Y = -66.25f;

	/** 振り返ったときの視線の角度(度数)。マイナスで下向き。光を床や壁に当てるため */
	constexpr float BEHIND_PITCH = -12.0f;

	/** 顔がカメラの方を向くための補正。モデルの正面が逆なら 0 にする */
	constexpr float FACE_YAW_OFFSET_DEG = 180.0f;

	/** ライトを、カメラよりどれだけ後ろに置くか */
	constexpr float SCARE_LIGHT_BACK_OFFSET = 10.0f;

	/** スキップに必要なBボタンの長押し時間(秒) */
	constexpr float SKIP_HOLD_TIME = 5.0f;
}

GameOverDirector::GameOverDirector()
{
}

GameOverDirector::~GameOverDirector()
{
	/** 次のプレイに消灯が残らないようにする */
	LightObject::SetAllLightsOff(false);

	/** 次のプレイでヒントが出なくならないように戻す */
	if (auto* hint = FindGO<Hint>("Hint")) { hint->SetSuppressed(false); }
}

bool GameOverDirector::Start()
{

	/** 演出中はヒントを出さない */
	if (auto* hint = FindGO<Hint>("Hint")) { hint->SetSuppressed(true); }

	m_player = FindGO<Player>("Player");
	m_gameCamera = FindGO<GameCamera>("GameCamera");
	m_soundManager = FindGO<SoundManager>("soundManager");
	m_fade = FindGO<Fade>("Fade");

	/** Bボタンの画像を初期化 */
	m_bButtonSprite.Init(B_BUTTON_SPRITE_PATH,B_BUTTON_WIDTH,B_BUTTON_HEIGHT);
	m_bButtonSprite.SetPosition(B_BUTTON_POSITION);
	m_bButtonSprite.Update();

	/** ゲージ用のスプライト(ボタンと同じ画像を、ゲージシェーダーで描く) */
	SpriteInitData gaugeInit;
	gaugeInit.m_ddsFilePath[0] = B_BUTTON_SPRITE_PATH;
	gaugeInit.m_fxFilePath = GAUGE_FX_FILE_PATH;
	gaugeInit.m_width = static_cast<UINT>(B_BUTTON_WIDTH);
	gaugeInit.m_height = static_cast<UINT>(B_BUTTON_HEIGHT);
	gaugeInit.m_alphaBlendMode = AlphaBlendMode_Trans;
	gaugeInit.m_expandConstantBuffer = &m_gaugeData;
	gaugeInit.m_expandConstantBufferSize = sizeof(m_gaugeData);
	m_gaugeSprite.Init(gaugeInit);
	m_gaugeSprite.SetPosition(B_BUTTON_POSITION);
	m_gaugeSprite.Update();

	/** 顔のモデルを初期化(最初は表示しない) */
	m_faceModel.Init(FACE_MODEL_PATH);
	m_faceModel.SetScale(FACE_SCALE);

	/** 顔を照らすライトを初期化(最初は消灯) */
	const float angleRad = Math::DegToRad(SCARE_LIGHT_ANGLE_DEG);
	m_scareLight.Init();
	m_scareLight.SetColor(g_vec3Zero);
	m_scareLight.SetColor2(g_vec3Zero);
	m_scareLight.SetColor3(g_vec3Zero);
	m_scareLight.SetRange(SCARE_LIGHT_RANGE);
	m_scareLight.SetAngle(angleRad);
	m_scareLight.SetAngle2(angleRad);
	m_scareLight.SetAngle3(angleRad);
	m_scareLight.SetRangeAffectPowParam(SCARE_LIGHT_POW);
	m_scareLight.SetRangeAffectPowParam2(SCARE_LIGHT_POW);
	m_scareLight.SetRangeAffectPowParam3(SCARE_LIGHT_POW);
	m_scareLight.SetAngleAffectPowParam(SCARE_LIGHT_POW);
	m_scareLight.SetAngleAffectPowParam2(SCARE_LIGHT_POW);
	m_scareLight.SetAngleAffectPowParam3(SCARE_LIGHT_POW);
	m_scareLight.Update();

	/** 演出中は、他のUIを見せない */
	HideUI();

	ChangeState(EnState::enState_FadeOut);
	return true;
}

void GameOverDirector::Update()
{
	const float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_stateTimer += deltaTime;


	/** Bボタン長押しでスキップする入力の処理 */
	UpdateSkipInput(deltaTime);

	switch (m_state)
	{
	case EnState::enState_FadeOut:
		/** 完全に暗くなったら、初期位置へ戻す */
		if (m_fade->IsFullyCovered()) { ChangeState(EnState::enState_Reset); }
		break;

	case EnState::enState_Reset:
		if (m_stateTimer >= RESET_TIME) { ChangeState(EnState::enState_FadeIn); }
		break;

	case EnState::enState_FadeIn:
		if (!m_fade->IsBusy()) { ChangeState(EnState::enState_Dark); }
		break;

	case EnState::enState_Dark:
		if (m_stateTimer >= DARK_WAIT_TIME) { ChangeState(EnState::enState_LookAround); }
		break;

	case EnState::enState_LookAround:
		if (UpdateTurn(deltaTime))
		{
			m_lookIndex++;
			if (m_lookIndex >= LOOK_POINT_NUM)
			{
				ChangeState(EnState::enState_BehindSound);
			}
			else
			{
				const LookPoint& p = LOOK_POINTS[m_lookIndex];
				StartTurn(p.yaw, p.pitch, p.time);
			}
		}
		break;

	case EnState::enState_BehindSound:
		if (m_stateTimer >= BEHIND_SOUND_DELAY) { ChangeState(EnState::enState_TurnBehind); }
		break;

	case EnState::enState_TurnBehind:
		if (UpdateTurn(deltaTime)) { ChangeState(EnState::enState_BehindHold); }
		break;

	case EnState::enState_BehindHold:
		if (m_stateTimer >= BEHIND_HOLD_TIME) { ChangeState(EnState::enState_TurnFront); }
		break;

	case EnState::enState_TurnFront:
		if (UpdateTurn(deltaTime)) { ChangeState(EnState::enState_Silence); }
		break;

	case EnState::enState_Silence:
		if (m_stateTimer >= SILENCE_TIME) { ChangeState(EnState::enState_Jumpscare); }
		break;

	case EnState::enState_Jumpscare:
	{
		/** 素早くせり上がって、最後に減速する */
		float t = min(m_stateTimer / FACE_RISE_TIME, 1.0f);
		t = 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
		UpdateFace(t);

		if (m_stateTimer >= JUMPSCARE_TIME) { ChangeState(EnState::enState_Blackout); }
		break;
	}

	case EnState::enState_Blackout:
		if (m_fade->IsFullyCovered())
		{
			/** 真っ暗になってから、顔を消す */
			m_isFaceVisible = false;

			/** スキップ時は、暗くなったらすぐ終わる */
			if (m_isSkipped || m_stateTimer >= BLACKOUT_HOLD_TIME) { ChangeState(EnState::enState_Finished); }
		}
		break;

	case EnState::enState_Finished:
		break;
	}

	if (m_isCameraControlled)
	{
		UpdateCamera();
	}
}

void GameOverDirector::Render(RenderContext& rc)
{
	/** Bボタンの画像を描画する */
	m_bButtonSprite.Draw(rc);

	/** 押している間だけ、ボタンの上に緑のゲージを重ねる */
	if (m_gaugeData.fill > 0.0f)
	{
		m_gaugeSprite.Draw(rc);
	}

	/** 顔モデルを描画する */
	if (m_isFaceVisible)
	{
		m_faceModel.Draw(rc);
	}
}

void GameOverDirector::ChangeState(EnState next)
{
	m_state = next;
	m_stateTimer = 0.0f;

	switch (next)
	{
	case EnState::enState_FadeOut:
		m_fade->StartFadeOut(Vector3(0.0f, 0.0f, 0.0f), FADE_OUT_TIME);
		break;

	case EnState::enState_Reset:
		/** 画面が暗い時に赤いエフェクトを消す */
		if (auto* ui = FindGO<SANRedEffect>("SANRedEffect")) { DeleteGO(ui); }

		/** 初期位置へ戻し、懐中電灯と全てのライトを消す */
		m_player->SetPosition(DIRECTION_POSITION);
		m_player->SetLightOn(false);
		LightObject::SetAllLightsOff(true);

		/** 視点を初期の向きにして、以降は演出がカメラを操作する */
		m_eyePosition = m_player->GetPosition();
		m_eyePosition.y += CAMERA_HEIGHT;
		m_yaw = START_YAW;
		m_pitch = 0.0f;
		m_isCameraControlled = true;
		break;

	case EnState::enState_FadeIn:
		m_fade->StartFadeIn(FADE_IN_TIME);
		break;

	case EnState::enState_LookAround:
		/** 懐中電灯を自動で点けて、見回し始める */
		m_player->SetLightOn(true);
		m_soundManager->PlayingSE(enLightOnOff, false);
		m_lookIndex = 0;
		StartTurn(LOOK_POINTS[0].yaw, LOOK_POINTS[0].pitch, LOOK_POINTS[0].time);
		break;

	case EnState::enState_BehindSound:
		m_soundManager->PlayingSE(enBehindSE, false);
		break;

	case EnState::enState_TurnBehind:
		StartTurn(BEHIND_YAW, BEHIND_PITCH, TURN_BEHIND_TIME);
		break;

	case EnState::enState_TurnFront:
		StartTurn(START_YAW, 0.0f, TURN_FRONT_TIME);
		break;

	case EnState::enState_Jumpscare:
	{
		m_scareSE = m_soundManager->PlayingSE(enScareSE, false);
		m_isFaceVisible = true;
		UpdateFace(0.0f);
		/** カメラの少し後ろから、正面へ向けて点灯する */
		const float yawRad = m_yaw * DEG_TO_RAD;
		const Vector3 flatForward = Vector3(sinf(yawRad), 0.0f, cosf(yawRad));
		m_scareLight.SetPosition(m_eyePosition - flatForward * SCARE_LIGHT_BACK_OFFSET);
		m_scareLight.SetDirection(flatForward);
		m_scareLight.SetColor(SCARE_LIGHT_COLOR);
		m_scareLight.Update();
		break;
	}
	case EnState::enState_Blackout:
		/** 音も画面も、急に切る */
		if (m_scareSE != nullptr) { m_soundManager->StopSE(m_scareSE); }
		m_scareLight.SetColor(g_vec3Zero);
		m_scareLight.Update();
		m_fade->StartFadeOut(Vector3(0.0f, 0.0f, 0.0f), BLACKOUT_FADE_TIME);
		break;

	default:
		break;
	}
}

void GameOverDirector::StartTurn(float yaw, float pitch, float duration)
{
	m_turnFromYaw = m_yaw;
	m_turnToYaw = yaw;
	m_turnFromPitch = m_pitch;
	m_turnToPitch = pitch;
	m_turnTime = 0.0f;
	m_turnDuration = duration;
}

bool GameOverDirector::UpdateTurn(float deltaTime)
{
	m_turnTime = min(m_turnTime + deltaTime, m_turnDuration);

	float t = (m_turnDuration > 0.0f) ? (m_turnTime / m_turnDuration) : 1.0f;

	/** 動き出しと止まりをなめらかにする */
	t = t * t * (3.0f - 2.0f * t);

	m_yaw = m_turnFromYaw + (m_turnToYaw - m_turnFromYaw) * t;
	m_pitch = m_turnFromPitch + (m_turnToPitch - m_turnFromPitch) * t;

	return m_turnTime >= m_turnDuration;
}

void GameOverDirector::UpdateCamera()
{
	const float yawRad = m_yaw * DEG_TO_RAD;
	const float pitchRad = m_pitch * DEG_TO_RAD;

	Vector3 forward;
	forward.x = sinf(yawRad) * cosf(pitchRad);
	forward.y = sinf(pitchRad);
	forward.z = cosf(yawRad) * cosf(pitchRad);
	forward.Normalize();

	m_gameCamera->SetDirectionView(m_eyePosition, m_eyePosition + forward);
}

void GameOverDirector::UpdateFace(float t)
{
	/** カメラの水平な前方 */
	const float yawRad = m_yaw * DEG_TO_RAD;
	const Vector3 flatForward = Vector3(sinf(yawRad) - 0.175f, 0.0f, cosf(yawRad));

	/** 顔を置きたい位置(下から上へせり上がる) */
	Vector3 headPosition = m_eyePosition + flatForward * FACE_DISTANCE;
	headPosition.y = m_eyePosition.y + FACE_START_Y + (FACE_END_Y - FACE_START_Y) * t;

	/** 顔の高さ分だけ下げた位置が、モデルの原点(足元)になる */
	Vector3 modelPosition = headPosition;
	modelPosition.y -= FACE_HEIGHT_IN_MODEL * FACE_SCALE.y;

	Quaternion rotation;
	rotation.SetRotationDegY(m_yaw + FACE_YAW_OFFSET_DEG);

	m_faceModel.SetPosition(modelPosition);
	m_faceModel.SetRotation(rotation);
	m_faceModel.Update();
}

void GameOverDirector::HideUI()
{
	/** 名前は、NewGO したときのものと同じ */
	if (auto* ui = FindGO<SANUI>("SanUI")) { DeleteGO(ui); }
	if (auto* ui = FindGO<KeyUI>("KeyUI")) { DeleteGO(ui); }
	if (auto* ui = FindGO<IntroductionUI>("IntroductionUI")) { DeleteGO(ui); }
}

void GameOverDirector::UpdateSkipInput(float deltaTime)
{
	/** すでにスキップ済み、またはブラックアウト以降は受け付けない */
	if (m_isSkipped ||
		m_state == EnState::enState_Blackout ||
		m_state == EnState::enState_Finished)
	{
		return;
	}

	if (g_pad[0]->IsPress(enButtonB))
	{
		m_skipHoldTimer += deltaTime;
		if (m_skipHoldTimer >= SKIP_HOLD_TIME)
		{
			Skip();
		}
	}
	else
	{
		/** 離したらリセット */
		m_skipHoldTimer = 0.0f;
	}

	/** 長押しの進み具合をゲージへ反映する */
	m_gaugeData.fill = (std::min)(m_skipHoldTimer / SKIP_HOLD_TIME, 1.0f);
}

void GameOverDirector::Skip()
{
	m_isSkipped = true;
	ChangeState(EnState::enState_Blackout);
}
