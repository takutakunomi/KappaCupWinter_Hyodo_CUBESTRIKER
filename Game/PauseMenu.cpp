#include "stdafx.h"
#include "PauseMenu.h"
#include "SePlayer.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/ingame/ui/pause/pausebackground.DDS";
	const char* LOGO_PATH = "Assets/sprite/ingame/ui/pause/pausetitlelogo.DDS";
	const char* ITEM_PATH[PauseMenu::ITEM_COUNT] =
	{
		"Assets/sprite/ingame/ui/pause/pauseresume.DDS",   // 再開
		"Assets/sprite/ingame/ui/pause/pausetitle.DDS",    // タイトルへ
	};
	const char* ITEM_SELECTED_PATH[PauseMenu::ITEM_COUNT] =
	{
		"Assets/sprite/ingame/ui/pause/pauseresumeselected.DDS",
		"Assets/sprite/ingame/ui/pause/pausetitleselected.DDS",
	};

	// ---- 大きさと位置(画面中央が原点。枠の絵に合わせてある) ----
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float LOGO_WIDTH = 318.0f;     // 元の絵(454×146)を、枠の上の帯に入るように小さくした大きさ
	const float LOGO_HEIGHT = 102.0f;
	const float LOGO_Y = 275.0f;
	const float ITEM_WIDTH = 560.0f;
	const float ITEM_HEIGHT = 84.0f;
	const float ITEM_Y[PauseMenu::ITEM_COUNT] = { -10.0f, -140.0f };   // 項目の縦の位置(再開、タイトルへ)

	const int ITEM_RESUME = 0;
	const float STICK_THRESHOLD = 0.5f;   // スティックを、この長さ以上倒したら「動かした」とする
}

// 一時停止を開いたとき:絵の読み込みは重いので、ゲーム開始のときではなく、初めて開くときに行う(止まっているので、気にならない)
void PauseMenu::Open()
{
	if (!isLoaded)
	{
		Init();
		isLoaded = true;
	}

	selected = ITEM_RESUME;
	wasStickTilted = false;
}

// 絵を読み込んで、位置を決める(動かないので、位置は1回だけ)
void PauseMenu::Init()
{
	backRender.Init(BACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	backRender.Update();

	logoRender.Init(LOGO_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	logoRender.SetPosition(Vector3(0.0f, LOGO_Y, 0.0f));
	logoRender.Update();

	for (int i = 0; i < ITEM_COUNT; i++)
	{
		itemRender[i].Init(ITEM_PATH[i], ITEM_WIDTH, ITEM_HEIGHT);
		itemRender[i].SetPosition(Vector3(0.0f, ITEM_Y[i], 0.0f));
		itemRender[i].Update();

		itemSelectedRender[i].Init(ITEM_SELECTED_PATH[i], ITEM_WIDTH, ITEM_HEIGHT);
		itemSelectedRender[i].SetPosition(Vector3(0.0f, ITEM_Y[i], 0.0f));
		itemSelectedRender[i].Update();
	}
}

// 項目を選んで、決めたら結果を返す
EnPauseResult PauseMenu::Update()
{
	// Startボタン、またはBボタンで、再開する
	if (g_pad[0]->IsTrigger(enButtonStart) || g_pad[0]->IsTrigger(enButtonB))
	{
		return enPause_Resume;
	}

	int move = ReadMove();
	if (move != 0)
	{
		selected = (selected + move + ITEM_COUNT) % ITEM_COUNT;
		SePlayer::Play(enSe_MenuMove);
	}

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		return (selected == ITEM_RESUME) ? enPause_Resume : enPause_ToTitle;
	}

	return enPause_None;
}

// 十字キー、または左スティックで、選ぶ項目を動かす向きを読む(Title と同じ操作)
int PauseMenu::ReadMove()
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
		move = (stickY > 0.0f) ? -1 : 1;   // 上に倒すと、上の項目
	}

	wasStickTilted = isTilted;

	return move;
}

// 一時停止の画面を、ゲームの画面の上に重ねて描く
void PauseMenu::Draw(RenderContext& rc)
{
	backRender.Draw(rc);
	logoRender.Draw(rc);

	for (int i = 0; i < ITEM_COUNT; i++)
	{
		// 選んでいる項目だけ、光っている絵にする
		if (i == selected)
		{
			itemSelectedRender[i].Draw(rc);
		}
		else
		{
			itemRender[i].Draw(rc);
		}
	}
}