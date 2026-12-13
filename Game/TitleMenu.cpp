#include "stdafx.h"
#include "TitleMenu.h"
#include "Game.h"
#include "UiMove.h"

namespace
{
	const char* MENU_PATH[TitleMenu::MENU_COUNT] =
	{
		"Assets/sprite/outgame/title/gamestartnoglow.DDS",
		"Assets/sprite/outgame/title/controlsbutton_noglow.DDS",
	};
	const char* MENU_GLOW_PATH[TitleMenu::MENU_COUNT] =
	{
		"Assets/sprite/outgame/title/gamestartglow.DDS",
		"Assets/sprite/outgame/title/controlsbuttonglow.DDS",
	};
	const float MENU_WIDTH = 1080.0f;
	const float MENU_HEIGHT = 320.0f;
	const float MENU_Y[TitleMenu::MENU_COUNT] = { 80.0f, -200.0f };   // 各ボタンの高さ

	const float MENU_START_X = -1500.0f;    // 流れ始める位置(ボタンが画面の左の外に隠れる位置)
	const float MENU_SLIDE_TIME = 0.9f;     // 1つのボタンが中央に着くまでの時間(秒)
	const float MENU_DELAY = 0.2f;          // 次のボタンが流れ始めるまでの遅れ(秒)
	const float MENU_TOTAL_TIME = MENU_SLIDE_TIME + MENU_DELAY * (TitleMenu::MENU_COUNT - 1);   // 全部のボタンが着くまでの時間(秒)

	const float STICK_THRESHOLD = 0.5f;     // スティックを、これ以上倒したら「動かした」とする
	const float GLOW_CHANGE_SPEED = 6.0f;   // ボタンの光が、点いたり消えたりする速さ(1秒あたりの濃さの変化量)
}

// ボタンを左の外に置いて、光は消しておく
void TitleMenu::Init()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Init(MENU_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].Init(MENU_GLOW_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		SetButtonPosition(i, MENU_START_X);
	}
}

// ボタンを、上から順に少しずつ遅らせて、左から中央へ流す
bool TitleMenu::UpdateSlideIn()
{
	menuTimer = min(menuTimer + g_gameTime->GetFrameDeltaTime(), MENU_TOTAL_TIME);
	SetSlidePosition();

	bool isFinished = menuTimer >= MENU_TOTAL_TIME;   // 最後のボタンが着いたら、選べるようにする
	UpdateGlow(isFinished);

	return isFinished;
}

// ボタンが流れてきた動きを、逆戻しにする(あとから来たボタンが、先に戻る)
bool TitleMenu::UpdateSlideOut()
{
	menuTimer = max(menuTimer - g_gameTime->GetFrameDeltaTime(), 0.0f);
	SetSlidePosition();

	UpdateGlow(false);   // 光は消えていく

	if (menuTimer > 0.0f)
	{
		return false;
	}

	selected = 0;   // 次に開いたときは、ゲームスタートから
	return true;
}

// 選ぶボタンを動かす。端で止まって、動かなかったときは、音を鳴らさない
void TitleMenu::UpdateSelect()
{
	int move = ReadMove();   // 1フレームに1回だけ読む(min/max の中で呼ぶと、何回も呼ばれてしまう)
	int nextSelected = max(0, min(selected + move, MENU_COUNT - 1));
	if (nextSelected != selected)
	{
		Game::PlaySe(enSe_MenuMove);
	}
	selected = nextSelected;
}

// 選んでいるボタンだけ光らせる。濃さを少しずつ目標に近づけて、切り替わりをなめらかにする
void TitleMenu::UpdateGlow(bool canSelect)
{
	float step = GLOW_CHANGE_SPEED * g_gameTime->GetFrameDeltaTime();

	for (int i = 0; i < MENU_COUNT; i++)
	{
		bool isLit = (canSelect && i == selected);
		float target = isLit ? 1.0f : 0.0f;

		// 目標に向かって、step ずつ近づける(行き過ぎないようにする)
		if (menuGlowAlpha[i] < target)
		{
			menuGlowAlpha[i] = min(menuGlowAlpha[i] + step, target);
		}
		else
		{
			menuGlowAlpha[i] = max(menuGlowAlpha[i] - step, target);
		}

		menuGlowRender[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, menuGlowAlpha[i]));
		menuGlowRender[i].Update();
	}
}

void TitleMenu::Draw(RenderContext& rc)
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Draw(rc);
		menuGlowRender[i].Draw(rc);
	}
}

// ボタン(光なしと光あり)を、横の位置 x に動かす
void TitleMenu::SetButtonPosition(int index, float x)
{
	Vector3 position(x, MENU_Y[index], 0.0f);
	menuRender[index].SetPosition(position);
	menuRender[index].Update();
	menuGlowRender[index].SetPosition(position);
	menuGlowRender[index].Update();
}

// ボタンを、menuTimer に合わせた位置に置く(0 で左の外、MENU_TOTAL_TIME で全部中央)
void TitleMenu::SetSlidePosition()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		float t = UiMove::Limit01((menuTimer - MENU_DELAY * i) / MENU_SLIDE_TIME);
		SetButtonPosition(i, MENU_START_X * (1.0f - UiMove::SlowStop(t)));
	}
}

// 十字キー、または左スティックで、選ぶボタンを動かす向きを読む
int TitleMenu::ReadMove()
{
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		return -1;
	}
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		return 1;
	}

	// スティックは、倒した瞬間だけ「動かした」とする(倒しっぱなしで走り続けないように)
	float stickY = g_pad[0]->GetLStickYF();
	bool isTilted = fabsf(stickY) > STICK_THRESHOLD;
	int move = 0;
	if (isTilted && !wasStickTilted)
	{
		move = (stickY > 0.0f) ? -1 : 1;   // 上に倒すと、上のボタン
	}

	wasStickTilted = isTilted;

	return move;
}