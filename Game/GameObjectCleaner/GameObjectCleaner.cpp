#include "stdafx.h"
#include "GameObjectCleaner.h"
#include "Source/Actor/Player/Player.h"
#include "Source/Actor/Stage/MainStage.h"
#include "GameCamera/GameCamera.h"
#include "SAN/SANUI.h"
#include "Source/Actor/Stage/PlateRoom/Plate/Plate.h"
#include "Source/Actor/Stage/PlateRoom/DanBall/DanBall.h"
#include "IntroductionUI/IntroductionUI.h"
#include "Key/Key.h"
#include "Key/KeyUI/KeyUI.h"
#include "SAN/SANCalculation.h"
#include "Source/Actor/Stage/DarkRoom/Paper/Paper.h"
#include "Source/Actor/Stage/DarkRoom/KeyPad/KeyPad.h"
#include "Source/Actor/Stage/HandSetRoom/Phone/Phone.h"
#include "Source/Actor/Stage/HandSetRoom/PhonePaper/PhonePaper.h"
#include "Source/Actor/Stage/Door/PlateRoomDoor/PlateRoomDoor.h"
#include "Source/Actor/Stage/Door/DarkRoomDoor/DarkRoomDoor.h"
#include "Source/Actor/Stage/Door/HandSetRoomDoor/HandSetRoomDoor.h"
#include "Source/Actor/Stage/Door/GoalDoor/GoalDoor.h"
#include "Source/Actor/Stage/LightObject/LightObject.h"
#include "Source/Actor/Stage/GoalLight/GoalLight.h"
#include "SAN/SANRedEffect.h"
#include "GameScene/Tutorial.h"
#include "Key/KeyGetDirection/KeyGetDirector.h"
#include "Key/KeyItem/KeyItem.h"
#include "SAN/SANWhiteNoise.h"
#include "Hint/Hint.h"
#include "OutSideNoise/OutSideNoise.h"

void GameObjectCleaner::DeleteAllGameObjects()
{
	DeleteGO(FindGO<MainStage>("MainStage"));
	DeleteGO(FindGO<Player>("Player"));
	DeleteGO(FindGO<GameCamera>("GameCamera"));
	DeleteGO(FindGO<SkyCube>("SkyCube"));
	DeleteGO(FindGO<SANUI>("SanUI"));
	DeleteGO(FindGO<Plate>("Plate"));
	DeleteGO(FindGO<DanBall>("DanBall"));
	DeleteGO(FindGO<IntroductionUI>("IntroductionUI"));
	DeleteGO(FindGO<Key>("Key"));
	DeleteGO(FindGO<KeyUI>("KeyUI"));
	DeleteGO(FindGO<SANCalculation>("SANCalculation"));
	DeleteGO(FindGO<Paper>("Paper"));
	DeleteGO(FindGO<KeyPad>("KeyPad"));

	/** 電話は複数あるので、同じ名前のものをすべて削除 */
	QueryGOs<Phone>("Phone", [](Phone* phone) -> bool
		{
			DeleteGO(phone);
			return true;
		});

	DeleteGO(FindGO<PhonePaper>("PhonePaper"));
	DeleteGO(FindGO<PlateRoomDoor>("PlateRoomDoor"));
	DeleteGO(FindGO<DarkRoomDoor>("DarkRoomDoor"));
	DeleteGO(FindGO<HandSetRoomDoor>("HandSetRoomDoor"));
	DeleteGO(FindGO<GoalDoor>("GoalDoor"));

	/** 部屋にある全てのライトを削除 */
	QueryGOs<LightObject>("LightObject", [](LightObject* light) -> bool
		{
			DeleteGO(light);
			return true;
		});

	/** ゴールの光を削除 */
	DeleteGO(FindGO<GoalLight>("GoalLight"));

	/** SAN白ノイズを削除 */
	DeleteGO(FindGO<SANWhiteNoise>("SANWhiteNoise"));

	/** SAN赤エフェクトを削除 */
	DeleteGO(FindGO<SANRedEffect>("SANRedEffect"));

	/** チュートリアルを削除 */
	DeleteGO(FindGO<Tutorial>("Tutorial"));

	/** 鍵取得演出を削除 */
	DeleteGO(FindGO<KeyGetDirector>("KeyGetDirector"));

	/** 鍵を削除 */
	QueryGOs<KeyItem>("KeyItem", [](KeyItem* key) -> bool
		{
			DeleteGO(key);
			return true;
		});

	/** ヒントを削除 */
	DeleteGO(FindGO<Hint>("Hint"));

	/** 外部の雑音を削除 */
	DeleteGO(FindGO<OutsideNoise>("OutsideNoise"));
}