#include "stdafx.h"
#include "HowToPlay.h"
#include "Game.h"

namespace
{
	const char* CONTROLS_PATH = "Assets/sprite/outgame/controls/Controls_Screen.DDS";
	const float FADE_TIME = 0.25f;   // 出る・閉じるのに、かける時間(秒)
}

void HowToPlay::Init()
{
	howToPlayRender.Init(CONTROLS_PATH, 1920.0f, 1080.0f);
	howToPlayRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	howToPlayRender.Update();
}

void HowToPlay::Open()
{
	isClosing = false;
}

bool HowToPlay::Update()
{
	float step = g_gameTime->GetFrameDeltaTime() / FADE_TIME;

	if (isClosing)
	{
		alpha = max(alpha - step, 0.0f);
	}
	else
	{
		alpha = min(alpha + step, 1.0f);

		// 出きってから、閉じられるようにする
		if (alpha >= 1.0f &&
			(g_pad[0]->IsTrigger(enButtonA) || g_pad[0]->IsTrigger(enButtonB)))
		{
			SePlayer::Play(enSe_MenuMove);
			isClosing = true;
		}
	}

	howToPlayRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	howToPlayRender.Update();

	return isClosing && alpha <= 0.0f;
}

void HowToPlay::Draw(RenderContext& rc)
{
	howToPlayRender.Draw(rc);
}