#include "stdafx.h"
#include "GameOver.h"
#include "Game.h"
#include "Title.h"
#include "Result.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/gameover/gameoverbackground.DDS";

	// ---- BGM ----
	const int BGM_NUMBER = 3;                                     // 音の登録番号(0:道中 1:ショット 2:被弾)
	const char* BGM_PATH = "Assets/music/bgm/outgame/gameover.wav";
	const char* BGM_NAME = "gameoverbgm";                         // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)

	void StartBgm()
	{
		g_soundEngine->ResistWaveFileBank(BGM_NUMBER, BGM_PATH);   // 同じ番号は2回目から何もしないので、やり直しても大丈夫

		SoundSource* bgm = NewGO<SoundSource>(0, BGM_NAME);
		bgm->Init(BGM_NUMBER);
		bgm->SetVolume(BGM_VOLUME);
		bgm->Play(true);
	}

	void StopBgm()
	{
		SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
		if (bgm != nullptr)
		{
			DeleteGO(bgm);
		}
	}

	// 文字(G A M E O V E R の順)
	const char* LETTER_PATH[GameOver::LETTER_COUNT] =
	{
		"Assets/sprite/outgame/gameover/gameoverg.DDS",
		"Assets/sprite/outgame/gameover/gameovera.DDS",
		"Assets/sprite/outgame/gameover/gameoverm.DDS",
		"Assets/sprite/outgame/gameover/gameovere.DDS",
		"Assets/sprite/outgame/gameover/gameovero.DDS",
		"Assets/sprite/outgame/gameover/gameoverv.DDS",
		"Assets/sprite/outgame/gameover/gameovere2.DDS",
		"Assets/sprite/outgame/gameover/gameoverr.DDS",
	};

	// ボタン(0:リトライ 1:次へ)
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
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 面クリアと同じ黒い絵

	// ---- 大きさと位置(画面中央が原点、上がプラス) ----
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float LETTER_WIDTH = 255.0f;      // 元の絵(300×320)を、0.85倍にした大きさ
	const float LETTER_HEIGHT = 272.0f;
	const float LETTER_PITCH = 210.0f;      // 文字と文字の間隔
	const int WORD_BREAK_INDEX = 4;         // この番号の文字(O)の前に、すきまを空ける(GAME と OVER の間)
	const float WORD_GAP = 100.0f;          // GAME と OVER の間の、追加のすきま
	const float LETTER_Y = 80.0f;           // 文字が止まる高さ
	const float LETTER_START_Y = SCREEN_HEIGHT * 0.5f + LETTER_HEIGHT * 0.5f + 20.0f;   // 落ち始める高さ(画面の上の外)

	const float MENU_WIDTH = 540.0f;        // 元の絵(1080×320)を、半分にした大きさ
	const float MENU_HEIGHT = 160.0f;
	const float MENU_Y[GameOver::MENU_COUNT] = { -170.0f, -310.0f };   // ボタンの高さ(リトライが上、次へが下)

	// ---- 時間(秒) ----
	const float FIRST_DELAY = 0.3f;         // 出てから、最初の文字が落ち始めるまで
	const float LETTER_INTERVAL = 0.2f;     // 次の文字が落ち始めるまでの間隔
	const float FALL_TIME = 0.7f;           // 1文字が、落ちて、はずんで、止まるまで
	const float LETTERS_DONE_TIME = FIRST_DELAY + LETTER_INTERVAL * (GameOver::LETTER_COUNT - 1) + FALL_TIME;   // 最後の文字が止まる時間
	const float MENU_FADE_TIME = 0.4f;      // ボタンが、だんだん濃くなって出きるまで
	const float INPUT_WAIT_AFTER = 0.3f;    // ボタンが出始めてから、ボタンを受け付けるまで(撃っていたAボタンで飛ばさないため)
	const float GLOW_SPEED = 6.0f;          // 光が変わる速さ(1秒に、濃さがいくつ変わるか)
	const float STICK_THRESHOLD = 0.5f;     // スティックを、この長さ以上倒したら「動かした」とする
	const float FADE_TIME = 0.6f;           // 真っ暗になるまでの時間
	const int BLACK_HOLD_FRAMES = 1;        // 真っ暗な絵を、これだけのフレーム数、画面に出してから、次の画面を作る
	const int LOAD_WAIT_FRAMES = 3;         // 次の画面を作ってから、これだけのフレーム数、暗いまま待つ

	// 落ちて、はずんで止まる動き(t は 0 〜 1。0 のとき 0、1 のとき 1)
	float EaseOutBounce(float t)
	{
		if (t < 1.0f / 2.75f)
		{
			return 7.5625f * t * t;
		}
		if (t < 2.0f / 2.75f)
		{
			t -= 1.5f / 2.75f;
			return 7.5625f * t * t + 0.75f;
		}
		if (t < 2.5f / 2.75f)
		{
			t -= 2.25f / 2.75f;
			return 7.5625f * t * t + 0.9375f;
		}
		t -= 2.625f / 2.75f;
		return 7.5625f * t * t + 0.984375f;
	}

	float Clamp01(float value)
	{
		return max(0.0f, min(value, 1.0f));
	}

	// 文字の、止まる位置の横(番号が大きいほど右。GAME と OVER の間は、すきまを空ける)
	float CalcLetterX(int index)
	{
		float totalWidth = LETTER_PITCH * (GameOver::LETTER_COUNT - 1) + WORD_GAP;
		float x = -totalWidth * 0.5f + LETTER_PITCH * index;
		if (index >= WORD_BREAK_INDEX)
		{
			x += WORD_GAP;
		}
		return x;
	}

	// 絵の透明度を変える
	void SetAlpha(SpriteRender& render, float alpha)
	{
		render.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
		render.Update();
	}
}

bool GameOver::Start()
{
	backRender.Init(BACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	backRender.Update();

	// 文字は、画面の上の外に置いておく
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Init(LETTER_PATH[i], LETTER_WIDTH, LETTER_HEIGHT);
		letterRender[i].SetPosition(Vector3(CalcLetterX(i), LETTER_START_Y, 0.0f));
		letterRender[i].Update();
	}

	// ボタンは、見えない状態で置いておく(位置は動かない)
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Init(MENU_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuRender[i].SetPosition(Vector3(0.0f, MENU_Y[i], 0.0f));
		SetAlpha(menuRender[i], 0.0f);

		menuGlowRender[i].Init(MENU_GLOW_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].SetPosition(Vector3(0.0f, MENU_Y[i], 0.0f));
		SetAlpha(menuGlowRender[i], 0.0f);
	}

	blackRender.Init(BLACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	SetAlpha(blackRender, 0.0f);

	StartBgm();

	return true;
}

void GameOver::Update()
{
	float previousTimer = waitTimer;
	waitTimer += g_gameTime->GetFrameDeltaTime();

	// 最初の文字が落ち始めた瞬間に、落ちる音を鳴らす
	if (previousTimer < FIRST_DELAY && waitTimer >= FIRST_DELAY)
	{
		Game::PlaySe(enSe_GameOverDrop);
	}

	switch (state)
	{
	case enState_Fall:
		UpdateLetters();
		if (waitTimer >= LETTERS_DONE_TIME)
		{
			state = enState_Menu;
		}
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

// 文字を、1文字ずつ時間をずらして、上から落とす
void GameOver::UpdateLetters()
{
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		float startTime = FIRST_DELAY + LETTER_INTERVAL * i;
		float t = Clamp01((waitTimer - startTime) / FALL_TIME);

		float y = LETTER_START_Y + (LETTER_Y - LETTER_START_Y) * EaseOutBounce(t);
		letterRender[i].SetPosition(Vector3(CalcLetterX(i), y, 0.0f));
		letterRender[i].Update();
	}
}

// ボタンをだんだん濃くして出す。出きって少したったら、選べるようになる
void GameOver::UpdateMenu()
{
	menuTimer += g_gameTime->GetFrameDeltaTime();

	float alpha = Clamp01(menuTimer / MENU_FADE_TIME);
	for (int i = 0; i < MENU_COUNT; i++)
	{
		SetAlpha(menuRender[i], alpha);
	}

	UpdateMenuGlow();

	if (menuTimer < INPUT_WAIT_AFTER)
	{
		return;
	}

	int move = ReadMenuMove();   // 1フレームに1回だけ読む(min/max の中で呼ぶと、何回も呼ばれてしまう)
	int nextSelected = max(0, min(selected + move, MENU_COUNT - 1));
	if (nextSelected != selected)
	{
		Game::PlaySe(enSe_MenuMove);   // 端で止まって、動かなかったときは鳴らさない
	}
	selected = nextSelected;

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		state = enState_FadeOut;
	}
}

// 選んでいるボタンだけ、光を濃くする(ほかは薄くする)
void GameOver::UpdateMenuGlow()
{
	float menuAlpha = Clamp01(menuTimer / MENU_FADE_TIME);   // ボタンが出きるまでは、光も一緒に濃くなる
	float step = GLOW_SPEED * g_gameTime->GetFrameDeltaTime();

	for (int i = 0; i < MENU_COUNT; i++)
	{
		float target = (i == selected) ? menuAlpha : 0.0f;
		if (menuGlowAlpha[i] < target)
		{
			menuGlowAlpha[i] = min(menuGlowAlpha[i] + step, target);
		}
		else
		{
			menuGlowAlpha[i] = max(menuGlowAlpha[i] - step, target);
		}
		SetAlpha(menuGlowRender[i], menuGlowAlpha[i]);
	}
}

// 十字キー、または左スティックで、選ぶボタンを動かす向きを読む(Title と同じ操作)
int GameOver::ReadMenuMove()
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

// 画面を暗くする。真っ暗な絵を画面に出してから、次の画面を作り始める
//   次の画面の準備の間は、画面が止まる。止まっている画面が、灰色ではなく、暗いままになるようにする
void GameOver::UpdateFadeOut()
{
	fadeTimer += g_gameTime->GetFrameDeltaTime();
	float alpha = Clamp01(fadeTimer / FADE_TIME);
	SetAlpha(blackRender, alpha);

	if (alpha < 1.0f)
	{
		return;
	}

	blackFrameCount++;
	if (blackFrameCount > BLACK_HOLD_FRAMES)
	{
		Execute();
		state = enState_Loading;   // 自分は、準備が終わるまで消さずに、暗い画面を出し続ける
	}
}

// 次の画面が出るまで、暗い画面を出し続けてから、自分を消す
void GameOver::UpdateLoading()
{
	loadFrameCount++;
	if (loadFrameCount >= LOAD_WAIT_FRAMES)
	{
		DeleteGO(this);
	}
}

// 選んだことを行う:ゲームを片づけて、リトライならゲームをやり直し、次へならリザルト画面へ進む
//   (次へは、リザルト画面を作ったら、リザルトへ進むようにする)
void GameOver::Execute()
{
	StopBgm();   // ゲームオーバーの曲を止める

	if (selected != MENU_RETRY)
	{
		Result::Capture();   // 次へのときだけ、スコアとタイムを、リザルトへ渡す
	}

	Game* game = FindGO<Game>("game");
	if (game != nullptr)
	{
		game->Finish();   // ゲーム中のものを全部消す
	}

	if (selected == MENU_RETRY)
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

	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Draw(rc);
	}

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Draw(rc);
		menuGlowRender[i].Draw(rc);   // 光ありを、光なしの上に重ねる
	}

	// 暗転:いちばん上に黒を重ねる
	blackRender.Draw(rc);
}