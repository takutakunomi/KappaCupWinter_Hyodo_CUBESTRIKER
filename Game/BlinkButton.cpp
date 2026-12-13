#include "stdafx.h"
#include "BlinkButton.h"
#include "UiMove.h"

void BlinkButton::Init(const char* path, const char* glowPath, float width, float height, const Vector3& position,
	float startTimeSeconds, float fadeTimeSeconds, float blinkPeriodSeconds)
{
	buttonRender.Init(path, width, height);
	glowRender.Init(glowPath, width, height);
	buttonRender.SetPosition(position);
	glowRender.SetPosition(position);

	startTime = startTimeSeconds;
	fadeTime = fadeTimeSeconds;
	blinkPeriod = blinkPeriodSeconds;
}

// ボタンを、だんだん濃くして出す。出きったら、光を点滅させる
void BlinkButton::Update(float time)
{
	alpha = UiMove::Limit01((time - startTime) / fadeTime);

	float blinkTime = max(0.0f, time - startTime);
	float glowAlpha = alpha * (0.5f + 0.5f * sinf(2.0f * UiMove::PI * blinkTime / blinkPeriod));

	buttonRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	glowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, glowAlpha));
	buttonRender.Update();
	glowRender.Update();
}

void BlinkButton::Draw(RenderContext& rc)
{
	// 出る前(透明なとき)は、描かない
	if (alpha <= 0.0f)
	{
		return;
	}

	buttonRender.Draw(rc);
	glowRender.Draw(rc);
}