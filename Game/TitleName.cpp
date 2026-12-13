#include "stdafx.h"
#include "TitleName.h"
#include "UiMove.h"

namespace
{
	const char* LOGO_PATH = "Assets/sprite/outgame/title/titlenoglow.DDS";        // 光なし
	const char* LOGO_GLOW_PATH = "Assets/sprite/outgame/title/titleglow.DDS";     // 光あり
	const float LOGO_WIDTH = 1560.0f;
	const float LOGO_HEIGHT = 420.0f;
	const float LOGO_Y = 0.0f;              // ロゴの高さ(画面の中央が0、上がプラス)

	const float SLIDE_START_X = -1740.0f;   // 滑り込みを始める位置(ロゴが画面の左の外に隠れる位置)
	const float SLIDE_TIME = 1.2f;          // 中央に着くまでの時間(秒)
	const float LEAVE_TIME = 0.8f;          // Aボタンのあと、ロゴが右の外へ出きるまでの時間(秒)
	const float LEAVE_END_X = 1740.0f;      // 出ていく先の位置(ロゴが画面の右の外に隠れる位置)

	const float BLINK_PERIOD = 2.0f;        // 光が1往復する時間(秒)
	const float MIN_GLOW_ALPHA = 0.1f;      // 一番暗いときの光の濃さ(0.0 で完全に消える)
	const float PI = 3.14159265f;

	// 光の濃さ:timer が 0 のとき一番暗く、BLINK_PERIOD の半分のとき一番明るい
	float CalcGlowAlpha(float timer)
	{
		float wave = 0.5f - 0.5f * cosf(timer * 2.0f * PI / BLINK_PERIOD);
		return MIN_GLOW_ALPHA + (1.0f - MIN_GLOW_ALPHA) * wave;
	}
}

// ロゴを左の外に置いて、光は一番弱くしておく
void TitleName::Init()
{
	logoRender.Init(LOGO_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	logoGlowRender.Init(LOGO_GLOW_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	logoGlowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, MIN_GLOW_ALPHA));
	SetPosition(SLIDE_START_X);
}

void TitleName::UpdateIdle()
{
	UpdateSlide();
	UpdateBlink();
}

bool TitleName::IsSlideFinished() const
{
	return slideTimer >= SLIDE_TIME;
}

void TitleName::StartLeave()
{
	leaveStartX = logoX;   // 途中で押されたら、いまの位置から出ていく
}

// ロゴを右の外へ動かす
bool TitleName::UpdateLeave()
{
	leaveTimer = min(leaveTimer + g_gameTime->GetFrameDeltaTime(), LEAVE_TIME);
	SetLeavePosition();

	return leaveTimer >= LEAVE_TIME;
}

// ロゴが出ていった動きを、逆戻しにする
bool TitleName::UpdateReturn()
{
	leaveTimer = max(leaveTimer - g_gameTime->GetFrameDeltaTime(), 0.0f);
	SetLeavePosition();

	UpdateBlink();

	return leaveTimer <= 0.0f;
}

void TitleName::Draw(RenderContext& rc)
{
	logoRender.Draw(rc);
	logoGlowRender.Draw(rc);   // 光ありを、光なしの上に重ねる
}

// ロゴを、画面の左の外から中央へ動かす
void TitleName::UpdateSlide()
{
	// 着いたあとは、動かさない
	if (IsSlideFinished())
	{
		return;
	}

	slideTimer = min(slideTimer + g_gameTime->GetFrameDeltaTime(), SLIDE_TIME);

	float eased = UiMove::SlowStop(slideTimer / SLIDE_TIME);
	SetPosition(SLIDE_START_X * (1.0f - eased));   // 左の外 → 中央(0)
}

// 光ありのロゴの透明度を、なめらかに上げ下げする(光なし ⇔ 光あり)
void TitleName::UpdateBlink()
{
	// 滑り込んでいる間は、光らせない(着いてから点滅を始める)
	if (!IsSlideFinished())
	{
		return;
	}

	blinkTimer += g_gameTime->GetFrameDeltaTime();

	logoGlowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, CalcGlowAlpha(blinkTimer)));
	logoGlowRender.Update();
}

// ロゴを、leaveTimer に合わせた位置に置く(0 で出ていく前、LEAVE_TIME で右の外)
void TitleName::SetLeavePosition()
{
	float eased = UiMove::SlowStart(leaveTimer / LEAVE_TIME);
	SetPosition(leaveStartX + (LEAVE_END_X - leaveStartX) * eased);
}

// 光なしと光ありのロゴを、同じ位置に動かす
void TitleName::SetPosition(float x)
{
	logoX = x;

	Vector3 position(x, LOGO_Y, 0.0f);
	logoRender.SetPosition(position);
	logoRender.Update();
	logoGlowRender.SetPosition(position);
	logoGlowRender.Update();
}