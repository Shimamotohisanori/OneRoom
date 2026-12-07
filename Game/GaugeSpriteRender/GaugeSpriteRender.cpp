#include "stdafx.h"
#include "GaugeSpriteRender.h"

void GaugeSpriteRender::Draw(RenderContext& rc)
{
	nsK2Engine::g_renderingEngine->AddRenderObject(this);
}