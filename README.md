# OneRoom

<img width="500" height="300" alt="Title_本番用" src="https://github.com/user-attachments/assets/3f16de00-f7d1-4ea8-836d-fea4c7532baf" />

### 河原電子ビジネス専門学校　ゲームクリエイター科(28卒)

### 氏名 : 島本学典(しまもとひさのり：開発全般)

GithubのURL  
https://github.com/Shimamotohisanori/OneRoom

YoutubeのURL  
https://www.youtube.com/@%E5%B3%B6%E6%9C%AC%E5%AD%A6%E5%85%B8  
<!-- プレイ動画を公開したら、動画のURLに差し替える -->

# 目次
<a id="toc"></a>
・ [OneRoom](#oneroom)  
・ [目次](#目次)  
・ [作品概要](#作品概要)  
・ [担当ソースコード](#担当ソースコード)  
・ [操作説明](#操作説明)  
・ [ゲーム説明](#ゲーム説明)  
　・◇[ゲーム詳細](#ゲーム詳細)  
　・◇[SAN値について](#san値について)  
・ [工夫した点](#工夫した点)  
・ [技術アピール](#技術アピール)  

# 作品概要
***タイトル***  
　OneRoom(ワンルーム)  
***制作人数***  
　1人(企画・プログラム・UI・演出など開発全般)  
***制作期間***  
　2026年9月～制作中  
***ゲームジャンル***  
　一人称 脱出ホラーゲーム  
***プレイ人数***  
　1人  
***使用言語***  
　C++ / HLSL  
***使用ツール***  
　・Visual Studio 2026  
　・3ds Max 2026  
　・Adobe Photoshop 2026  
　・Effekseer  
　・Notion  
　・GitHub  
　・Fork  
***開発環境***  
　・学校内製エンジン(K2Engine)  
　・Windows11  

[↑目次に戻る](#toc)  

# 担当ソースコード

### 島本学典

>個人制作のため、**学校内製エンジン(k2Engine / k2EngineLow)以外のゲーム側のコードはすべて自分で実装**しています。

<details>
<summary>ディレクトリツリー(全体)</summary>

```
Game/
├── main.cpp / system/                ゲームの起動処理
├── GameScene/                        シーン管理・ゲームオーバー演出
├── GameCamera/                       一人称カメラ・演出用カメラ
├── Flashlight/                       懐中電灯
├── SAN/                              SAN値システム
├── Key/                              鍵・鍵UI・鍵取得演出
├── Effect/ EffectManager/            インタラクト可能エフェクト
├── Hint/ IntroductionUI/             ヒント・操作説明UI
├── SoundManager/ VolumeAdjustment/   サウンド管理・音量設定
├── GaugeSpriteRender/                円形ゲージ描画
├── Source/Actor/
│   ├── Player/                       プレイヤー
│   └── Stage/
│       ├── LightObject/              天井ライト
│       ├── DarkRoom/                 暗い部屋の謎(キーパッド・紙)
│       ├── HandSetRoom/              受話器の部屋の謎
│       ├── PlateRoom/                プレートの部屋の謎(段ボール・スイッチ)
│       └── Door/                     各部屋のドア・ゴールのドア
└── Assets/shader/
    ├── emissiveLight.fx              蛍光灯の自己発光シェーダー
    └── radialGauge.fx                長押しゲージ用シェーダー
```

</details>

<details>
<summary>ゲーム部分</summary>

## 核心のゲームシステム

・SAN値システム  
プレイヤーがいる場所の明るさに応じてSAN値を増減させる処理、走り続けた時の減少、音による減少を実装。  
SANCalculation.cpp / .h  

・プレイヤー  
プレイヤーの移動(歩き・走り)、入力処理、モデルの管理を実装。  
Player.cpp / .h  
PlayerController.cpp / .h  
PlayerModel.cpp / .h  
Actor.cpp / .h  

・懐中電灯  
一人称カメラに追従する懐中電灯のモデルとスポットライト、ON/OFFのフェード処理を実装。  
Flashlight.cpp / .h  

・鍵システム  
鍵の取得・所持数の管理、鍵UIを実装。  
Key.cpp / .h  
KeyItem.cpp / .h  
KeyUI.cpp / .h  

</details>

<details>
<summary>ステージ & 謎解き</summary>

## ステージ & 謎解き

・天井ライト  
常時点灯・不定期に点滅・モデルのみ、の3種類のライトと、SAN値計算用の明るさ計算を実装。  
LightObject.cpp / .h  

・暗い部屋の謎  
ライトを消すと数字が浮かぶ紙と、数字を入力するキーパッドを実装。  
DarkRoom.cpp / .h  
Paper.cpp / .h  
KeyPad.cpp / .h  

・受話器の部屋の謎  
複数の受話器から正解を探す謎と、手がかりの紙を実装。  
HandSetRoom.cpp / .h  
Phone.cpp / .h  
PhonePaper.cpp / .h  

・プレートの部屋の謎  
段ボールを運んでスイッチ(プレート)を押す謎を実装。  
PlateRoom.cpp / .h  
Plate.cpp / .h  
DanBall.cpp / .h  

・ドア  
ドアの基底クラスと、各部屋・ゴールのドアを実装。  
Door.cpp / .h  
DarkRoomDoor.cpp / .h  
HandSetRoomDoor.cpp / .h  
PlateRoomDoor.cpp / .h  
GoalDoor.cpp / .h  

</details>

<details>
<summary>UI & 演出・カメラ</summary>

## UI & 演出・カメラ

・カメラシステム  
一人称カメラの操作と、外部の演出からカメラを動かすための演出モードを実装。  
GameCamera.cpp / .h  

・鍵取得時のカメラワーク  
謎を解いた時に、カメラが鍵の出現場所へ移動して映す演出を実装。  
KeyGetDirector.cpp / .h  

・ゲームオーバー演出  
SAN値が0になった後の脅かし演出と、Bボタン長押しでのスキップ機能を実装。  
GameOverDirector.cpp / .h  
GaugeSpriteRender.cpp / .h  

・SAN値UI & 演出  
SAN値に応じた文字色の変化、画面の赤み・心臓音、ノイズ演出を実装。  
SANUI.cpp / .h  
SANRedEffect.cpp / .h  
SANWhiteNoise.cpp / .h  

・インタラクト可能エフェクト  
調べられるオブジェクトに近づいた時だけ表示されるエフェクトを実装。  
CanActionEffect.cpp / .h  
ArrowEffect.cpp / .h  
EffectManager.cpp / .h  

・ヒント・操作説明UI  
各部屋の謎のヒントと、画面右下の操作説明を実装。  
Hint.cpp / .h  
IntroductionUI.cpp / .h  

・状態遷移UI  
タイトル、チュートリアル、ポーズ、ロード、ゲームクリア、ゲームオーバー画面、フェードを実装。  
Title.cpp / .h  
Tutorial.cpp / .h  
Pause.cpp / .h  
LoadingScene.cpp / .h  
GameClear.cpp / .h  
GameOver.cpp / .h  
Fade.cpp / .h  
Game.cpp / .h  

</details>

<details>
<summary>シェーダー</summary>

## シェーダー

・自己発光シェーダー  
蛍光灯のモデル自体を光らせ、ライトの点滅と同期させるシェーダーを実装。  
emissiveLight.fx  

・円形ゲージシェーダー  
ボタン長押しの進行度を円形に表示するシェーダーを実装。  
radialGauge.fx  

</details>

<details>
<summary>サウンド</summary>

## サウンド

・サウンド管理  
BGM・SEの再生と管理を実装。  
SoundManager.cpp / .h  

・音量設定  
BGM・SEの音量を調整する設定画面を実装。  
VolumeAdjustment.cpp / .h  

</details>

[↑目次に戻る](#toc)  

# 操作説明
> 📷 **【ここに画像を入れる】操作説明の画像(コントローラーの図など)**  
> 例：`<img width="500" height="300" alt="操作説明" src="images/操作説明.png" />`

| ボタン | 操作 |
| --- | --- |
| 左スティック | 歩く |
| 左スティック + RT | 走る |
| 右スティック | カメラ移動 |
| Aボタン | インタラクト、アクション |
| Bボタン | キャンセル、やめる |
| Yボタン | ライトのON/OFF |
| 十字キー | カーソル操作 |
| セレクトボタン | ポーズ |

[↑目次に戻る](#toc)  

# ゲーム説明

### ◇ゲーム詳細
>このゲームは、暗い部屋に閉じ込められた主人公が、謎を解きながら3つの鍵を集めて脱出する一人称ホラーゲームです。

>頼りになるのは手に持った懐中電灯だけです。  
暗い場所にいるとSAN値(正気度)が下がり、0になるとゲームオーバーになります。

>部屋は3つあり、それぞれの謎を解くと鍵が1つ手に入ります。  
3つの鍵を集めてゴールのドアを開けるとゲームクリアです。

| 部屋 | 謎の内容 |
| --- | --- |
| 暗い部屋 | ライトを消すと紙に数字が浮かぶ → キーパッドに入力する |
| 受話器の部屋 | 複数の受話器の中から、正解の1つを探す |
| プレートの部屋 | 段ボールを運んでスイッチ(プレート)を押す |

> 📷 **【ここに画像を入れる】ゲーム画面全体のスクリーンショット(SAN値100の状態)**  
> 例：`<img width="500" height="300" alt="ゲーム画面" src="images/SAN_Green.png" />`

[↑目次に戻る](#toc)  

### ◇SAN値について
>画面左上の数字がSAN値です。  
SAN値は次のルールで増減します。

・明るい場所にいると**回復**  
・真っ暗な場所に**3秒以上**いると**減少**  
・**3秒以上走り続ける**と、1秒ごとに**減少**  
・物音がすると**15減少**  

>「明るい場所にいたい」けれど「ライトを消さないと解けない謎もある」という、**明るさと暗さの駆け引き**がこのゲームの軸です。

<img width="500" height="300" alt="SAN" src="https://github.com/user-attachments/assets/5b828d80-db2b-417f-a204-71279d97ce4f" />

[↑目次に戻る](#toc)  

# 工夫した点

### ①ゲームオーバー演出をスキップできるようにした
>**理由**  
ホラーゲームの脅かし演出は魅力ですが、何度もゲームオーバーになると「また怖い演出を見なければいけない」ことがリトライのストレスになり、怖がりな人がプレイをやめてしまう原因になると考えたためです。

>**どうしたか**  
演出中に**Bボタンを5秒長押し**するとスキップできるようにしました。  
押している間はボタン画像の上に**緑の円形ゲージ**が溜まっていきます。ゲージは自作シェーダー(radialGauge.fx)で描画しています。

>**どう改善されたか**  
長押し式にしたことで**誤ってスキップしてしまうことが無く**、初めての人は演出を最後まで楽しめ、2回目以降の人はすぐにリトライできるようになりました。

<img width="500" height="300" alt="SkipGameOver" src="https://github.com/user-attachments/assets/f2e8867e-79a0-4ed1-8554-0ae2194e5deb" />

### GameOverDirector.cpp
```c++
/** スキップに必要なBボタンの長押し時間(秒) */
constexpr float SKIP_HOLD_TIME = 5.0f;

/** 押している時間に応じて、ゲージの溜まり具合(0～1)をシェーダーへ渡す */
m_gaugeData.fill = (std::min)(m_skipHoldTimer / SKIP_HOLD_TIME, 1.0f);
```

[↑目次に戻る](#toc)  

### ②SAN値によって文字色・画面の色が変わるようにした
>**理由**  
数字が減っていくだけでは、プレイヤーが画面の隅を見ていないと危険に気づけないためです。

>**どうしたか**  
・SAN値の文字色を**緑(100) → 白(50) → 赤(0)** と滑らかに変化させました。  
・SAN値が60以下になると**画面の縁が赤くなり**、SAN値が低いほど**速く脈打つ**ようにしました。  
・同時に**心臓の音**を鳴らし、SAN値が低いほど再生速度(ピッチ)を上げて、鼓動が速くなるようにしました。

>**どう改善されたか**  
目(色・赤み)と耳(心臓音)の両方で危険を伝えるので、**UIを見ていなくても「明るい所へ行かなきゃ」と気づける**ようになりました。

<img width="500" height="300" alt="SAN_Green" src="https://github.com/user-attachments/assets/fbc25785-27c7-4c09-a75d-827f2a5042c1" /> <img width="500" height="300" alt="SAN_White" src="https://github.com/user-attachments/assets/d9ebc8cf-b173-4a16-ac55-2dabaffe748d" /> <img width="500" height="300" alt="SAN_Red" src="https://github.com/user-attachments/assets/4c7064b0-0e96-435c-a6f1-22eeef5709e2" />

### SANCalculation.cpp
```c++
Vector4 SANCalculation::GetSANColor() const
{
	if (m_sanValue >= 50.0f) {
		/** 100→50: 緑→白 */
		return LerpColor(COLOR_GREEN, COLOR_WHITE, (SAN_VALUE_MAX - m_sanValue) / 50.0f);
	}
	/** 50→0: 白→赤 */
	return LerpColor(COLOR_WHITE, COLOR_RED, (50.0f - m_sanValue) / 50.0f);
}
```

### SANRedEffect.cpp
```c++
/** 低SANのときほど、早く脈打たせる(速さを位相に積算する) */
const float speed = PULSE_SPEED_MIN + (PULSE_SPEED_MAX - PULSE_SPEED_MIN) * rate;
m_pulsePhase += speed * deltaTime;

/** 心臓の速さ(rate)に応じてピッチを変える */
const float pitch = HEART_PITCH_MIN + (HEART_PITCH_MAX - HEART_PITCH_MIN) * rate;
m_heartSound->SetFrequencyRatio(pitch);
```

[↑目次に戻る](#toc)  

### ③インタラクトできるオブジェクトにエフェクトを付けた
>**理由**  
暗い部屋では、どれが調べられる物なのか分からず、プレイヤーが迷ってしまうためです。

>**どうしたか**  
Effekseerで作ったチェックマークのエフェクトを、プレイヤーが**一定距離以内**にいて、かつカメラとの**間に壁が無い**時だけ表示するようにしました。壁があるかどうかは、物理エンジンのレイキャストで判定しています。

>**どう改善されたか**  
壁越しにエフェクトが透けて見える違和感が無くなり、**近づくと自然に気づける誘導**になりました。

<img width="500" height="500" alt="CanActionEffect" src="https://github.com/user-attachments/assets/235fbcc8-da99-4b9b-8282-e2cc92631c02" />

### CanActionEffect.cpp
```c++
void CanActionEffect::UpdateVisibility(const Vector3& effectPos, const Vector3& playerPos, const Vector3& scale)
{
	/** 高さは無視して距離を測る */
	Vector3 diff = playerPos - effectPos;
	diff.y = 0.0f;
	const bool inRange = diff.Length() <= SHOW_DISTANCE;

	/** 範囲内で、カメラとの間に壁がないときだけ表示 */
	if (inRange && !IsBlockedByWall(g_camera3D->GetPosition(), effectPos))
	{
		Show(effectPos, scale);
	}
	else
	{
		Hide();
	}
}
```

[↑目次に戻る](#toc)  

### ④ヒントを付けて謎解きの難易度を調整した
>**理由**  
謎が解けずに詰まってしまうと、ホラーの緊張感よりもイライラの方が大きくなってしまうためです。

>**どうしたか**  
各部屋に入った時に、答えそのものではなく**「考える方向」だけを示す**一言ヒントを表示するようにしました。  
・受話器の部屋：「どれか一つが正解の受話器だ」  
・プレートの部屋：「スイッチを押せる物を探そう…」  
・暗い部屋：「明るさが変わると、何かが変わるかも」  

>**どう改善されたか**  
答えを教えないので**「自分で解けた」という達成感を残しつつ**、詰まってしまうことを減らせました。

<img width="700" height="150" alt="Hint_Plate" src="https://github.com/user-attachments/assets/007842e0-d8d7-4ca7-955e-3e2823dd3ae4" />  
<img width="700" height="150" alt="Hint_Drak" src="https://github.com/user-attachments/assets/7fffa005-c0df-4483-9495-95fe4d290506" />  
<img width="700" height="150" alt="Hint_Phone" src="https://github.com/user-attachments/assets/9d88b637-f75b-4d58-9d3f-6953b816f400" />  

[↑目次に戻る](#toc)  

### ⑤ライトの点滅でホラーらしさを表現した
>**理由**  
一定のリズムで点滅するライトは機械的で、怖さよりも「作られた演出」っぽさが出てしまうためです。

>**どうしたか**  
「安定して点いている時間」と「チカチカする時間」を**毎回乱数で変える**ようにしました。(詳しくは[技術アピール①](#①ライトの点滅処理とライト自体を発光させる処理)で説明しています)

>**どう改善されたか**  
次にいつ消えるか予測できないので、**プレイヤーが常に不安を感じる空間**になりました。

<img width="500" height="300" alt="Light_Flash_2" src="https://github.com/user-attachments/assets/65855582-6fa2-468c-bf5e-5ad0389bd8a8" />

[↑目次に戻る](#toc)  

### ⑥カメラワークで「どこで何が起きたか」を分かりやすくした
>**理由**  
謎を解いた時に鍵が離れた場所に出てくると、プレイヤーには**どこに出たのか分からない**ためです。

>**どうしたか**  
謎を解くと、カメラが自動で鍵の出現場所へ移動し、鍵を映して少し止まり、元の視点へ戻るようにしました。(詳しくは[技術アピール④](#④カメラワークに関する処理)で説明しています)

>**どう改善されたか**  
「謎を解いた → 鍵が出た」という流れがひと目で伝わり、**次にどこへ行けばいいか迷わなくなりました**。

> 📷 **【ここに画像を入れる】鍵取得時のカメラワークのGIF**  
<img width="500" height="300" alt="Camera_Work" src="https://github.com/user-attachments/assets/e7292a09-f154-4d0f-b091-858d301b6c38" />

[↑目次に戻る](#toc)  

# 技術アピール

### ①ライトの点滅処理と、ライト自体を発光させる処理
>**理由**  
エンジンのスポットライトは「床や壁を照らす光」しか出せず、**ライトのモデル自体は光りません**。  
そのため、光が点滅しても蛍光灯の見た目は明るいまま、という違和感がありました。

>**どうしたか**  
・**点滅**：「安定(Stable)」と「チカチカ(Burst)」の2つの状態を持つステートマシンにし、点いている時間・チカチカの回数(3～8回)・1回ごとの明るさを、すべて乱数で決めるようにしました。  
・**発光**：自己発光シェーダー(emissiveLight.fx)を自作しました。ライティングを行わずに、テクスチャの色に発光色を掛けて出力するので、ブルームで自然ににじんで光ります。  
・**同期**：スポットライトとシェーダーに**同じ明るさの値**を渡すことで、光とモデルの点滅をぴったり合わせました。

>**どう改善されたか**  
光とモデルが一緒に点滅するようになり、**「本当に蛍光灯が壊れかけている」リアルさ**が出ました。  
また、ライトの種類(常時点灯 / 点滅 / モデルのみ)をenumで切り替えられるようにしたので、**ステージに配置する時は種類を指定するだけ**で済むようになりました。

> 📷 **【ここに画像を入れる】ライトのモデルが光と一緒に点滅しているGIF(ライトのアップ)**  
> 例：`<img width="500" height="300" alt="Light_Flash_2" src="images/Light_Flash_2.gif" />`  
> 💡 可能であれば「発光シェーダー無し(モデルが光らない)」と「発光シェーダー有り」の**変更前・変更後**を並べると説得力が上がります

### LightObject.cpp
```c++
void LightObject::UpdateFlicker(float deltaTime)
{
	/** 点滅の状態の残り時間を減らす */
	m_timer -= deltaTime;
	if (m_timer > 0.0f) {
		return;
	}

	switch (m_flickerState) {
	case enFlickerState_Stable:
		/** 安定時間が終わった → チカチカ開始 */
		m_flickerState = enFlickerState_Burst;
		m_burstCount = RandomRangeInt(BURST_COUNT_MIN, BURST_COUNT_MAX);
		m_burstOn = false;
		m_intensity = RandomRange(BURST_START_INTENSITY_MIN, BURST_START_INTENSITY_MAX);
		m_timer = RandomRange(BURST_START_TIME_MIN, BURST_START_TIME_MAX);
		break;

	case enFlickerState_Burst:
		m_burstCount--;
		if (m_burstCount <= 0) {
			/** チカチカが終わった → 安定状態に戻す */
			m_flickerState = enFlickerState_Stable;
			m_intensity = INTENSITY_FULL;
			m_timer = RandomRange(m_stableMin, m_stableMax);
		}
		else {
			/** 点灯と消灯を交互に繰り返し、明るさと時間は毎回ランダム */
			m_burstOn = !m_burstOn;
			m_intensity = m_burstOn
				? RandomRange(BURST_ON_INTENSITY_MIN, BURST_ON_INTENSITY_MAX)
				: RandomRange(BURST_OFF_INTENSITY_MIN, BURST_OFF_INTENSITY_MAX);
			m_timer = RandomRange(BURST_TIME_MIN, BURST_TIME_MAX);
		}
		break;
	}
}

void LightObject::UpdateEmissive()
{
	/** 明るさの値を2乗して渡すことで、暗い瞬間はモデルがしっかり消え、チカチカが目立つ */
	const float intensity = s_isAllLightsOff ? 0.0f : powf(m_intensity, EMISSIVE_INTENSITY_POW);
	m_emissiveData.emissiveColor = m_color;
	m_emissiveData.emissiveColor *= intensity * EMISSIVE_POWER;
}
```

### emissiveLight.fx
```hlsl
/** 発光の設定(C++側の構造体と並び・16バイト境界を合わせる) */
cbuffer EmissiveCb : register(b1)
{
    float3 g_emissiveColor;     // 発光色(1.0を超えてよい = HDR)
    float  g_maskThreshold;     // この輝度以上の部分だけ光らせる
    float  g_baseBrightness;    // 光らない部分の明るさ
    float3 g_pad;               // 16バイト境界に合わせるための詰め物
};
```

[↑目次に戻る](#toc)  

### ②一人称視点で、懐中電灯やオブジェクトを視点に追従させる処理
>**理由**  
懐中電灯をカメラに完全に固定すると、視点を動かした時に**「画面に貼り付いた画像」のように見えて不自然**でした。  
また、右手に持ったモデルの位置から光を出すと、光が画面の中央からズレてしまう問題がありました。

>**どうしたか**  
・**手持ちの遅れ**：ライトの向きを、カメラの向きへ毎フレーム少しずつ近づける(Lerp)ことで、少し遅れてついてくるようにしました。  
・**光を中央に集める**：光の出口はモデルの先端、狙う先は**カメラの前方400の位置**にして、右手から出た光が画面の中央に集まるようにしました。  
・**真上・真下対策**：真上や真下を向いた時に外積の計算が崩れる場合は、カメラの右方向を代わりに使い、回転が壊れないようにしました。  
・**ちらつき**：周期の違うsin波を掛け合わせて明るさを±3%だけ揺らし、電球らしさを出しました。

>**どう改善されたか**  
視点を動かすとライトが少し遅れてついてくる**「手に持っている感覚」**が出て、没入感が上がりました。  
モデルと光は同じ「遅れた向き」を基準にしているので、**見た目と光がズレることもありません**。

<img width="500" height="300" alt="FLashLight" src="https://github.com/user-attachments/assets/3e3c2904-d838-41ca-b30d-614e4988e755" />

### Flashlight.cpp
```c++
/** 手持ちの遅れ:前方向ベクトルを丸ごと補間するので、
 *  左右(ヨー)も上下(ピッチ)も同時に追従する */
float t = min(FOLLOW_SPEED * g_gameTime->GetFrameDeltaTime(), 1.0f);
m_smoothedForward.Lerp(t, m_smoothedForward, camForward);
m_smoothedForward.Normalize();

/** 追従した前方向から、右・上ベクトルを作る */
Vector3 right;
right.Cross(Vector3::AxisY, m_smoothedForward);
if (right.Length() < POLE_THRESHOLD) {
	/** ほぼ真上・真下を向いたときは、カメラの右を代わりに使う */
	right = camRight;
}

/** 光の出口はモデル先端 */
m_lightPosition = modelPos + m_smoothedForward * MUZZLE_DISTANCE;

/** 狙いはカメラ前方の注視点 → 右手から出た光が画面中央に収束する */
Vector3 aimPoint = camPos + m_smoothedForward * AIM_DISTANCE;
m_lightDirection = aimPoint - m_lightPosition;
m_lightDirection.Normalize();
```

[↑目次に戻る](#toc)  

### ③SAN値が明るさによって増減する処理
>**理由**  
「暗い場所が怖い」というホラーの感覚を、**ゲームのルールとして体験させたかった**ためです。  
ただ、画面のピクセルから明るさを読み取る方法は処理が重く扱いも難しいため、別の方法を考えました。

>**どうしたか**  
・作られたライトはすべて、static な `std::vector<LightObject*>` に**自動で登録**されるようにしました(コンストラクタで追加、デストラクタで削除)。  
・プレイヤーの位置での明るさを、各ライトの**距離による減衰 × 角度による減衰 × 色の明るさ × 点滅の明るさ**で計算して合計しています。  
・明るさに**2つのしきい値**を設け、「明るい＝回復 / 中間＝変化なし / 暗い＝3秒後から減少」の3段階にしました。

| 問題 | 対策 |
| --- | --- |
| 点滅するライトの下で、回復と減少が細かく切り替わってしまう | 明るさの値を**なめらかにしてから**判定する |
| 見た目の光の範囲ぴったりで判定すると、光の縁に立った時に回復しない | 判定用の角度を見た目の**1.5倍**に広げ、見た目用とパラメータを分けた |
| 暗い所に一瞬入っただけで減るのは理不尽 | **3秒の猶予時間**を設けた |
| 数字が一気に変わると変化が分かりにくい | 表示する数字が、実際の値を**差に応じた速さで追いかける**ようにした |

>**どう改善されたか**  
画面の読み取りを使わず、**CPU側の軽い計算だけで「光の当たり具合」を判定**できるようになりました。  
ライトを追加しても自動で計算対象になるので、**ステージを作り込んでもSAN値側のコードを変更する必要がありません**。

<img width="500" height="300" alt="SAN" src="https://github.com/user-attachments/assets/c3bd63e2-f44e-40b0-8b93-1eaf9881f6a6" />

### LightObject.cpp
```c++
float LightObject::GetBrightnessAt(const Vector3& position) const
{
	/** 色を輝度に変換して、点滅の明るさ倍率を掛ける */
	const float luminance = 0.299f * m_color.x + 0.587f * m_color.y + 0.114f * m_color.z;
	const float baseBrightness = luminance * m_intensity;

	/** 距離による減衰 */
	const float rangeAffect = powf(1.0f - dist / m_range, SAN_RANGE_POW);

	/** 角度による減衰(判定は描画の円錐より広めにとる) */
	const float angleAffect = powf(1.0f - (1.0f - SAN_BRIGHTNESS_EDGE_RATIO) * (angle / spotRad), SAN_ANGLE_POW);

	return baseBrightness * rangeAffect * angleAffect;
}

float LightObject::CalculateBrightnessAt(const Vector3& position)
{
	/** 全ライトの明るさを合計する */
	float sum = 0.0f;
	for (const LightObject* light : s_lights) {
		sum += light->GetBrightnessAt(position);
	}
	return sum;
}
```

### SANCalculation.cpp
```c++
/** 明るさをなめらかにする(点滅ライトで回復/減少が細かく切り替わらないようにする) */
const float t = min(BRIGHTNESS_SMOOTH_SPEED * deltaTime, 1.0f);
m_smoothedBrightness += (rawBrightness - m_smoothedBrightness) * t;

if (m_smoothedBrightness >= LIGHT_BRIGHT_THRESHOLD) {
	/** 明るい場所: 回復 */
	m_darkTimer = 0.0f;
	m_sanValue += LIGHT_RECOVER_PER_SEC * deltaTime;
}
else if (m_smoothedBrightness <= LIGHT_DARK_THRESHOLD) {
	/** 暗い場所: 猶予時間を過ぎてから減少 */
	m_darkTimer += deltaTime;
	if (m_darkTimer >= DARK_GRACE_TIME) {
		m_sanValue -= DARK_DAMAGE_PER_SEC * deltaTime;
	}
}
else {
	/** 中間の明るさ: 変化なし */
	m_darkTimer = 0.0f;
}
```

[↑目次に戻る](#toc)  

### ④カメラワークに関する処理
>**理由**  
鍵取得の演出とゲームオーバーの演出が、それぞれ直接カメラを動かすと、**通常の一人称操作とカメラの取り合いになり、バグの原因になる**ためです。

>**どうしたか**  
・GameCameraに**演出モード**を用意し、演出中は `SetDirectionView(位置, 注視点)` で外からカメラを指定し、終わったら `EndDirection()` で通常の操作に戻すようにしました。カメラを動かす**入口を1つにまとめています**。  
・**鍵取得演出**：「移動 → 止まる → 戻る」をフェーズで管理し、最初と最後がゆっくりになる補間(smoothstep)でなめらかに動かしています。  
・**ゲームオーバー演出**：「暗転 → 見回す → 背後で物音 → 振り返る → 何もいない → 前を向く → 静寂 → 脅かし」を**13個の状態を持つステートマシン**で作り、「間(ま)」の長さを秒数で細かく調整できるようにしました。

>**どう改善されたか**  
カメラを動かす処理がGameCameraの入口にまとまったので、**新しい演出を追加しても通常の操作を壊さない**設計になりました。  
また、状態ごとに処理を分けたことで、「振り返るまでの間をもう0.5秒長く」といった**演出の調整がしやすく**なりました。

> 📷 **【ここに画像を入れる】ゲームオーバー演出のGIF(見回す → 振り返る の部分)**  
> 例：`<img width="500" height="300" alt="GameOverDirection" src="images/GameOverDirection.gif" />`  
> ※脅かしの顔が映る部分は、見る人への配慮として入れないか、ぼかしを入れるのがおすすめです

### GameCamera.h
```c++
/** 演出用: 指定した位置と注視点にカメラを置く(演出中は毎フレーム呼ぶ) */
void SetDirectionView(const Vector3& pos, const Vector3& target);

/** 演出を終えて、通常のカメラに戻す */
void EndDirection() { m_isDirection = false; }
```

### KeyGetDirector.cpp
```c++
Vector3 KeyGetDirector::Blend(const Vector3& a, const Vector3& b, float t)
{
	/** 最初と最後がゆっくりになる補間 */
	t = t * t * (3.0f - 2.0f * t);
	return a + (b - a) * t;
}
```

### GameOverDirector.h
```c++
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
```

[↑目次に戻る](#toc)  
