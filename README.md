# OneRoom
 
<img width="500" height="300" alt="Title_本番用" src="https://github.com/user-attachments/assets/3f16de00-f7d1-4ea8-836d-fea4c7532baf" />
 
### 河原電子ビジネス専門学校　ゲームクリエイター科(28卒)
 
### 氏名 : 島本学典(しまもとひさのり)
### 役割 : 開発全般
 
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
・ [制作したソースコード](#制作したソースコード)  
・ [操作説明](#操作説明)  
・ [ゲーム説明](#ゲーム説明)   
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
 
# 制作したソースコード
 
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
 
[↑目次に戻る](#toc)  
 
# ゲーム説明
 
>このゲームは、暗い部屋に閉じ込められた主人公が、謎を解きながら3つの鍵を集めて脱出する一人称ホラーゲームです。
 
>頼りになるのは手に持った懐中電灯だけです。  
暗い場所にいるとSAN値(正気度)が下がり、0になるとゲームオーバーになります。
 
>部屋は3つあり、それぞれの謎を解くと鍵が1つ手に入ります。  
3つの鍵を集めてゴールのドアを開けるとゲームクリアです。
 
| 部屋 | 謎の内容 |
| --- | --- |
| プレートの部屋 | 段ボールを運んでスイッチ(プレート)を押す |
| 暗い部屋 | ライトを消すと紙に数字が浮かぶ → キーパッドに入力する |
| 受話器の部屋 | 複数の受話器の中から、正解の1つを探し、正しいパスワードを打ち込む |
 
[↑目次に戻る](#toc)  
 
### ◇SAN値について
>画面左上の数字がSAN値です。  
SAN値は次のルールで増減します。
 
><img width="500" height="300" alt="MAXSAN" src="https://github.com/user-attachments/assets/64547006-7900-451f-a371-8dfe83e90cab" />
 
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
怖がりな人がプレイした際に、ゲームオーバー時のホラー表現をスキップできることによって、プレイしやすくしようと思ったからです。
 
>**どうしたか**  
演出中に**Bボタンを2.5秒長押し**するとスキップできるようにしました。  
押している間はボタン画像の上に**緑の円形ゲージ**が溜まっていきます。ゲージは自作シェーダー(radialGauge.fx)で描画しています。
 
>**どう改善されたか**  
長押し式にしたことで**誤ってスキップしてしまうことが無く**、初めての人は演出を最後まで楽しめ、2回目以降の人や怖がりな人はすぐにリトライできるようになりました。
 
<img width="500" height="300" alt="GameOveerSkip_2" src="https://github.com/user-attachments/assets/35dc76a7-1106-451a-8391-27589aa097f6" />

### スキップの流れ
<img width="800" height="150" alt="flow_skip" src="https://github.com/user-attachments/assets/b87be139-f9ed-45d3-803d-b016c28e3d13" />

[↑目次に戻る](#toc)  
 
### ②SAN値によって文字色・画面の色が変わるようにした
>**理由**  
数字が減っていくだけでは、プレイヤーが画面の隅を見ていないと危険に気づけないためです。
 
>**どうしたか**  
・SAN値の文字色を**緑(100) → 白(50) → 赤(0)** と滑らかに変化させました。  
・SAN値が60以下になると**画面の縁が赤くなり**、SAN値が低いほど**速く縁が脈打つ**ようにしました。  
・同時に**心臓の音**を鳴らし、SAN値が低いほど再生速度(ピッチ)を上げて、鼓動が速くなるようにしました。
 
>**どう改善されたか**  
目(色・赤み)と耳(心臓音)の両方で危険を伝えるので、**UIを見ていなくても「明るい所へ行かなきゃ」と気づける**ようになりました。
 
<img width="500" height="300" alt="SAN_Green" src="https://github.com/user-attachments/assets/fbc25785-27c7-4c09-a75d-827f2a5042c1" /> <img width="500" height="300" alt="SAN_White" src="https://github.com/user-attachments/assets/d9ebc8cf-b173-4a16-ac55-2dabaffe748d" /> <img width="500" height="300" alt="SAN_Red" src="https://github.com/user-attachments/assets/4c7064b0-0e96-435c-a6f1-22eeef5709e2" />
 
### SAN値と演出の対応
<img width="900" height="100" alt="flow_san_color" src="https://github.com/user-attachments/assets/70e0fbbb-5aff-456c-b1e2-2aa53513e9ee" />
 
| SAN値 | 文字の色 | 画面の赤み | 心臓の音 |
| :---: | :---: | :---: | :---: |
| 100 ～ 61 | <span style="color:#1a9a3a">**緑**</span> → <span style="background:#444;color:#fff;padding:0 6px;border-radius:3px">白</span>に近づく | なし | なし |
| 60 ～ 51 | <span style="background:#444;color:#fff;padding:0 6px;border-radius:3px">白</span>に近い<span style="color:#1a9a3a">**緑**</span> | 出始める | 鳴り始める |
| 50 ～ 1 | <span style="background:#444;color:#fff;padding:0 6px;border-radius:3px">白</span> → <span style="color:#d93025">**赤**</span>に近づく | 低いほど**濃く・速く脈打つ** | 低いほど**速い鼓動** |
| 0 | <span style="color:#d93025">**赤**</span> | 最大 | 最速 → ゲームオーバー |
 
[↑目次に戻る](#toc)  
 
### ③インタラクトできるオブジェクトにエフェクトを付けた
>**理由**  
暗い部屋では、どれが調べられる物なのか分からず、プレイヤーが迷ってしまうためです。
 
>**どうしたか**  
Effekseerで作ったチェックマークのエフェクトを、プレイヤーが**一定距離以内**にいて、かつカメラとの**間に壁が無い**時だけ表示するようにしました。壁があるかどうかは、物理エンジンのレイキャストで判定しています。
 
>**どう改善されたか**  
壁越しにエフェクトが透けて見える違和感が無くなり、**近づくと自然に気づける誘導**になりました。
 
<img width="500" height="300" alt="Effect" src="https://github.com/user-attachments/assets/c1c25afb-261c-49e4-b117-8ab9ad511c8f" />

### エフェクトを表示するかどうかの判定(毎フレーム)
<img width="800" height="300" alt="flow_effect" src="https://github.com/user-attachments/assets/f3913417-51c2-4a89-97d5-59d4d967b293" />
 
[↑目次に戻る](#toc)  
 
### ④ヒントを付けて謎解きの難易度を調整した
>**理由**  
謎が解けずに詰まってしまうと、ホラーの緊張感よりもイライラの方が大きくなってしまうためです。
 
>**どうしたか**  
各部屋に入った時に、答えそのものではなく**考える方向だけを示す**一言ヒントを表示するようにしました。  
・受話器の部屋：「どれか一つが正解の受話器だ」  
・プレートの部屋：「スイッチを押せる物を探そう…」  
・暗い部屋：「明るさが変わると、何かが変わるかも」  
 
>**どう改善されたか**  
答えを教えないので**自分で解けた**という達成感を残しつつ、詰まってしまうことを減らせました。
 
<img width="700" height="150" alt="Hint_Plate" src="https://github.com/user-attachments/assets/1826efb9-10a7-4848-bf85-6633c827e777" />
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
 
>コードは、説明に関係する**要点の部分だけ**を抜き出しています。全体は[GitHub](https://github.com/Shimamotohisanori/OneRoom)で見られます。
 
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
<img width="800" height="150" alt="state_light" src="https://github.com/user-attachments/assets/5e6a9cdb-c959-427d-809c-d287f32b1d08" />
 
### 光とモデルの点滅を同期させる仕組み
<img width="500" height="275" alt="flow_light_sync" src="https://github.com/user-attachments/assets/f3d5d4ff-2566-467b-ae67-7cb3bd8fdd06" />
 
>明るさの値を1つだけ持ち、それを**光とモデルの両方に渡す**ことで、ズレずに同時に点滅します。  
>C++とシェーダーの間でデータを受け渡すため、定数バッファの並びと**16バイト境界**を両方で合わせています。
 
### LightObject.cpp(チカチカ中の処理)
```c++
/** 点灯⇔消灯を反転し、明るさと継続時間を毎回ランダムに決める */
m_burstOn = !m_burstOn;
m_intensity = m_burstOn
	? RandomRange(BURST_ON_INTENSITY_MIN, BURST_ON_INTENSITY_MAX)
	: RandomRange(BURST_OFF_INTENSITY_MIN, BURST_OFF_INTENSITY_MAX);
m_timer = RandomRange(BURST_TIME_MIN, BURST_TIME_MAX);
```
 
### LightObject.cpp(光とモデルへ同じ明るさ倍率を渡す)
```c++
/** スポットライト:色に明るさ倍率(m_intensity)を掛ける */
Vector3 color = m_color;
color *= s_isAllLightsOff ? 0.0f : m_intensity;
 
/** モデルの発光:同じ m_intensity を2乗して使う(消灯の瞬間がはっきり暗くなる) */
const float intensity = s_isAllLightsOff ? 0.0f : powf(m_intensity, EMISSIVE_INTENSITY_POW);
m_emissiveData.emissiveColor = m_color;
m_emissiveData.emissiveColor *= intensity * EMISSIVE_POWER;
```
 
### emissiveLight.fx(ライティングせず、発光色を掛けて出力)
```hlsl
float4 albedo = g_albedo.Sample(g_sampler, psIn.uv);
float3 color = albedo.rgb * (g_baseBrightness + g_emissiveColor * mask);
```
 
[↑目次に戻る](#toc)  
 
### ②一人称視点で、懐中電灯やオブジェクトを視点に追従させる処理
>**理由**  
懐中電灯をカメラに完全に固定すると、視点を動かした時に**画面に貼り付いた画像**のように見えて不自然でした。  
また、右手に持ったモデルの位置から光を出すと、光が画面の中央からズレてしまう問題がありました。
 
>**どうしたか**  
・**手持ちの遅れ**：ライトの向きを、カメラの向きへ毎フレーム少しずつ近づける(Lerp)ことで、少し遅れてついてくるようにしました。  
・**光を中央に集める**：光の出口はモデルの先端、狙う先は**追従した前方向の400先**にして、右手から出た光が画面の中央に集まるようにしました。  
・**真上・真下対策**：真上や真下を向いた時に外積の計算が崩れる場合は、カメラの右方向を代わりに使い、回転が壊れないようにしました。  
・**ちらつき**：周期の違うsin波を掛け合わせて明るさを±3%だけ揺らし、電球らしさを出しました。
 
>**どう改善されたか**  
視点を動かすとライトが少し遅れてついてくる**手に持っている感覚**が出て、没入感が上がりました。  
モデルと光は同じ「遅れた向き」を基準にしているので、**見た目と光がズレることもありません**。
 
<img width="500" height="300" alt="FLashLight" src="https://github.com/user-attachments/assets/3e3c2904-d838-41ca-b30d-614e4988e755" />
 
### 光を画面中央に集める仕組み(上から見た図)
```
                    ● 注視点(追従した前方向の400先)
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
>そこで、光の向きを**懐中電灯の先端 → 注視点**にすることで、画面の中央を照らすようにしました。
 
>ベクトルの計算が中心で文章だけでは伝わりにくいため、要点の行だけプログラムも載せています。
 
### Flashlight.cpp(UpdateTransform の要点)
```c++
/** 手持ちの遅れ:前方向ベクトルを、カメラの向きへ少しずつ近づける */
float t = min(FOLLOW_SPEED * g_gameTime->GetFrameDeltaTime(), 1.0f);
m_smoothedForward.Lerp(t, m_smoothedForward, camForward);
m_smoothedForward.Normalize();
 
/** 光の出口はモデル先端、狙いは追従した前方向の先 → 光が画面中央に集まる */
m_lightPosition = modelPos + m_smoothedForward * MUZZLE_DISTANCE;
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
 
### 明るさを計算する流れ
<img width="1300" height="400" alt="flow_brightness" src="https://github.com/user-attachments/assets/7f292b6d-acfe-4264-b0a9-f89e23c37e92" />
 
>1つのライトの明るさは、距離・角度による減衰を組み合わせていて図だけでは伝わりにくいため、要点の行だけプログラムも載せています。
 
### LightObject.cpp(1つのライトの明るさ)
```c++
/** 色の明るさ × 点滅の明るさ倍率 */
const float baseBrightness = luminance * m_intensity;
 
/** 距離による減衰 / 角度による減衰(判定の円錐は、描画の1.5倍に広げている) */
const float rangeAffect = powf(1.0f - dist / m_range, SAN_RANGE_POW);
const float angleAffect = powf(1.0f - (1.0f - SAN_BRIGHTNESS_EDGE_RATIO) * (angle / spotRad), SAN_ANGLE_POW);
 
return baseBrightness * rangeAffect * angleAffect;
```
 
### LightObject.cpp(全ライトの明るさを合計)
```c++
for (const LightObject* light : s_lights) {
	sum += light->GetBrightnessAt(position);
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
<img width="800" height="350" alt="flow_camera_entry" src="https://github.com/user-attachments/assets/338eca1b-172b-4e1f-b97c-fc8ea637fc05" />
>演出中は通常の操作を受け付けず、演出が終わったら `EndDirection()` で操作を戻します。  
>カメラを直接動かすのは GameCamera だけなので、**取り合いが起きません**。
 
### GameCamera.h(外から演出で動かすための入口)
```c++
/** 演出用: 指定した位置と注視点にカメラを置く(演出中は毎フレーム呼ぶ) */
void SetDirectionView(const Vector3& pos, const Vector3& target);
 
/** 演出を終えて、通常のカメラに戻す */
void EndDirection() { m_isDirection = false; }
```
 
### 鍵取得演出のカメラの動き
<img width="1000" height="100" alt="flow_key_camera" src="https://github.com/user-attachments/assets/8043b6ae-c37e-492a-8efe-a7ac863d62f4" />
 
### ゲームオーバー演出の流れ(ステートマシン)
<img width="800" height="350" alt="flow_gameover" src="https://github.com/user-attachments/assets/ce61bce5-8b5d-4556-80a8-d876af8db0fe" />
>状態ごとに待ち時間を定数で持っているので、「振り返るまでの間をもう0.5秒長く」といった調整は**数字を1つ変えるだけ**で済みます。
 
[↑目次に戻る](#toc)
