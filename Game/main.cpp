#include "stdafx.h"
#include "system/system.h"

#include<InitGUID.h>
#include<dxgidebug.h>

#include "GameScene/Title.h"
#include "SoundManager/SoundManager.h"
#include "GameScene/Fade.h"
#include "EffectManager/EffectManager.h"
#include "OutSideNoise/OutSideNoise.h"

void ReportLiveObjects()
{
	IDXGIDebug* pDxgiDebug;

	typedef HRESULT(__stdcall* fPtr)(const IID&, void**);
	HMODULE hDll = GetModuleHandleW(L"dxgidebug.dll");
	fPtr DXGIGetDebugInterface = (fPtr)GetProcAddress(hDll, "DXGIGetDebugInterface");

	DXGIGetDebugInterface(__uuidof(IDXGIDebug), (void**)&pDxgiDebug);

	// 出力。
	pDxgiDebug->ReportLiveObjects(DXGI_DEBUG_D3D12, DXGI_DEBUG_RLO_DETAIL);
}

///////////////////////////////////////////////////////////////////
// ウィンドウプログラムのメイン関数。
///////////////////////////////////////////////////////////////////
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
	//ゲームの初期化。
	InitGame(hInstance, hPrevInstance, lpCmdLine, nCmdShow, TEXT("Game"));
	//////////////////////////////////////
	// ここから初期化を行うコードを記述する。
	//////////////////////////////////////

	/** サウンドマネージャーの初期化 */
	SoundManager* soundManager = NewGO<SoundManager>(0, "soundManager");

	/** Titleクラスのオブジェクトを作成 */
	NewGO<Title>(0, "title");

	/** Fadeクラスのオブジェクトを作成 */
	NewGO<Fade>(1, "Fade");

	/** EffectManagerクラスのオブジェクトを作成 */
	NewGO<EffectManager>(0, "EffectManager");

	/** 外部の雑音を再生するクラスのオブジェクトを作成 */
	NewGO<OutsideNoise>(0, "OutsideNoise");

	//////////////////////////////////////
	// 初期化を行うコードを書くのはここまで！！！
	//////////////////////////////////////
	
	// ここからゲームループ。
	while (DispatchWindowMessage())
	{
		K2Engine::GetInstance()->Execute();
	}

	K2Engine::DeleteInstance();

#ifdef _DEBUG
	ReportLiveObjects();
#endif // _DEBUG
	return 0;
}

