#include "stdafx.h"
#include "GameClear.h"
#include "Game.h"
#include "Result.h"

namespace
{
	const char* SPRITE_PATH = "Assets/sprite/outgame/gameclear/gameclearbackground.DDS";
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;

	// ---- 「次へ」ボタン ----
	const char* NEXT_PATH = "Assets/sprite/outgame/gameclear/clearnextnoglow.DDS";
	const char* NEXT_GLOW_PATH = "Assets/sprite/outgame/gameclear/clearnextglow.DDS";
	const float NEXT_WIDTH = 550.0f;     // 元の絵(1100×340)を、半分にした大きさ
	const float NEXT_HEIGHT = 170.0f;
	const float NEXT_Y = -340.0f;        // 「次へ」ボタンの高さ
	const float NEXT_START = 1.0f;       // ボタンが出始める時間
	const float NEXT_FADE_TIME = 0.3f;   // ボタンが、だんだん濃くなって出きるまで
	const float BLINK_PERIOD = 1.0f;     // 光が1回点滅する時間

	// ---- BGM ----
	const int BGM_NUMBER = 4;                                     // 音の登録番号(0:道中 1:ショット 2:被弾 3:ゲームオーバー)
	const char* BGM_PATH = "Assets/music/bgm/outgame/gameclear.wav";
	const char* BGM_NAME = "gameclearbgm";                        // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)
}

bool GameClear::Start()
{
	spriteRender.Init(SPRITE_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	spriteRender.Update();

	clearText.Init();
	nextButton.Init(NEXT_PATH, NEXT_GLOW_PATH, NEXT_WIDTH, NEXT_HEIGHT, Vector3(0.0f, NEXT_Y, 0.0f),
		NEXT_START, NEXT_FADE_TIME, BLINK_PERIOD);

	StartBgm();
	Game::PlaySe(enSe_GameClearLogo);   // 文字が「パッ」と出る瞬間
	return true;
}

void GameClear::Update()
{
	waitTimer += g_gameTime->GetFrameDeltaTime();
	clearText.Update(waitTimer);
	nextButton.Update(waitTimer);

	// ボタンが出きるまでは、受け付けない(撃っていたAボタンで飛ばさないため)
	if (nextButton.IsReady() && g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		GoToResult();
	}
}

void GameClear::StartBgm()
{
	g_soundEngine->ResistWaveFileBank(BGM_NUMBER, BGM_PATH);   // 同じ番号は2回目から何もしないので、やり直しても大丈夫

	SoundSource* bgm = NewGO<SoundSource>(0, BGM_NAME);
	bgm->Init(BGM_NUMBER);
	bgm->SetVolume(BGM_VOLUME);
	bgm->Play(true);
}

void GameClear::StopBgm()
{
	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		DeleteGO(bgm);
	}
}

void GameClear::GoToResult()
{
	StopBgm();
	Result::Capture();   // スコアとタイムを、リザルトへ渡す

	Game* game = FindGO<Game>("game");
	if (game != nullptr)
	{
		game->Finish();   // ゲーム中のものを全部消す
	}

	NewGO<Result>(3, "result");
	DeleteGO(this);
}

void GameClear::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
	clearText.Draw(rc);
	nextButton.Draw(rc);
}