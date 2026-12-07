#include "stdafx.h"
#include "GameClear.h"
#include "Game.h"
#include "Result.h"

namespace
{
	const char* SPRITE_PATH = "Assets/sprite/outgame/gameclear/gameclearbackground.DDS";
	const char* LOGO_PATH = "Assets/sprite/outgame/gameclear/gameclearlogo.DDS";
	const char* NEXT_PATH = "Assets/sprite/outgame/gameclear/clearnextnoglow.DDS";
	const char* NEXT_GLOW_PATH = "Assets/sprite/outgame/gameclear/clearnextglow.DDS";
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float LOGO_WIDTH = 1408.0f;    // 元の絵(1760×620)を、0.8倍にした大きさ
	const float LOGO_HEIGHT = 496.0f;
	const float LOGO_Y = 100.0f;         // ロゴの高さ(画面中央が原点、上がプラス)
	const float NEXT_WIDTH = 550.0f;     // 元の絵(1100×340)を、半分にした大きさ
	const float NEXT_HEIGHT = 170.0f;
	const float NEXT_Y = -340.0f;        // 「次へ」ボタンの高さ

	// ---- ロゴの動き(秒) ----
	const float POP_START_SCALE = 0.2f;  // 出始めの、小さい大きさ
	const float POP_GROW_TIME = 0.2f;    // 小さい大きさから、1.1倍まで大きくなる時間
	const float POP_SETTLE_TIME = 0.1f;  // 1.1倍から、1.0倍に戻る時間(合わせて0.3秒)
	const float POP_MAX_SCALE = 1.1f;
	const float POP_TIME = POP_GROW_TIME + POP_SETTLE_TIME;
	const float BOB_FADE_TIME = 0.5f;    // 揺れが、0から本来の大きさになるまでの時間(急に動き出さないため)
	const float BOB_HEIGHT = 12.0f;      // 揺れの大きさ(上下に、この距離まで)
	const float BOB_PERIOD = 2.4f;       // 1往復にかかる時間(ゆっくり)
	const float PI = 3.14159265f;

	// ---- 「次へ」ボタン ----
	const float NEXT_START = 1.0f;       // ボタンが出始める時間
	const float NEXT_FADE_TIME = 0.3f;   // ボタンが、だんだん濃くなって出きるまで
	const float BLINK_PERIOD = 1.0f;     // 光が1回点滅する時間

	float Clamp01(float value)
	{
		return max(0.0f, min(value, 1.0f));
	}

	// 最初は速く、だんだん遅くなる(t は 0 〜 1)
	float EaseOutCubic(float t)
	{
		return 1.0f - powf(1.0f - t, 3.0f);
	}

	// ロゴが出てからの時間 t(秒)から、大きさを求める:小さい → 1.1倍 → 1.0倍
	float CalcPopScale(float t)
	{
		if (t < POP_GROW_TIME)
		{
			return POP_START_SCALE + (POP_MAX_SCALE - POP_START_SCALE) * EaseOutCubic(t / POP_GROW_TIME);
		}
		if (t < POP_TIME)
		{
			return POP_MAX_SCALE - (POP_MAX_SCALE - 1.0f) * EaseOutCubic((t - POP_GROW_TIME) / POP_SETTLE_TIME);
		}
		return 1.0f;
	}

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
	logoRender.Init(LOGO_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	nextRender.Init(NEXT_PATH, NEXT_WIDTH, NEXT_HEIGHT);
	nextGlowRender.Init(NEXT_GLOW_PATH, NEXT_WIDTH, NEXT_HEIGHT);
	nextRender.SetPosition(Vector3(0.0f, NEXT_Y, 0.0f));
	nextGlowRender.SetPosition(Vector3(0.0f, NEXT_Y, 0.0f));
	StartBgm();
	Game::PlaySe(enSe_GameClearLogo);   // ロゴが「パッ」と出る瞬間
	return true;
}

void GameClear::Update()
{
	waitTimer += g_gameTime->GetFrameDeltaTime();
	UpdateLogo();
	UpdateNext();

	// ボタンが出きるまでは、受け付けない(撃っていたAボタンで飛ばさないため)
	if (nextAlpha >= 1.0f && g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		GoToResult();
	}
}

// ロゴを「パッ」と出して、そのあと、ゆっくり上下に揺らし続ける
void GameClear::UpdateLogo()
{
	float scale = CalcPopScale(waitTimer);

	// 揺れ:出きったあとから、だんだん大きくする
	float bobTime = waitTimer - POP_TIME;
	float bobRate = max(0.0f, min(bobTime / BOB_FADE_TIME, 1.0f));
	float bobY = BOB_HEIGHT * bobRate * sinf(2.0f * PI * bobTime / BOB_PERIOD);

	logoRender.SetPosition(Vector3(0.0f, LOGO_Y + bobY, 0.0f));
	logoRender.SetScale(Vector3(scale, scale, 1.0f));
	logoRender.Update();
}

// 「次へ」ボタンを、だんだん濃くして出す。出きったら、光を点滅させる
void GameClear::UpdateNext()
{
	nextAlpha = Clamp01((waitTimer - NEXT_START) / NEXT_FADE_TIME);

	float blinkTime = max(0.0f, waitTimer - NEXT_START);
	float glowAlpha = nextAlpha * (0.5f + 0.5f * sinf(2.0f * PI * blinkTime / BLINK_PERIOD));

	nextRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, nextAlpha));
	nextGlowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, glowAlpha));
	nextRender.Update();
	nextGlowRender.Update();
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
	logoRender.Draw(rc);

	if (nextAlpha > 0.0f)
	{
		nextRender.Draw(rc);
		nextGlowRender.Draw(rc);
	}
}