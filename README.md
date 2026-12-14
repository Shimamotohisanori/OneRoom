<link rel="stylesheet" href="style.css">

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
><img width="500" height="300" alt="操作説明" src="https://github.com/user-attachments/assets/f953850b-7888-4506-b327-7b26c713ae11" />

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

><img width="500" height="300" alt="MAXSAN" src="https://github.com/user-attachments/assets/64547006-7900-451f-a371-8dfe83e90cab" />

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

### スキップの流れ
```mermaid
flowchart LR
    A["ゲームオーバー演出 開始"] --> B{"Bボタンを<br/>押している？"}
    B -- "押している" --> C["緑のゲージが溜まる<br/>(5秒で満タン)"]
    B -- "離した" --> D["ゲージが0に戻る<br/>演出はそのまま続く"]
    C -- "5秒押し続けた" --> E["演出をスキップ<br/>→ ゲームオーバー画面へ"]
    D --> B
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

### SAN値と演出の対応
```mermaid
flowchart LR
    S100["SAN 100<br/>文字：緑"] --> S60["SAN 60<br/>文字：薄い緑"] --> S50["SAN 50<br/>文字：白"] --> S0["SAN 0<br/>文字：赤"]
    style S100 fill:#2ecc40,color:#000
    style S60 fill:#9be7a0,color:#000
    style S50 fill:#ffffff,color:#000
    style S0 fill:#ff3333,color:#fff
```

| SAN値 | 文字の色 | 画面の赤み | 心臓の音 |
| :---: | :---: | :---: | :---: |
| 100 ～ 61 | 緑 → 白に近づく | なし | なし |
| 60 ～ 51 | 白に近い緑 | 出始める | 鳴り始める |
| 50 ～ 1 | 白 → 赤に近づく | 低いほど**濃く・速く脈打つ** | 低いほど**速い鼓動** |
| 0 | 赤 | 最大 | 最速 → ゲームオーバー |

[↑目次に戻る](#toc)  

### ③インタラクトできるオブジェクトにエフェクトを付けた
>**理由**  
暗い部屋では、どれが調べられる物なのか分からず、プレイヤーが迷ってしまうためです。

>**どうしたか**  
Effekseerで作ったチェックマークのエフェクトを、プレイヤーが**一定距離以内**にいて、かつカメラとの**間に壁が無い**時だけ表示するようにしました。壁があるかどうかは、物理エンジンのレイキャストで判定しています。

>**どう改善されたか**  
壁越しにエフェクトが透けて見える違和感が無くなり、**近づくと自然に気づける誘導**になりました。

<img width="500" height="500" alt="CanActionEffect" src="https://github.com/user-attachments/assets/235fbcc8-da99-4b9b-8282-e2cc92631c02" />

### エフェクトを表示するかどうかの判定(毎フレーム)
```mermaid
flowchart LR
    A["プレイヤーとオブジェクトの<br/>距離を測る"] --> B{"一定距離<br/>以内？"}
    B -- "いいえ" --> H["表示しない"]
    B -- "はい" --> C{"カメラからオブジェクトへ<br/>レイを飛ばす<br/>途中に壁がある？"}
    C -- "ある" --> H
    C -- "ない" --> S["エフェクトを表示"]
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

> <img width="500" height="300" alt="Light_Flash_2" src="https://github.com/user-attachments/assets/3141a563-8a97-4f1a-96ac-e1b00cf9b5ce" />

### 点滅の仕組み(ステートマシン)
```mermaid
stateDiagram-v2
    direction LR
    Stable: 安定して点灯<br/>(1.5～6秒 ランダム)
    Burst: チカチカ<br/>(3～8回 ランダム)
    Stable --> Burst: 時間切れ
    Burst --> Burst: 点灯⇔消灯を反転<br/>明るさ・時間は毎回ランダム
    Burst --> Stable: 回数を使い切った
```

### 光とモデルの点滅を同期させる仕組み
```mermaid
flowchart LR
    I["明るさの値<br/>(0.0 ～ 1.0)<br/>※1つだけ持つ"] --> L["スポットライト<br/>床や壁を照らす光"]
    I -- "2乗して暗い瞬間を強調" --> E["発光シェーダー<br/>蛍光灯モデル自体の光"]
```

>明るさの値を1つだけ持ち、それを**光とモデルの両方に渡す**ことで、ズレずに同時に点滅します。  
>C++とシェーダーの間でデータを受け渡すため、定数バッファの並びと**16バイト境界**を両方で合わせています。

### LightObject.h(ライトの種類)
```c++
/// ライトの挙動の種類
enum EnLightType
{
	enLightType_AlwaysOn,	// 常時点灯
	enLightType_Flicker,	// 不定期に点滅
	enLightType_ModelOnly,	// モデルのみ(光は出ない)
};
```

### LightObject.cpp(点滅の更新)
```c++
void LightObject::UpdateFlicker(float deltaTime)
{
	/** 状態の残り時間を減らし、まだ残っていれば何もしない */
	m_timer -= deltaTime;
	if (m_timer > 0.0f) {
		return;
	}

	switch (m_flickerState) {
	case enFlickerState_Stable:
		/** 安定時間が終わった → チカチカ開始(最初は消灯から) */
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
			/** 点灯と消灯を反転。明るさと時間は毎回ランダム */
			m_burstOn = !m_burstOn;
			m_intensity = m_burstOn
				? RandomRange(BURST_ON_INTENSITY_MIN, BURST_ON_INTENSITY_MAX)
				: RandomRange(BURST_OFF_INTENSITY_MIN, BURST_OFF_INTENSITY_MAX);
			m_timer = RandomRange(BURST_TIME_MIN, BURST_TIME_MAX);
		}
		break;
	}
}
```

### LightObject.cpp(モデルの発光へ反映)
```c++
void LightObject::UpdateEmissive()
{
	/** 発光色 = ライトの色 × 明るさ倍率(2乗でカーブ補正) × 発光の強さ
	 *  消灯時はカーブでほぼ真っ暗になるので、モデルも点滅して見える */
	const float intensity = s_isAllLightsOff ? 0.0f : powf(m_intensity, EMISSIVE_INTENSITY_POW);
	m_emissiveData.emissiveColor = m_color;
	m_emissiveData.emissiveColor *= intensity * EMISSIVE_POWER;
	m_emissiveData.maskThreshold = EMISSIVE_MASK_THRESHOLD;
	m_emissiveData.baseBrightness = EMISSIVE_BASE_BRIGHTNESS;
}
```

### emissiveLight.fx(ピクセルシェーダー)
```hlsl
float4 PSMain(SPSIn psIn) : SV_Target0
{
    float4 albedo = g_albedo.Sample(g_sampler, psIn.uv);

    /** 光らせる部分のマスク。しきい値が0以下ならモデル全体を光らせる */
    float mask = 1.0f;
    if (g_maskThreshold > 0.0f) {
        float luminance = dot(albedo.rgb, LUMINANCE_WEIGHT);
        mask = smoothstep(g_maskThreshold - MASK_SOFTNESS, g_maskThreshold + MASK_SOFTNESS, luminance);
    }

    /** ライティングなし:アルベド × (土台の明るさ + 発光色 × マスク) */
    float3 color = albedo.rgb * (g_baseBrightness + g_emissiveColor * mask);
    return float4(color, albedo.a);
}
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

### 光を画面中央に集める仕組み(上から見た図)
```
                    ● 注視点(カメラの前方400)
                   ╱│
                  ╱ │
           光の向き  │ カメラの正面
                ╱   │
               ╱    │
    懐中電灯 ■      │
    (右手の位置)     │
                    ◎ カメラ(プレイヤーの目)
```
>光をそのまま「カメラの正面と同じ向き」に出すと、右手の位置からまっすぐ進むので**画面の右側**を照らしてしまいます。  
>そこで、光の向きを**「懐中電灯の先端 → 注視点」**にすることで、画面の中央を照らすようにしました。

>ベクトルの計算が中心で文章だけでは伝わりにくいため、ここはプログラムも載せています。

### Flashlight.cpp
```c++
void Flashlight::UpdateTransform()
{
	/* ...(中略:カメラの位置・向きを取得)... */

	/** 手持ちの遅れ:前方向ベクトルを丸ごと補間するので、
	 *  左右(ヨー)も上下(ピッチ)も同時に追従する */
	float t = min(FOLLOW_SPEED * g_gameTime->GetFrameDeltaTime(), 1.0f);
	m_smoothedForward.Lerp(t, m_smoothedForward, camForward);
	m_smoothedForward.Normalize();

	/** 追従した前方向から、右ベクトルを作る */
	Vector3 right;
	right.Cross(Vector3::AxisY, m_smoothedForward);
	if (right.Length() < POLE_THRESHOLD) {
		/** ほぼ真上・真下を向いたときは、カメラの右を代わりに使う */
		right = camRight;
	}
	right.Normalize();

	/* ...(中略:右・上・前ベクトルからモデルの回転を作り、モデルへ反映)... */

	/** 光の出口はモデル先端 */
	m_lightPosition = modelPos + m_smoothedForward * MUZZLE_DISTANCE;

	/** 狙いは追従した前方向の先 → 右手から出た光が画面中央に収束する */
	Vector3 aimPoint = camPos + m_smoothedForward * AIM_DISTANCE;
	m_lightDirection = aimPoint - m_lightPosition;
	m_lightDirection.Normalize();
}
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

### 明るさを計算する流れ
```mermaid
flowchart LR
    subgraph 登録
        L1["ライトA"] & L2["ライトB"] & L3["ライトC"] -- "生成時に自動登録" --> V[("全ライトの<br/>リスト")]
    end
    V --> C["プレイヤー位置での<br/>明るさを1つずつ計算"]
    C --> S["合計した明るさ"]
    S --> J{"明るさは？"}
    J -- "明るい" --> R["SAN値 回復"]
    J -- "中間" --> N["変化なし"]
    J -- "暗い" --> T["3秒経ったら<br/>SAN値 減少"]
```

>1つのライトの明るさの計算は、距離・角度による減衰を組み合わせていて図だけでは伝わりにくいため、プログラムも載せています。

### LightObject.cpp(ライトの自動登録)
```c++
LightObject::LightObject()
{
	/** SAN値計算のために、全ライトのリストへ登録する */
	s_lights.push_back(this);
}

LightObject::~LightObject()
{
	/** リストから外す */
	s_lights.erase(std::remove(s_lights.begin(), s_lights.end(), this), s_lights.end());
	/* ...(中略:スポットライトの色を消す)... */
}
```

### LightObject.cpp(明るさの計算)
```c++
float LightObject::GetBrightnessAt(const Vector3& position) const
{
	/* ...(中略:ライトが無効・範囲外のときは 0 を返す)... */

	/** 色を輝度に変換して、点滅の明るさ倍率を掛ける */
	const float luminance = 0.299f * m_color.x + 0.587f * m_color.y + 0.114f * m_color.z;
	const float baseBrightness = luminance * m_intensity;

	Vector3 toPos = position - m_position;
	const float dist = toPos.Length();

	/** 距離による減衰。遠いほど暗くなる */
	const float rangeAffect = powf(1.0f - dist / m_range, SAN_RANGE_POW);

	/** ライトの向きと、ライト→プレイヤーの向きの角度を求める */
	toPos.Normalize();
	const float cosA = max(-1.0f, min(1.0f, m_direction.Dot(toPos)));
	const float angle = acosf(cosA);

	/** 判定の円錐は、描画より広め(1.5倍)にとる */
	const float spotRad = min(
		Math::DegToRad(max(m_angle, MIN_SPOT_ANGLE_DEG)) * SAN_BRIGHTNESS_ANGLE_SCALE,
		PI_VALUE);
	/* ...(中略:angle が spotRad 以上なら 0 を返す)... */

	/** 角度による減衰。角度が大きいほど暗くなる */
	const float angleAffect = powf(1.0f - (1.0f - SAN_BRIGHTNESS_EDGE_RATIO) * (angle / spotRad), SAN_ANGLE_POW);

	/** 距離減衰と角度減衰を掛けて、明るさを求める */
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

><img width="500" height="300" alt="GameOver_FirstScene" src="https://github.com/user-attachments/assets/dc5ba41b-0df1-4993-b53d-9530ed53852a" />

### カメラを動かす入口を1つにまとめた設計
```mermaid
flowchart LR
    P["プレイヤーの操作<br/>(右スティック)"] -- "通常時" --> G["GameCamera"]
    K["鍵取得演出<br/>KeyGetDirector"] -- "演出中だけ<br/>SetDirectionView()" --> G
    O["ゲームオーバー演出<br/>GameOverDirector"] -- "演出中だけ<br/>SetDirectionView()" --> G
    G --> C["実際のカメラ"]
```
>演出中は通常の操作を受け付けず、演出が終わったら `EndDirection()` で操作を戻します。  
>カメラを直接動かすのは GameCamera だけなので、**取り合いが起きません**。

### GameCamera.h
```c++
class GameCamera : public IGameObject
{
public:
	/* ...(中略)... */

	/** 演出用: 指定した位置と注視点にカメラを置く(演出中は毎フレーム呼ぶ) */
	void SetDirectionView(const Vector3& pos, const Vector3& target);

	/** 演出を終えて、通常のカメラに戻す */
	void EndDirection() { m_isDirection = false; }

private:
	/* ...(中略)... */

	/** 演出中かどうか */
	bool m_isDirection = false;
};
```

### 鍵取得演出のカメラの動き
```mermaid
flowchart LR
    A["謎を解く"] --> B["鍵の場所へ移動<br/>(最初と最後はゆっくり)"] --> C["鍵を映して止まる<br/>鍵が出現・SE"] --> D["元の視点へ戻る<br/>(最初と最後はゆっくり)"] --> E["操作を戻す"]
```

### ゲームオーバー演出の流れ(ステートマシン)
```mermaid
flowchart TB
    subgraph S1["① 導入"]
        direction LR
        A["暗転"] --> B["初期位置へ戻す"] --> C["明転"] --> D["暗闇で待つ"]
    end
    subgraph S2["② 緊張を高める"]
        direction LR
        E["懐中電灯を点けて<br/>見回す"] --> F["背後で物音"] --> G["ゆっくり振り返る"] --> H["何もいない…"] --> I["前を向く"]
    end
    subgraph S3["③ 脅かし"]
        direction LR
        J["静寂"] --> K["脅かし"] --> L["ブラックアウト"] --> M["終了"]
    end
    S1 --> S2 --> S3
    X(["どの状態でも<br/>Bボタン5秒長押し"]) -. "スキップしてブラックアウトへ" .-> L
```
>状態ごとに待ち時間を定数で持っているので、「振り返るまでの間をもう0.5秒長く」といった調整は**数字を1つ変えるだけ**で済みます。

[↑目次に戻る](#toc)
