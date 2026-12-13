#include "stdafx.h"
#include "ButtonMenu.h"
#include "Game.h"
#include "UiMove.h"

namespace
{
	const float GLOW_SPEED = 6.0f;          // 光が変わる速さ(1秒に、濃さがいくつ変わるか)
	const float STICK_THRESHOLD = 0.5f;     // スティックを、この長さ以上倒したら「動かした」とする

	// 絵の透明度を変える
	void SetAlpha(SpriteRender& render, float alpha)
	{
		render.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
		render.Update();
	}
}

// ボタンは、見えない状態で置いておく(位置は動かない)
void ButtonMenu::Init(const ButtonMenuSetting& setting)
{
	count = min(setting.count, MAX_COUNT);
	fadeTime = setting.fadeTime;
	inputWaitTime = setting.inputWaitTime;
	blinkPeriod = setting.blinkPeriod;
	isSideBySide = setting.isSideBySide;

	for (int i = 0; i < count; i++)
	{
		Vector3 position(setting.xs[i], setting.ys[i], 0.0f);

		buttonRender[i].Init(setting.paths[i], setting.width, setting.height);
		buttonRender[i].SetPosition(position);
		SetAlpha(buttonRender[i], 0.0f);

		glowRender[i].Init(setting.glowPaths[i], setting.width, setting.height);
		glowRender[i].SetPosition(position);
		SetAlpha(glowRender[i], 0.0f);
	}
}

// ボタンをだんだん濃くして出す。出きって少したったら、選べるようになる
bool ButtonMenu::Update(float time, bool canInput)
{
	menuAlpha = UiMove::Limit01(time / fadeTime);
	for (int i = 0; i < count; i++)
	{
		SetAlpha(buttonRender[i], menuAlpha);
	}

	UpdateGlow(time);   // ボタンが出きるまでは、光も一緒に濃くなる

	if (!canInput || time < inputWaitTime)
	{
		return false;   // 出きるまでは、受け付けない(撃っていたAボタンで飛ばさないため)
	}

	int move = ReadMove();   // 1フレームに1回だけ読む(min/max の中で呼ぶと、何回も呼ばれてしまう)
	int nextSelected = max(0, min(selected + move, count - 1));
	if (nextSelected != selected)
	{
		Game::PlaySe(enSe_MenuMove);   // 端で止まって、動かなかったときは鳴らさない
	}
	selected = nextSelected;

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		return true;
	}

	return false;
}

void ButtonMenu::Draw(RenderContext& rc)
{
	if (menuAlpha <= 0.0f)
	{
		return;   // まだ出ていない
	}

	for (int i = 0; i < count; i++)
	{
		buttonRender[i].Draw(rc);
		glowRender[i].Draw(rc);   // 光ありを、光なしの上に重ねる
	}
}

// 選んでいるボタンだけ、光らせる(ほかは消す)
void ButtonMenu::UpdateGlow(float time)
{
	if (blinkPeriod > 0.0f)
	{
		// 点滅:選んでいるボタンの光を、時間に合わせて濃く・薄くくり返す
		float blink = 0.5f + 0.5f * sinf(2.0f * UiMove::PI * max(0.0f, time) / blinkPeriod);
		for (int i = 0; i < count; i++)
		{
			glowAlpha[i] = (i == selected) ? menuAlpha * blink : 0.0f;
			SetAlpha(glowRender[i], glowAlpha[i]);
		}
		return;
	}

	// なめらか:選んでいるボタンの光を濃くして、ほかは薄くする
	float step = GLOW_SPEED * g_gameTime->GetFrameDeltaTime();
	for (int i = 0; i < count; i++)
	{
		float target = (i == selected) ? menuAlpha : 0.0f;
		if (glowAlpha[i] < target)
		{
			glowAlpha[i] = min(glowAlpha[i] + step, target);
		}
		else
		{
			glowAlpha[i] = max(glowAlpha[i] - step, target);
		}
		SetAlpha(glowRender[i], glowAlpha[i]);
	}
}

// 十字キー、または左スティックで、選ぶボタンを動かす向きを読む(縦に並ぶときは上下、横に並ぶときは左右)
int ButtonMenu::ReadMove()
{
	EnButton backButton = isSideBySide ? enButtonLeft : enButtonUp;
	EnButton nextButton = isSideBySide ? enButtonRight : enButtonDown;
	if (g_pad[0]->IsTrigger(backButton))
	{
		return -1;
	}
	if (g_pad[0]->IsTrigger(nextButton))
	{
		return 1;
	}

	// スティックは、倒した瞬間だけ「動かした」とする(倒しっぱなしで走り続けないように)
	float stick = isSideBySide ? g_pad[0]->GetLStickXF() : -g_pad[0]->GetLStickYF();   // 縦のときは、上に倒すと前のボタンなので、向きを逆にする
	bool isTilted = fabsf(stick) > STICK_THRESHOLD;
	int move = 0;
	if (isTilted && !wasStickTilted)
	{
		move = (stick > 0.0f) ? 1 : -1;
	}

	wasStickTilted = isTilted;

	return move;
}