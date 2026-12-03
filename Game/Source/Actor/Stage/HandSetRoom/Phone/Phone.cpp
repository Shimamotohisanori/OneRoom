#include "stdafx.h"
#include "Phone.h"
#include "Source/Actor/Player/Player.h"
#include "SoundManager/SoundManager.h"

/** これを使いKeyButtonの構造体を利用する */
#include "Source/Actor/Stage/Darkroom/KeyPad/KeyPad.h"

#include "SAN/SANCalculation.h"
#include "Key/KeyGetDirection/KeyGetDirector.h"
namespace
{
	/** 電話のモデルのファイルパス */
	const char* PHONE_MODEL_FILE_PATH = "Assets/modelData/Phone/Phone.tkm";

	/** 電話のカーソル画像のファイルパス */
	const char* PHONE_CURSOR_FILE_PATH = "Assets/sprite/Black/Cursor.dds";

	/** 電話本体の画像のファイルパス */
	const char* PHONE_SPRITE_FILE_PATH = "Assets/sprite/Phone/Phone.dds";

	/** 正解の四桁 */
	const std::wstring CORRECT_CODE = L"45967309201";

	/** 電話本体の画像の縦幅 */
	constexpr float PHONE_SPRITE_HEIGHT = 800.0f;

	/** 電話本体の画像の横幅 */
	constexpr float PHONE_SPRITE_WIDTH = 800.0f;

	/** 電話のカーソル画像の縦幅 */
	constexpr float PHONE_CURSOR_HEIGHT = 80.0f;

	/** 電話のカーソル画像の横幅 */
	constexpr float PHONE_CURSOR_WIDTH = 80.0f;

	/** 操作案内文字のスケール */
	constexpr float PROMPT_FONT_SCALE = 1.5f;

	/** 入力した数字のスケール */
	constexpr float INPUT_FONT_SCALE = 1.3f;

	/** インタラクトできる距離 */
	constexpr float INTERACT_DISTANCE = 70.0f;

	/** 電話モデルの大きさ */
	const Vector3 PHONE_MODEL_SCALE = Vector3(0.3f, 0.3f, 0.3f);

	/** 案内文字の位置 */
	const Vector3 PROMPT_POSITION = Vector3(-150.0f, -100.0f, 0.0f);
	
	/** 入力数字の位置 */
	const Vector3 DIGITS_POSITION = Vector3(-20.0f, 290.0f, 0.0f);

	/** オンフックボタン選択時のカーソルの倍率(横, 縦, 奥) */
	const Vector3 ON_HOOK_CURSOR_SCALE = Vector3(1.5f, 0.9f, 1.0f);
	
	/** エフェクトのスケール */
	const Vector3 EFFECT_SCALE = Vector3(7.0f, 7.0f, 7.0f);

	/** エフェクトを出す位置のオフセット(モデルの原点に合わせて調整) */
	const Vector3 EFFECT_OFFSET = Vector3(0.0f, 20.0f, 0.0f);

	/** 演出用のカメラの設定 */
	const KeyGetDirection KEY_GET_DIRECTION = {
		Vector3(1190.0f, 30.0f, 800.0f),  // カメラの位置
		Vector3(1200.0f, 0.0f, 820.0f),  // 注視点
		Vector3(1200.0f, -65.0f, 820.0f),  // 鍵の位置
		2.0f,  // 移動時間
		1.0f   // 停止時間
	};

	/** カーソルの色(半透明) */
	const Vector4 CURSOR_COLOR = Vector4(1.0f, 1.0f, 1.0f, 0.5f);

	/** 入力できる最大桁数 */
	constexpr int MAX_DIGITS = 11;

	constexpr int NONE = -1;
	constexpr int KEY_COUNT = 13;

	/** オンフックボタンの番号 */
	constexpr int ON_HOOK_INDEX = 12;

	/** カーソルの明滅の速さ */
	constexpr float CURSOR_BLINK_SPEED = 6.0f;

	/** 不正解の番号を打った時に減るSAN値 */
	constexpr int WRONG_CODE_DAMAGE = 20;

	/** 入力数字の右端のX座標(この位置に最後の数字が揃う) */
	constexpr float DIGITS_RIGHT_X = 265.0f;

	/** 入力数字のY座標 */
	constexpr float DIGITS_Y = 275.0f;

	/** 数字1桁分の横幅(スケール1.0のとき) */
	constexpr float DIGIT_WIDTH = 17.0f;

	/** 最後の数字を押してから発信するまでの時間(秒) */
	constexpr float DIAL_DELAY = 0.8f;

	/** ボタン配置(キーパッドと同じ。画像に合わせて調整してください) */
	const KeyButton KEY_BUTTONS[KEY_COUNT] =
	{
		//  種類                 数字  　座標(x, y)        上    下    左    右
		{ EnKeyButtonType::Number, 1, {  60.0f,  100.0f}, NONE,    3, NONE,    1 },  // [0]
		{ EnKeyButtonType::Number, 2, {  153.0f, 100.0f}, NONE,    4,    0,    2 },  // [1]
		{ EnKeyButtonType::Number, 3, {  245.0f, 100.0f}, NONE,    5,    1, NONE },  // [2]
		{ EnKeyButtonType::Number, 4, {  60.0f,  25.0f},    0,    6, NONE,    4 },  // [3]
		{ EnKeyButtonType::Number, 5, {  153.0f, 25.0f},    1,    7,    3,    5 },  // [4]
		{ EnKeyButtonType::Number, 6, {  245.0f, 25.0f},    2,    8,    4, NONE },  // [5]
		{ EnKeyButtonType::Number, 7, {  60.0f,  -52.0f},    3,    9, NONE,    7 },  // [6]
		{ EnKeyButtonType::Number, 8, {  153.0f,  -52.0f},    4,   10,    6,    8 },  // [7]
		{ EnKeyButtonType::Number, 9, {  245.0f,  -52.0f},    5,   11,    7, NONE },  // [8]
		{ EnKeyButtonType::Symbol, 0, {  60.0f, -127.0f},    6,    12,   12,   10 },  // [9]  *
		{ EnKeyButtonType::Number, 0, {  153.0f, -127.0f},    7, NONE,    9,   11 },  // [10] 0
		{ EnKeyButtonType::Symbol, 0, {  245.0f, -127.0f},    8, NONE,   10, NONE },  // [11] #
		{ EnKeyButtonType::Symbol, 0, {  43.0f, -203.0f}, 9, NONE, NONE,   9 },  // [12] OnHook
	};
}

Phone::Phone()
{}

Phone::~Phone()
{
	/** 開いたまま破棄されてもプレイヤーが動けなくならないようにする */
	if (m_isPhoneOpen && m_player != nullptr)
	{
		m_player->SetInputEnabled(true);
	}

	StopTransmissionSE();
}

bool Phone::Start()
{
	/** 電話の初期化 */
	m_phoneModel.Init(PHONE_MODEL_FILE_PATH);
	m_phoneModel.SetPosition(m_position);
	m_phoneModel.SetScale(PHONE_MODEL_SCALE);

	/** Y軸(左右の向き)だけ回転させる */
	Quaternion rot;
	rot.SetRotationDeg(Vector3::AxisY, m_rotation.y);
	m_phoneModel.SetRotation(rot);

	/** カーソルの初期化 */
	m_phoneCursor.Init(PHONE_CURSOR_FILE_PATH, PHONE_CURSOR_WIDTH, PHONE_CURSOR_HEIGHT);

	/** 受話器の初期化 */
	m_phoneSprite.Init(PHONE_SPRITE_FILE_PATH, PHONE_SPRITE_WIDTH, PHONE_SPRITE_HEIGHT);

	/** プレイヤーの取得 */
	m_player = FindGO<Player>("Player");

	/** フォントの初期化 */
	m_promptFont.SetPosition(PROMPT_POSITION);
	m_promptFont.SetScale(PROMPT_FONT_SCALE);
	m_promptFont.SetColor(Vector4::White);

	/** 入力した数字を表示するフォントの初期化 */
	m_inputFont.SetPosition(DIGITS_POSITION);
	m_inputFont.SetScale(INPUT_FONT_SCALE);
	m_inputFont.SetColor(Vector4::White);
	return true;
}

void Phone::Update()
{
	/** 受話器を開いているときの処理 */
	if (m_isPhoneOpen)
	{
		/** キャンセルボタンを押したとき */
		if (m_player->IsCancelTriggered())
		{
			/** 受話器を閉じる */
			Close();
			return;
		}

		/** 発信待ち中は操作を受け付けない */
		if (m_isDialing)
		{
			m_dialTimer += g_gameTime->GetFrameDeltaTime();
			if (m_dialTimer >= DIAL_DELAY)
			{
				m_isDialing = false;
				CheckCode();
			}
			return;
		}

		/** カーソルの移動 */
		UpdateSelection();

		/** Aボタンを押したとき */
		if (m_player->IsInteractTriggered())
		{
			/** 選択したボタンを押す */
			PressSelectedKey();
		}

		/** 選択中のボタンにカーソルを合わせる */
		const KeyButton& selected = KEY_BUTTONS[m_selectedIndex];
		m_phoneCursor.SetPosition(Vector3(selected.position.x, selected.position.y, 0.0f));

		/** オンフックボタンを選んでいるときだけカーソルの大きさを変える */
			if (m_selectedIndex == ON_HOOK_INDEX)
			{
				m_phoneCursor.SetScale(ON_HOOK_CURSOR_SCALE);
			}
			else
			{
				m_phoneCursor.SetScale(Vector3::One);
			}

		m_cursorBlinkTimer += g_gameTime->GetFrameDeltaTime();
		m_phoneCursor.Update();
		m_phoneSprite.Update();
		m_phoneModel.Update();
		return;
	}

	/** 受話器を開いていないときの処理 */
	m_isPromptVisible = false;

	/** エフェクトの表示/非表示(距離と壁を見て自動で切り替わる) */
	m_canActionEffect.UpdateVisibility(m_position + EFFECT_OFFSET, m_player->GetPosition(), EFFECT_SCALE);

	/** プレイヤーがインタラクトの範囲内にいるとき */
	if (IsPlayerInRange())
	{
		/** 操作案内文字を表示する */
		m_promptFont.SetText(L"電話を使う");
		m_isPromptVisible = true;

		/** Aボタンを押したとき */
		if (m_player->IsInteractTriggered())
		{
			/** 受話器を取る */
			Interact();
		}
	}
	m_phoneModel.Update();
}

void Phone::Render(RenderContext & rc)
{
	/** 電話のモデルを描画 */
	m_phoneModel.Draw(rc);

	/** 受話器を開いているときの描画 */
	if (m_isPhoneOpen)
	{
		m_phoneSprite.Draw(rc);
		m_inputFont.Draw(rc);
		
		/** 回線が未接続の間はカーソルを明滅させて、オンフックボタンを押すよう促す */
		Vector4 cursorColor = CURSOR_COLOR;
		if (!m_isLineConnected)
		{
			cursorColor.w = 0.5f + 0.4f * sinf(m_cursorBlinkTimer * CURSOR_BLINK_SPEED);
		}
		
		m_phoneCursor.SetMulColor(cursorColor);
		m_phoneCursor.Draw(rc);
		return;
	}

	/** 受話器を開いていないときの描画 */
	if (m_isPromptVisible)
	{
		m_promptFont.Draw(rc);
	}
}

float Phone::CalculateDistanceToPlayer(const Vector3& playerPosition) const
{
	/** プレイヤーの位置と電話の位置の差を計算 */
	Vector3 diff = playerPosition - m_position;
	diff.y = 0.0f;
	return diff.Length();
}

bool Phone::IsPlayerInRange() const
{
	/** プレイヤーが存在しない場合は範囲外とする */
	if (m_player == nullptr) return false;
	return CalculateDistanceToPlayer(m_player->GetPosition()) <= INTERACT_DISTANCE;
}

void Phone::Interact()
{
	/** 発信待ちフラグを折る */
	m_isDialing = false;

	/** 回線は未接続から始める */
	m_isLineConnected = false;
	m_cursorBlinkTimer = 0.0f;

	/** 最初はオンフックボタンを選んでおく */
	m_selectedIndex = ON_HOOK_INDEX;

	/** 受話器を開いている間はエフェクトを消す */
	m_canActionEffect.Hide();

	/** 受話器を開く */
	m_isPhoneOpen = true;

	/** 操作案内文字を非表示にする */
	m_isPromptVisible = false;

	/** プレイヤーの入力を無効化する */
	m_player->SetInputEnabled(false);
}

void Phone::Close()
{
	/** 発信待ちフラグを折る */
	m_isDialing = false;

	StopTransmissionSE();

	/** 回線を切る */
	m_isLineConnected = false;

	/** 受話器を閉じる */
	m_isPhoneOpen = false;

	/** プレイヤーの入力を有効化する */
	m_player->SetInputEnabled(true);
	
	/** 入力をリセットする */
	ResetInput();
}

void Phone::UpdateSelection()
{
	/** 現在選択しているボタンの情報を取得 */
	const KeyButton& now = KEY_BUTTONS[m_selectedIndex];
	int next = NONE;

	/** ゲームパッドの入力に応じてカーソルを移動 */
	if (g_pad[0]->IsTrigger(enButtonUp))         next = now.up;
	else if (g_pad[0]->IsTrigger(enButtonDown))  next = now.down;
	else if (g_pad[0]->IsTrigger(enButtonLeft))  next = now.left;
	else if (g_pad[0]->IsTrigger(enButtonRight)) next = now.right;

	/** 移動先が存在する場合は選択中のボタンを更新 */
	if (next != NONE)
	{
		m_selectedIndex = next;
	}
}

void Phone::PressSelectedKey()
{
	/** オンフックボタンは回線の状態に関係なく押せる */
	if (m_selectedIndex == ON_HOOK_INDEX)
	{
		PressOnHook();
		return;
	}

	/** 回線がつながっていない間は、他のボタンは反応しない */
	if (!m_isLineConnected) return;

	/** 現在選択しているボタンの情報を取得 */
	const KeyButton& key = KEY_BUTTONS[m_selectedIndex];

	SoundManager* sound = FindGO<SoundManager>("soundManager");

	/** ボタンの種類に応じて処理を分岐 */
	if (key.type == EnKeyButtonType::Number)
	{
		/** 最初のボタンを押したら送信音を止める */
		StopTransmissionSE();

		/** 押した数字に対応するSEを再生 */
		/** 9→0の順番で並んでいるから既に登録されている音 + (9 - key.number)をする */
		SoundSE phoneSE = static_cast<SoundSE>(enPhone_9_SE + (9 - key.number));
		sound->PlayingSE(phoneSE,false);

		/** 数字ボタンが押された場合は入力した数字を追加 */
		InputDigit(key.number);
	}
	/** Symbol(* や #)は何もしない */
}

void Phone::InputDigit(int digit)
{
	/** 入力できる最大桁数を超えている場合は何もしない */
	if (m_inputText.size() >= MAX_DIGITS) return;

	m_inputText += static_cast<wchar_t>(L'0' + digit);

	/** 右端が動かないように、桁数に応じて左端の位置をずらす */
	const float width = m_inputText.size() * DIGIT_WIDTH * INPUT_FONT_SCALE;
	m_inputFont.SetPosition(Vector3(DIGITS_RIGHT_X - width, DIGITS_Y, 0.0f));

	/** 表示用フォントに反映する */
	m_inputFont.SetText(m_inputText.c_str());

	/** 桁数がそろったら自動発信の待機に入る */
	if (m_inputText.size() >= MAX_DIGITS)
	{
		m_isDialing = true;
		m_dialTimer = 0.0f;
	}
}

void Phone::CheckCode()
{
	/** すでに鍵を渡している場合は、閉じるだけ */
	if (m_isUnlock) { Close(); return; }

	if (m_isCorrectPhone && m_inputText == CORRECT_CODE)
	{
		m_isUnlock = true;
		Close();

		/** 鍵取得演出を開始する */
		KeyGetDirector* keyGetDirector = FindGO<KeyGetDirector>("KeyGetDirector");
		if (keyGetDirector)
		{
			keyGetDirector->Play(KEY_GET_DIRECTION);
		}
		return;
	}

	/** 不正解:着信音とSAN値の減少 */
	SoundManager* sound = FindGO<SoundManager>("soundManager");
	sound->PlayingSE(enRingtoneSE, false);

	SANCalculation* san = FindGO<SANCalculation>("SANCalculation");
	if (san != nullptr)
	{
		san->SubtractSANValue(WRONG_CODE_DAMAGE);
	}

	Close();
}

void Phone::ResetInput()
{
	/** 入力した数字をリセットする */
	m_inputText.clear();

	/** 入力表示をリセットする */
	m_inputFont.SetText(L"");
}

void Phone::PressOnHook()
{
	SoundManager* sound = FindGO<SoundManager>("soundManager");

	if (!m_isLineConnected)
	{
		/** 回線をつなぐ */
		m_isLineConnected = true;
		
		/** 長い音なので止められるようにする */
		StopTransmissionSE();
		/** 送信音を鳴らす */
		m_transmissionSE = sound->PlayingSE(enTransmissionSE, false);
	}
	else
	{
		/** 回線を切る。入力途中の数字も消す */
		m_isLineConnected = false;
		ResetInput();
		
		/** 送信音を止めてから切断音を鳴らす */
		StopTransmissionSE();

		/** 切断の音を鳴らす */
		sound->PlayingSE(enCuttingSE, false);
	}
}

void Phone::StopTransmissionSE()
{
	if (m_transmissionSE == nullptr) return;

	SoundManager* sound = FindGO<SoundManager>("soundManager");
	if (sound != nullptr)
	{
		sound->StopSE(m_transmissionSE);
	}
	m_transmissionSE = nullptr;
}