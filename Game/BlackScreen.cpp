#include "stdafx.h"
#include "BlackScreen.h"
#include "UiMove.h"

void BlackScreen::Init(const char* blackPath, float fadeTimeSeconds, int holdFrameCount, int loadWaitFrameCount)
{
	fadeTime = fadeTimeSeconds;
	holdFrames = holdFrameCount;
	loadWaitFrames = loadWaitFrameCount;

	blackRender.Init(blackPath, 1920.0f, 1080.0f);
	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	blackRender.Update();
}

// 画面を暗くする。真っ暗な絵を、画面に出してから、次の画面を作り始める
bool BlackScreen::UpdateFadeOut()
{
	fadeTimer += g_gameTime->GetFrameDeltaTime();
	float alpha = UiMove::Limit01(fadeTimer / fadeTime);
	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	blackRender.Update();

	if (alpha < 1.0f)
	{
		return false;
	}

	blackFrameCount++;
	return blackFrameCount > holdFrames;
}

// 次の画面の最初の絵が出るまで、暗い画面を出し続ける
bool BlackScreen::UpdateLoadWait()
{
	loadFrameCount++;
	return loadFrameCount >= loadWaitFrames;
}

void BlackScreen::Draw(RenderContext& rc)
{
	blackRender.Draw(rc);
}