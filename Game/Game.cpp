// 【ファイルの役割】ゲーム中の流れ
//   できること:面の進み方・一時停止・始まりと終わりの暗転
//   つながり:面の進行役(Seaofclouds〜Crimsonsky の6面)・BackGround・PauseMenu と連携する
#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "GameCamera.h"
#include "BackGround.h"
#include "GameUI.h"
#include "Timer.h"
#include "Score.h"
#include "Seaofclouds.h"
#include "Sunsetsky.h"
#include "Stormclouds.h"
#include "Moonlitsky.h"
#include "Floatingruins.h"
#include "Crimsonsky.h"
#include "Laser.h"
#include "Enemy.h"
#include "GameOver.h"
#include "GameClear.h"
#include "StageClear.h"
#include "Result.h"
#include "Title.h"
#include "BossHpBar.h"
#include "BossWarning.h"
#include "EnemyBullet.h"
#include "DefeatEffect.h"

namespace
{
	const char* BGM_NAME = "bgm";   // 流している曲の名前

	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 暗転用の黒い絵
	const float FADE_IN_TIME = 0.8f;   // ゲームの始まりに、明るくなりきるまでの時間(秒)
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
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
	BulletPool::PreloadStep();   // 敵の弾を、ゲームの始めに少しずつ作っておく(撃つときの、カクつきを防ぐ)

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
	if (isPaused)
	{
		pauseMenu.Draw(rc);
	}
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
	case enStage_Sunsetsky:
		stageObject = NewGO<Sunsetsky>(0, "sunsetsky");
		break;
	case enStage_Stormclouds:
		stageObject = NewGO<Stormclouds>(0, "stormclouds");
		break;
	case enStage_Moonlitsky:
		stageObject = NewGO<Moonlitsky>(0, "moonlitsky");
		break;
	case enStage_Floatingruins:
		stageObject = NewGO<Floatingruins>(0, "floatingruins");
		break;
	case enStage_Crimsonsky:
		stageObject = NewGO<Crimsonsky>(0, "crimsonsky");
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

	for (BossWarning* warning : FindGOs<BossWarning>("bosswarning"))
	{
		DeleteGO(warning);   // 「WARNING」の演出の最中に、面が終わったときのため
	}

	for (Enemy* enemy : FindGOs<Enemy>("enemy"))
	{
		DeleteGO(enemy);
	}

	for (Laser* laser : FindGOs<Laser>("laser"))
	{
		DeleteGO(laser);   // 予告線が出ている最中に、面が終わったときのため
	}

	BulletPool::DeactivateAll();   // 弾は使い回すので、消さずに、使い終わりにする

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

// Startボタン(三本線)で、一時停止を開く。開いている間は、メニューの結果に合わせて動く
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

	EnPauseResult result = pauseMenu.Update();
	if (result == enPause_Resume)
	{
		ClosePause();
	}
	else if (result == enPause_ToTitle)
	{
		StartLeaveToTitle();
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
	isPaused = true;
	pauseMenu.Open();
	SePlayer::Play(enSe_Pause);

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
	SePlayer::Play(enSe_Pause);

	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		bgm->Play(true);
	}
}

// 「タイトルへ」を選んだとき:まず画面を暗くする(UpdateLeaveToTitle で、続きを行う)
void Game::StartLeaveToTitle()
{
	SePlayer::Play(enSe_MenuDecide);   // 再開は、一時停止を閉じる音を鳴らすので、ここは、タイトルへのときだけ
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