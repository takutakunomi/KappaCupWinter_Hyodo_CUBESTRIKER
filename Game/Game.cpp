#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "BackGround.h"
#include "GameUI.h"
#include "Timer.h"
#include "Score.h"
#include "Seaofclouds.h"
#include "Enemy.h"
#include "GameOver.h"
#include "GameClear.h"
#include "StageClear.h"
#include "Result.h"
#include "Title.h"
#include "BossHpBar.h"
#include "EnemyBullet.h"
#include "DefeatEffect.h"

namespace
{
	const char* BGM_NAME = "bgm";   // 流している曲の名前

	// ---- 効果音 ----
	// 音の登録番号。0〜7 は、BGM(0:道中 3:ゲームオーバー 4:ゲームクリア 5:タイトル 6:中ボス 7:ボス)と、
	// 自機のショット(1)・被弾(2)で使っているので、効果音は 8 から順に使う
	const int SE_NUMBER_START = 8;

	struct SeInfo
	{
		const char* path;     // 音のファイル
		float volume;         // 音量(0.0〜1.0)
		float minInterval;    // 同じ音を、続けて鳴らさない時間(秒)。連続で鳴ると、うるさくなる音に使う
	};

	// EnSe と同じ順番で書く
	const SeInfo SE_INFO[enSe_Count] =
	{
		{ "Assets/music/se/ingame/enemydefeat.wav",    0.7f, 0.03f },   // 雑魚を倒した
		{ "Assets/music/se/ingame/enemyhit.wav",       0.35f, 0.06f },  // 敵に弾が当たった(連射で鳴るので、間をあける)
		{ "Assets/music/se/outgame/menumove.wav",      0.5f, 0.0f },    // メニューの選択を動かした
		{ "Assets/music/se/outgame/menudecide.wav",    0.6f, 0.0f },    // メニューで決めた
		{ "Assets/music/se/ingame/bossdefeat.wav",     0.8f, 0.0f },    // 中ボス・ボスを倒した
		{ "Assets/music/se/outgame/resultcount.wav",   0.4f, 0.05f },   // リザルトの数字が回る(短い音を、続けて鳴らす)
		{ "Assets/music/se/outgame/resultrank.wav",    0.8f, 0.0f },    // リザルトのメダルを置いた
		{ "Assets/music/se/outgame/gameclearlogo.wav", 0.7f, 0.0f },    // ゲームクリアのロゴが出た
		{ "Assets/music/se/outgame/gameoverdrop.wav",  0.7f, 0.0f },    // ゲームオーバーの文字が落ちる
		{ "Assets/music/se/ingame/stageclear.wav",     0.7f, 0.0f },    // 面クリアの演出
		{ "Assets/music/se/ingame/bossappear.wav",     0.7f, 0.0f },    // 中ボス・ボスが出た
		{ "Assets/music/se/ingame/pause.wav",          0.5f, 0.0f },    // 一時停止を開く・閉じる
	};

	ULONGLONG lastPlayTick[enSe_Count] = {};   // 前に鳴らした時刻(ミリ秒)

	// 音を登録する(同じ番号は2回目から何もしないので、何度呼んでも大丈夫)
	void RegisterSe(EnSe se)
	{
		g_soundEngine->ResistWaveFileBank(SE_NUMBER_START + se, SE_INFO[se].path);
	}

	// ---- 一時停止の画面の絵 ----
	const char* PAUSE_BACK_PATH = "Assets/sprite/ingame/ui/pause/pausebackground.DDS";
	const char* PAUSE_LOGO_PATH = "Assets/sprite/ingame/ui/pause/pausetitlelogo.DDS";
	const char* PAUSE_ITEM_PATH[] =
	{
		"Assets/sprite/ingame/ui/pause/pauseresume.DDS",   // 再開
		"Assets/sprite/ingame/ui/pause/pausetitle.DDS",    // タイトルへ
	};
	const char* PAUSE_ITEM_SELECTED_PATH[] =
	{
		"Assets/sprite/ingame/ui/pause/pauseresumeselected.DDS",
		"Assets/sprite/ingame/ui/pause/pausetitleselected.DDS",
	};

	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 暗転用の黒い絵
	const float FADE_IN_TIME = 0.8f;   // ゲームの始まりに、明るくなりきるまでの時間(秒)

	// ---- 大きさと位置(画面中央が原点。枠の絵に合わせてある) ----
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float LOGO_WIDTH = 318.0f;     // 元の絵(454×146)を、枠の上の帯に入るように小さくした大きさ
	const float LOGO_HEIGHT = 102.0f;
	const float LOGO_Y = 275.0f;
	const float ITEM_WIDTH = 560.0f;
	const float ITEM_HEIGHT = 84.0f;
	const float ITEM_Y[] = { -10.0f, -140.0f };   // 項目の縦の位置(再開、タイトルへ)

	const float STICK_THRESHOLD = 0.5f;   // スティックを、この長さ以上倒したら「動かした」とする
}

bool Game::isPaused = false;

bool Game::Start()
{
	player = NewGO<Player>(0, "player");

	gameCamera = NewGO<GameCamera>(0, "gamecamra");

	CreateBackGround();

	gameUI = NewGO<GameUI>(0, "gameui");

	timer = NewGO<Timer>(0, "timer");

	score = NewGO<Score>(1, "score");

	CreateStageObject();

	// 真っ暗な画面から始める(タイトルの暗転から、つなげるため)。UpdateFadeIn で、だんだん明るくする
	blackRender.Init(BLACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	blackRender.Update();

	return true;
}

void Game::Update()
{
	EnemyBullet::PreloadStep();   // 敵の弾を、ゲームの始めに少しずつ作っておく(撃つときの、カクつきを防ぐ)

	UpdateFadeIn();
	UpdatePause();

	// ライフが0になり、最後の点滅が終わったら、ゲームオーバーにする
	if (!isGameOver && player->GetLife() <= 0 && !player->IsInvincible())
	{
		isGameOver = true;
		NewGO<GameOver>(3, "gameover");
		StopBgm();
	}
}

void Game::Render(RenderContext& rc)
{
	RenderPause(rc);
	RenderBlack(rc);   // いちばん上(一時停止の画面よりも上)
}


// ゲームを終わらせる:ゲーム中のものを全部消して、最後に自分も消える
void Game::Finish()
{
	isPaused = false;   // タイトルへ戻るときも、止まったままにならないように

	DeleteGO(player);
	DeleteGO(gameCamera);
	DeleteGO(gameUI);
	DeleteGO(timer);
	DeleteGO(score);
	ClearStage();

	DeleteGO(this);
}

// いまの面を片づけて、次の面へ進む。最後の面だったら、ゲームクリアにする
void Game::GoToNextStage()
{
	bool isLastStage = (stage + 1 >= enStage_Count);
	if (isLastStage)
	{
		StopBgm();
		NewGO<GameClear>(3, "gameclear");
		return;
	}

	ClearStage();
	stage = static_cast<EnStage>(stage + 1);
	CreateBackGround();
	CreateStageObject();
}

// いまの面の背景を作る
void Game::CreateBackGround()
{
	backGround = NewGO<BackGround>(0, "background");
	backGround->SetStage(stage);   // Start が動く前(NewGO の直後)に、面を決める
}

// いまの面の進行役(敵を出す係)を作る
void Game::CreateStageObject()
{
	switch (stage)
	{
	case enStage_Seaofclouds:
		stageObject = NewGO<Seaofclouds>(0, "seaofclouds");
		break;
	}
}

// いまの面のものを、全部消す(プレイヤーなど、面をまたいで続くものは消さない)
void Game::ClearStage()
{
	StopBgm();

	DeleteGO(backGround);

	if (stageObject != nullptr)
	{
		DeleteGO(stageObject);
		stageObject = nullptr;
	}

	for (BossHpBar* hpBar : FindGOs<BossHpBar>("bosshpbar"))
	{
		DeleteGO(hpBar);
	}

	for (Enemy* enemy : FindGOs<Enemy>("enemy"))
	{
		DeleteGO(enemy);
	}

	EnemyBullet::DeactivateAll();   // 弾は使い回すので、消さずに、使い終わりにする

	for (DefeatEffect* effect : FindGOs<DefeatEffect>("defeateffect"))
	{
		DeleteGO(effect);
	}
}

// BGMを止める(すでに止まっていれば、何もしない)
void Game::StopBgm()
{
	SoundSource* bgm = FindGO<SoundSource>("bgm");
	if (bgm != nullptr)
	{
		DeleteGO(bgm);
	}
}


// ---------- 一時停止 ----------

// 一時停止の画面の絵を読み込んで、位置を決める(動かないので、位置は1回だけ)
void Game::InitPause()
{
	pauseBackRender.Init(PAUSE_BACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	pauseBackRender.Update();

	pauseLogoRender.Init(PAUSE_LOGO_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	pauseLogoRender.SetPosition(Vector3(0.0f, LOGO_Y, 0.0f));
	pauseLogoRender.Update();

	for (int i = 0; i < PAUSE_ITEM_COUNT; i++)
	{
		pauseItemRender[i].Init(PAUSE_ITEM_PATH[i], ITEM_WIDTH, ITEM_HEIGHT);
		pauseItemRender[i].SetPosition(Vector3(0.0f, ITEM_Y[i], 0.0f));
		pauseItemRender[i].Update();

		pauseItemSelectedRender[i].Init(PAUSE_ITEM_SELECTED_PATH[i], ITEM_WIDTH, ITEM_HEIGHT);
		pauseItemSelectedRender[i].SetPosition(Vector3(0.0f, ITEM_Y[i], 0.0f));
		pauseItemSelectedRender[i].Update();
	}
}

// Startボタン(三本線)で、一時停止を開く。開いている間は、メニューを操作する
void Game::UpdatePause()
{
	if (!isPaused)
	{
		if (g_pad[0]->IsTrigger(enButtonStart) && CanPause())
		{
			OpenPause();
		}
		return;
	}

	// 「タイトルへ」を選んだあとは、操作を受け付けない
	if (leaveStep > 0)
	{
		UpdateLeaveToTitle();
		return;
	}

	// Startボタン、またはBボタンで、再開する
	if (g_pad[0]->IsTrigger(enButtonStart) || g_pad[0]->IsTrigger(enButtonB))
	{
		ClosePause();
		return;
	}

	int move = ReadPauseMove();
	if (move != 0)
	{
		pauseSelected = (pauseSelected + move + PAUSE_ITEM_COUNT) % PAUSE_ITEM_COUNT;
		PlaySe(enSe_MenuMove);
	}

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		DecidePause();
	}
}

// ゲームオーバーや、面クリアの演出の最中は、一時停止できない
bool Game::CanPause() const
{
	return !isGameOver
		&& player->GetLife() > 0
		&& FindGO<StageClear>("stageclear") == nullptr
		&& FindGO<GameClear>("gameclear") == nullptr;
}

// 一時停止する(BGMも、その場で止める)
void Game::OpenPause()
{
	// 絵の読み込みは重いので、ゲーム開始のときではなく、初めて一時停止するときに行う(止まっているので、気にならない)
	if (!isPauseLoaded)
	{
		InitPause();
		isPauseLoaded = true;
	}

	isPaused = true;
	pauseSelected = 0;
	wasPauseStickTilted = false;
	PlaySe(enSe_Pause);

	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		bgm->Pause();
	}
}

// 一時停止をやめる(BGMは、止めたところから続ける)
void Game::ClosePause()
{
	isPaused = false;
	PlaySe(enSe_Pause);

	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		bgm->Play(true);
	}
}

// 選んでいる項目を実行する
void Game::DecidePause()
{
	if (pauseSelected == 0)
	{
		ClosePause();   // 再開
		return;
	}

	// タイトルへ:まず画面を暗くする(UpdateLeaveToTitle で、続きを行う)
	PlaySe(enSe_MenuDecide);   // 再開は、一時停止を閉じる音を鳴らすので、ここは、タイトルへのときだけ
	leaveStep = 1;
	blackAlpha = 1.0f;
}

// 「タイトルへ」の続き。タイトルの準備の間は画面が止まるので、止まっている画面が暗くなるように、順番を決めてある
//   1. 暗い画面を出した(前のフレーム) → タイトルを作る(暗い画面は出したまま)
//   2. タイトルの準備が終わった → ゲームを片づける(ここで、タイトルの絵が出る)
void Game::UpdateLeaveToTitle()
{
	if (leaveStep == 1)
	{
		NewGO<Title>(0, "title");
		leaveStep = 2;
		return;
	}

	Finish();
}

// 十字キー、または左スティックで、選ぶ項目を動かす向きを読む(Title と同じ操作)
int Game::ReadPauseMove()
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
	if (isTilted && !wasPauseStickTilted)
	{
		move = (stickY > 0.0f) ? -1 : 1;   // 上に倒すと、上の項目
	}

	wasPauseStickTilted = isTilted;

	return move;
}

// 一時停止の画面を、ゲームの画面の上に重ねて描く
void Game::RenderPause(RenderContext& rc)
{
	if (!isPaused)
	{
		return;
	}

	pauseBackRender.Draw(rc);
	pauseLogoRender.Draw(rc);

	for (int i = 0; i < PAUSE_ITEM_COUNT; i++)
	{
		// 選んでいる項目だけ、光っている絵にする
		if (i == pauseSelected)
		{
			pauseItemSelectedRender[i].Draw(rc);
		}
		else
		{
			pauseItemRender[i].Draw(rc);
		}
	}
}

// ゲームの始まりに、真っ暗な画面から、だんだん明るくする
//   タイトルが残っている間は、真っ暗のまま待つ(準備で画面が止まっている間に、時間が進んでしまわないように)
void Game::UpdateFadeIn()
{
	if (fadeInTimer >= FADE_IN_TIME)
	{
		return;
	}

	if (FindGO<Title>("title") != nullptr || FindGO<GameOver>("gameover") != nullptr || FindGO<Result>("result") != nullptr)
	{
		return;
	}

	fadeInTimer += g_gameTime->GetFrameDeltaTime();
	blackAlpha = 1.0f - min(fadeInTimer / FADE_IN_TIME, 1.0f);
}

// 黒い絵を、いちばん上に重ねて描く(見えないときは、描かない)
void Game::RenderBlack(RenderContext& rc)
{
	if (blackAlpha <= 0.0f)
	{
		return;
	}

	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, blackAlpha));
	blackRender.Update();
	blackRender.Draw(rc);
}

// ---------- 効果音 ----------

// すべての効果音を、先に読み込んでおく
void Game::PreloadSe()
{
	for (int i = 0; i < enSe_Count; i++)
	{
		RegisterSe(static_cast<EnSe>(i));
	}
}

// 効果音を1回鳴らす
void Game::PlaySe(EnSe se)
{
	// 前に鳴らしてから、まだ間をあける時間が過ぎていなければ、鳴らさない
	ULONGLONG now = GetTickCount64();
	if (now - lastPlayTick[se] < static_cast<ULONGLONG>(SE_INFO[se].minInterval * 1000.0f))
	{
		return;
	}
	lastPlayTick[se] = now;

	RegisterSe(se);   // 先に読み込んでいなくても、鳴らせるようにしておく

	SoundSource* sound = NewGO<SoundSource>(0);
	sound->Init(SE_NUMBER_START + se);
	sound->SetVolume(SE_INFO[se].volume);
	sound->Play(false);
}