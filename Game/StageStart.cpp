#include "stdafx.h"
#include "StageStart.h"
#include "UiMove.h"

namespace
{
	// ---- 大きさと位置(画面の中央が原点、上がプラス) ----
	const float INTRO_WIDTH = 1500.0f;
	const float INTRO_HEIGHT = 480.0f;
	const float INTRO_Y = 40.0f;                // 絵を置く高さ(上げると、文字が上へ行く)
	const float SLIDE_DISTANCE = 300.0f;        // 面の名前が、右から何ピクセル手前で動き始めるか

	// ---- 時間(秒) ----
	const float LABEL_IN_TIME = 0.3f;           // 「STAGE 1」とラインが出きるまで
	const float NAME_START = 0.3f;              // 面の名前が出始める時間
	const float NAME_IN_TIME = 0.5f;            // 面の名前が出きるまで
	const float HOLD_TIME = 2.0f;               // 全部出てから、見せる時間
	const float FADE_OUT_TIME = 0.5f;           // 消えきるまで
	const float FADE_OUT_START = NAME_START + NAME_IN_TIME + HOLD_TIME;   // 消え始める時間
	const float END_TIME = FADE_OUT_START + FADE_OUT_TIME;                // 演出が終わる時間
}

// 絵を読み込んで、位置を決める(はじめは、透明)
void StageStart::Init(const char* labelPath, const char* namePath)
{
	labelRender.Init(labelPath, INTRO_WIDTH, INTRO_HEIGHT);
	labelRender.SetPosition(Vector3(0.0f, INTRO_Y, 0.0f));

	nameRender.Init(namePath, INTRO_WIDTH, INTRO_HEIGHT);
	nameRender.SetPosition(Vector3(SLIDE_DISTANCE, INTRO_Y, 0.0f));

	SetAlpha(labelRender, 0.0f);
	SetAlpha(nameRender, 0.0f);
}

// 「STAGE 1」とラインがふわっと出る → 面の名前が右から滑り込む → 見せて、消える
void StageStart::Update()
{
	if (isFinished)
	{
		return;
	}

	timer += g_gameTime->GetFrameDeltaTime();
	if (timer >= END_TIME)
	{
		isFinished = true;
		return;
	}

	// 消えるときの濃さ(消え始めるまでは 1)
	float exitAlpha = 1.0f - UiMove::Limit01((timer - FADE_OUT_START) / FADE_OUT_TIME);

	// 「STAGE 1」とライン:ふわっと濃くなる
	SetAlpha(labelRender, UiMove::Limit01(timer / LABEL_IN_TIME) * exitAlpha);

	// 面の名前:右から滑り込みながら、濃くなる
	float nameRate = UiMove::Limit01((timer - NAME_START) / NAME_IN_TIME);
	float slideX = SLIDE_DISTANCE * (1.0f - UiMove::SlowStop(nameRate));
	nameRender.SetPosition(Vector3(slideX, INTRO_Y, 0.0f));
	SetAlpha(nameRender, nameRate * exitAlpha);
}

void StageStart::SetAlpha(SpriteRender& render, float alpha)
{
	render.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	render.Update();
}

void StageStart::Draw(RenderContext& rc)
{
	// 演出が終わったら、描かない
	if (isFinished)
	{
		return;
	}

	labelRender.Draw(rc);
	nameRender.Draw(rc);
}