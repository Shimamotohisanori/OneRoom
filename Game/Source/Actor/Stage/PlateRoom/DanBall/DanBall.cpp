#include "stdafx.h"
#include "DanBall.h"
#include "Source/Actor/Player/Player.h"
#include "Source/Actor/Stage/PlateRoom/Plate/Plate.h"
#include "SAN/SANCalculation.h"
#include "SoundManager/SoundManager.h"
#include "Key/KeyGetDirection/KeyGetDirector.h"
namespace
{
	/** 段ボールモデルのファイルパス */
	const char* DAN_BALL_MODEL_FILE_PATH = "Assets/modelData/DanBall/DanBall.tkm";

	/** 段ボールの初期座標 */
	const Vector3 DAN_BALL_INITIAL_POSITION = Vector3(1200.0f, -65.0f, -500.0f);

	/** 段ボールのスケール */
	const Vector3 DAN_BALL_SCALE = Vector3(2.5f, 2.5f, 2.5f);

	/** 手持ち時のスケール */
	const Vector3 DAN_BALL_HELD_SCALE = Vector3(2.5f, 2.5f, 2.5f);

	/** 案内文字の表示位置(画面中心が原点、下がマイナス) */
	const Vector3 PROMPT_POSITION = Vector3(-100.0f, -100.0f, 0.0f);

	/** エフェクトを出す位置のオフセット(モデルの原点に合わせて調整) */
	const Vector3 EFFECT_OFFSET = Vector3(0.0f, 50.0f, 0.0f);

	/** エフェクトのスケール */
	const Vector3 EFFECT_SCALE = Vector3(7.0f, 7.0f, 7.0f);

	/** 矢印エフェクトをプレートからどれだけ上に出すか */
	const Vector3 ARROW_OFFSET = Vector3(0.0f, 80.0f, 0.0f);

	/** 矢印エフェクトのスケール */
	const Vector3 ARROW_SCALE = Vector3(7.0f, 7.0f, 7.0f);

	/** 演出用のカメラの設定 */
	const KeyGetDirection KEY_GET_DIRECTION = {
		Vector3(800.0f, 30.0f, -390.0f),  // カメラの位置
		Vector3(800.0f, 0.0f, -300.0f),  // 注視点
		Vector3(797.5f, -65.0f, -193.5f),  // 鍵の位置
		2.0f,  // 移動時間
		1.0f   // 停止時間
	};

	/** プレイヤーが段ボールを取得できる距離 */
	const float PICKUP_DISTANCE = 70.0f;

	/** カメラからの前方向オフセット */
	constexpr float HELD_FORWARD_OFFSET = 60.0f;

	/** カメラからの下方向オフセット(マイナスで下) */
	constexpr float HELD_UP_OFFSET = -35.0f;

	/** カメラからの右方向オフセット(中央は0) */
	constexpr float HELD_RIGHT_OFFSET = 0.0f;

	/** プレート上に置いたときの高さオフセット(モデルの原点に合わせて調整) */
	constexpr float PLACED_HEIGHT_OFFSET = 20.0f;

	/** 操作案内フォントのスケール */
	constexpr float PROMPT_FONT_SCALE = 1.5f;

	/** プレートに置いたときのSAN減少量 */
	constexpr float SAN_DECREASE_AMOUNT = 15.0f;
}

DanBall::DanBall()
{
	/** 初期座標 */
	m_position = DAN_BALL_INITIAL_POSITION;
}

DanBall::~DanBall()
{}

bool DanBall::Start()
{

	/** 段ボールモデルの初期化 */
	m_danBallModel.Init(DAN_BALL_MODEL_FILE_PATH);

	/** 段ボールの座標を設定 */
	m_danBallModel.SetPosition(m_position);

	/** 段ボールのスケールを設定 */
	m_danBallModel.SetScale(DAN_BALL_SCALE);

	/** プレイヤーの取得 */
	m_player = FindGO<Player>("Player");

	/** プレートの取得 */
	m_plate = FindGO<Plate>("Plate");

	m_promptFont.SetPosition(PROMPT_POSITION);
	m_promptFont.SetScale(PROMPT_FONT_SCALE);
	m_promptFont.SetColor(Vector4::White);
	return true;
}

void DanBall::Update()
{

	/** SAN計算クラスの取得 */
	if (m_sanCalculation == nullptr)
	{
		m_sanCalculation = FindGO<SANCalculation>("SANCalculation");
	}

	/** 毎フレーム非表示から始めて、条件を満たしたときだけ表示する */
	m_isPromptVisible = false;

	switch (m_state)
	{
	case EnState::enState_Ground:
		/** エフェクトの表示/非表示(距離と壁を見て自動で切り替わる) */
		m_canActionEffect.UpdateVisibility(m_position + EFFECT_OFFSET, m_player->GetPosition(), EFFECT_SCALE);

		if (IsPlayerInRange())
		{
			m_promptFont.SetText(L"箱を拾う");
			m_isPromptVisible = true;

			if (m_player->IsInteractTriggered())
			{
				m_canActionEffect.Hide();
				PickUp();
			}
		}

		m_danBallModel.Update();
		break;

	case EnState::enState_Held:
		UpdateHeld();

		/** プレートに近いときだけ「置く」案内を出す */
		if (m_plate != nullptr)
		{
			m_arrowEffect.Show(m_plate->GetPosition() + ARROW_OFFSET, ARROW_SCALE);

			if (m_plate->IsInPlacementRange(m_player->GetPosition()))
			{
				m_promptFont.SetText(L"箱を置く");
				m_isPromptVisible = true;

				if (m_player->IsInteractTriggered())
				{
					PlaceOnPlate();
				}
			}
		}
		break;

	case EnState::enState_Placed:
		break;
	}
}

void DanBall::Render(RenderContext & renderContext)
{
	/** 段ボールの描画 */
	m_danBallModel.Draw(renderContext);

	/** 操作案内文字の描画 */
	if (m_isPromptVisible)
	{
		m_promptFont.Draw(renderContext);
	}
}

bool DanBall::IsPlayerInRange() const
{
	if (m_player == nullptr) return false;

	Vector3 diff = m_player->GetPosition() - DAN_BALL_INITIAL_POSITION;
	diff.y = 0.0f;  /** 高さは無視 */
	return diff.Length() <= PICKUP_DISTANCE;
}

void DanBall::PickUp()
{
	/** 段ボールを取る音を再生 */
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_catchSE = sound->PlayingSE(enCatchDanBall, false);

	/** プレイヤーが段ボールを持っている状態にする */
	m_state = EnState::enState_Held;

	/** プレイヤーの持っているフラグを立てる */
	m_player->SetIsHoldingDanBall(true);
}

void DanBall::PlaceOnPlate()
{
	/** エフェクトを消す */
	m_arrowEffect.Hide();

	/** 段ボールを置く音を再生 */
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	m_putSE = sound->PlayingSE(enPutDanBall, false);
	
	/** SANを減らす */
	m_sanCalculation->SubtractSANValue(SAN_DECREASE_AMOUNT);

	/** プレートに置く */
	m_state = EnState::enState_Placed;

	/** プレイヤーの持っているフラグを下ろす */
	m_player->SetIsHoldingDanBall(false);

	/** プレートの上に配置 */
	Vector3 pos = m_plate->GetPosition();

	/** プレートの上に置くために高さを調整 */
	pos.y += PLACED_HEIGHT_OFFSET;

	m_danBallModel.SetPosition(pos);
	m_danBallModel.SetRotation(Quaternion::Identity);
	m_danBallModel.SetScale(DAN_BALL_SCALE);
	m_danBallModel.Update();

	/** 鍵取得時の演出をする */
	KeyGetDirector* director = FindGO<KeyGetDirector>("KeyGetDirector");
	if (director)
	{
		director->Play(KEY_GET_DIRECTION);
	}
}

void DanBall::UpdateHeld()
{
	/** カメラの位置と向きを取得 */
	const Vector3 camPos = g_camera3D->GetPosition();
	const Vector3 camForward = g_camera3D->GetForward();
	const Vector3 camRight = g_camera3D->GetRight();
	const Vector3 camUp = g_camera3D->GetUp();

	/** カメラの前・下・右にずらした位置を計算 */
	Vector3 pos = camPos;
	pos += camForward * HELD_FORWARD_OFFSET;
	pos += camUp * HELD_UP_OFFSET;
	pos += camRight * HELD_RIGHT_OFFSET;

	/** カメラの左右の向きに段ボールを合わせる(Y軸回転のみ) */
	Quaternion rot;
	rot.SetRotationY(atan2f(camForward.x, camForward.z));

	m_danBallModel.SetPosition(pos);
	m_danBallModel.SetRotation(rot);
	m_danBallModel.SetScale(DAN_BALL_HELD_SCALE);
	m_danBallModel.Update();
}
