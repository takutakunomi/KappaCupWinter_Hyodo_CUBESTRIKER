#include "stdafx.h"
#include "StageClear.h"
#include "Game.h"

namespace
{
	// ---- 絵 ----
	const char* TEXT_PATH = "Assets/sprite/ingame/ui/stageclear/stageclear.dds";
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";
	const float TEXT_WIDTH = 1400.0f;
	const float TEXT_HEIGHT = 300.0f;
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float TEXT_Y = 100.0f;   // 文字の高さ(画面中央が原点、上がプラス)

	// ---- 時間(秒) ----
	const float TEXT_IN_TIME = 0.6f;     // 文字が出きるまで
	const float TEXT_HOLD_TIME = 1.8f;   // 文字を見せる時間
	const float FADE_OUT_TIME = 0.8f;    // 暗くなりきるまで
	const float BLACK_TIME = 0.5f;       // 真っ暗のまま待つ時間(次の面の準備を待つ)
	const float FADE_IN_TIME = 0.8f;     // 明るくなりきるまで
}

bool StageClear::Start()
{
	SePlayer::Play(enSe_StageClear);

	textRender.Init(TEXT_PATH, TEXT_WIDTH, TEXT_HEIGHT);
	textRender.SetPosition(Vector3(0.0f, TEXT_Y, 0.0f));
	SetAlpha(textRender, 0.0f);

	blackRender.Init(BLACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	SetAlpha(blackRender, 0.0f);

	return true;
}

void StageClear::Update()
{
	stateTimer += g_gameTime->GetFrameDeltaTime();

	switch (state)
	{
	case enState_TextIn:
		UpdateTextIn();
		break;
	case enState_TextHold:
		UpdateTextHold();
		break;
	case enState_FadeOut:
		UpdateFadeOut();
		break;
	case enState_Black:
		UpdateBlack();
		break;
	case enState_FadeIn:
		UpdateFadeIn();
		break;
	}
}

// 文字を、だんだん濃くする
void StageClear::UpdateTextIn()
{
	float rate = min(stateTimer / TEXT_IN_TIME, 1.0f);
	SetAlpha(textRender, rate);

	if (stateTimer >= TEXT_IN_TIME)
	{
		ChangeState(enState_TextHold);
	}
}

void StageClear::UpdateTextHold()
{
	if (stateTimer >= TEXT_HOLD_TIME)
	{
		ChangeState(enState_FadeOut);
	}
}

// 画面を、だんだん暗くする。暗くなりきったら、次の面へ切りかえる
void StageClear::UpdateFadeOut()
{
	float rate = min(stateTimer / FADE_OUT_TIME, 1.0f);
	SetAlpha(blackRender, rate);

	if (stateTimer >= FADE_OUT_TIME)
	{
		SetAlpha(textRender, 0.0f);   // 暗いうちに、文字を消す

		// 画面が真っ暗になったので、見えないうちに、次の面へ切りかえる
		Game* game = FindGO<Game>("game");
		if (game != nullptr)
		{
			game->GoToNextStage();
		}

		ChangeState(enState_Black);
	}
}

void StageClear::UpdateBlack()
{
	if (stateTimer >= BLACK_TIME)
	{
		ChangeState(enState_FadeIn);
	}
}

// 画面を、だんだん明るくする。明るくなりきったら、演出を終える
void StageClear::UpdateFadeIn()
{
	float rate = min(stateTimer / FADE_IN_TIME, 1.0f);
	SetAlpha(blackRender, 1.0f - rate);

	if (stateTimer >= FADE_IN_TIME)
	{
		DeleteGO(this);
	}
}

void StageClear::ChangeState(EnState nextState)
{
	state = nextState;
	stateTimer = 0.0f;
}

void StageClear::SetAlpha(SpriteRender& render, float alpha)
{
	render.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	render.Update();
}

// 文字を先に描いて、その上に黒を重ねる(暗くなるとき、文字も一緒に隠れる)
void StageClear::Render(RenderContext& rc)
{
	textRender.Draw(rc);
	blackRender.Draw(rc);
}