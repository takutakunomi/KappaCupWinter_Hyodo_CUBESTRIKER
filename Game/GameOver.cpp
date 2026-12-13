#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "Result.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/gameover/gameoverbackground.DDS";
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;

	// ---- BGM ----
	const int BGM_NUMBER = 3;                                     // 音の登録番号(0:道中 1:ショット 2:被弾)
	const char* BGM_PATH = "Assets/music/bgm/outgame/gameover.wav";
	const char* BGM_NAME = "gameoverbgm";                         // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)

	// ---- ボタン(0:リトライ 1:次へ) ----
	const int MENU_RETRY = 0;
	const char* MENU_PATH[GameOver::MENU_COUNT] =
	{
		"Assets/sprite/outgame/gameover/retrynoglow.DDS",
		"Assets/sprite/outgame/gameover/nextnoglow.DDS",
	};
	const char* MENU_GLOW_PATH[GameOver::MENU_COUNT] =
	{
		"Assets/sprite/outgame/gameover/retryglow.DDS",
		"Assets/sprite/outgame/gameover/nextglow.DDS",
	};
	const float MENU_WIDTH = 540.0f;        // 元の絵(1080×320)を、半分にした大きさ
	const float MENU_HEIGHT = 160.0f;
	const float MENU_X[GameOver::MENU_COUNT] = { 0.0f, 0.0f };          // ボタンの横の位置(真ん中)
	const float MENU_Y[GameOver::MENU_COUNT] = { -170.0f, -310.0f };   // ボタンの高さ(リトライが上、次へが下)
	const float MENU_FADE_TIME = 0.4f;      // ボタンが、だんだん濃くなって出きるまで
	const float INPUT_WAIT_AFTER = 0.3f;    // ボタンが出始めてから、ボタンを受け付けるまで(撃っていたAボタンで飛ばさないため)

	// ---- 暗転 ----
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 面クリアと同じ黒い絵
	const float FADE_TIME = 0.6f;           // 真っ暗になるまでの時間
	const int BLACK_HOLD_FRAMES = 1;        // 真っ暗な絵を、これだけのフレーム数、画面に出してから、次の画面を作る
	const int LOAD_WAIT_FRAMES = 3;         // 次の画面を作ってから、これだけのフレーム数、暗いまま待つ
}

bool GameOver::Start()
{
	backRender.Init(BACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	backRender.Update();

	overText.Init();

	ButtonMenuSetting menuSetting;
	menuSetting.count = MENU_COUNT;
	menuSetting.paths = MENU_PATH;
	menuSetting.glowPaths = MENU_GLOW_PATH;
	menuSetting.xs = MENU_X;
	menuSetting.ys = MENU_Y;
	menuSetting.width = MENU_WIDTH;
	menuSetting.height = MENU_HEIGHT;
	menuSetting.fadeTime = MENU_FADE_TIME;
	menuSetting.inputWaitTime = INPUT_WAIT_AFTER;
	menuSetting.blinkPeriod = 0.0f;       // 点滅させない(なめらかに光る)
	menuSetting.isSideBySide = false;     // 縦に並ぶ
	menu.Init(menuSetting);

	blackScreen.Init(BLACK_PATH, FADE_TIME, BLACK_HOLD_FRAMES, LOAD_WAIT_FRAMES);

	bgm.Init(BGM_NUMBER, BGM_PATH, BGM_NAME, BGM_VOLUME);
	bgm.Start();

	return true;
}

void GameOver::Update()
{
	float previousTimer = waitTimer;
	waitTimer += g_gameTime->GetFrameDeltaTime();

	// 最初の文字が落ち始めた瞬間に、落ちる音を鳴らす
	float dropTime = overText.GetStartTime();
	if (previousTimer < dropTime && waitTimer >= dropTime)
	{
		SePlayer::Play(enSe_GameOverDrop);
	}

	switch (state)
	{
	case enState_Fall:
		UpdateFall();
		break;
	case enState_Menu:
		UpdateMenu();
		break;
	case enState_FadeOut:
		UpdateFadeOut();
		break;
	case enState_Loading:
		UpdateLoading();
		break;
	}
}

// 文字を落とす。最後の文字が止まったら、ボタンを出す
void GameOver::UpdateFall()
{
	overText.Update(waitTimer);

	if (waitTimer >= overText.GetEndTime())
	{
		state = enState_Menu;
	}
}

// ボタンを出して、選ぶ。Aボタンで決めたら、画面を暗くする
void GameOver::UpdateMenu()
{
	menuTimer += g_gameTime->GetFrameDeltaTime();

	if (menu.Update(menuTimer))
	{
		state = enState_FadeOut;
	}
}

// 画面が真っ暗になったら、決めたことを行う
void GameOver::UpdateFadeOut()
{
	if (blackScreen.UpdateFadeOut())
	{
		Execute();
		state = enState_Loading;   // 自分は、準備が終わるまで消さずに、暗い画面を出し続ける
	}
}

// 次の画面が出るまで、暗い画面を出し続けてから、自分を消す
void GameOver::UpdateLoading()
{
	if (blackScreen.UpdateLoadWait())
	{
		DeleteGO(this);
	}
}

// 選んだことを行う:ゲームを片づけて、リトライならゲームをやり直し、次へならリザルト画面へ進む
void GameOver::Execute()
{
	bgm.Stop();   // ゲームオーバーの曲を止める

	bool isRetry = (menu.GetSelected() == MENU_RETRY);

	if (!isRetry)
	{
		Result::Capture();   // 次へのときだけ、スコアとタイムを、リザルトへ渡す
	}

	Game* game = FindGO<Game>("game");
	if (game != nullptr)
	{
		game->Finish();   // ゲーム中のものを全部消す
	}

	if (isRetry)
	{
		NewGO<Game>(6, "game");   // 一時停止の画面を一番手前に描くため、優先度を大きくしてある(Title と同じ)
	}
	else
	{
		NewGO<Result>(3, "result");   // 暗転の黒い絵を、タイトルなどよりも手前に描くため、優先度を大きくしてある
	}
}

void GameOver::Render(RenderContext& rc)
{
	backRender.Draw(rc);
	overText.Draw(rc);
	menu.Draw(rc);

	// 暗転:いちばん上に黒を重ねる
	blackScreen.Draw(rc);
}