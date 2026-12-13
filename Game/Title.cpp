#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "EnemyBullet.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/title/title.DDS";

	// ---- 暗転 ----
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";
	const float FADE_TIME = 0.6f;         // 真っ暗になるまでの時間(秒)
	const int BLACK_HOLD_FRAMES = 1;      // 真っ暗な絵を、これだけのフレーム数、画面に出してから、ゲームを作る
	const int LOAD_WAIT_FRAMES = 3;       // ゲームを作ってから、これだけのフレーム数、暗いまま待つ(準備が2回に分かれて重いため)

	// ---- BGM ----
	const int BGM_NUMBER = 5;                                     // 音の登録番号(0:道中 1:ショット 2:被弾 3:ゲームオーバー 4:ゲームクリア)
	const char* BGM_PATH = "Assets/music/bgm/outgame/title.wav";
	const char* BGM_NAME = "titlebgm";                            // 止めるときに探す名前
	const float BGM_VOLUME = 0.5f;                                // 音量(0.0〜1.0)
}

bool Title::Start()
{
	titleRender.Init(BACK_PATH, 1920.0f, 1080.0f);
	titleRender.Update();

	logo.Init();
	menu.Init();
	howToPlay.Init();
	fade.Init(BLACK_PATH, FADE_TIME, BLACK_HOLD_FRAMES, LOAD_WAIT_FRAMES);

	Game::PreloadSe();   // 効果音を、先に読み込んでおく(ゲーム中に鳴らす瞬間、画面が止まらないように)
	StartBgm();

	return true;
}

void Title::Update()
{
	// ロゴが着いたら、ゲームで使う敵の弾を、少しずつ作っておく(ゲーム中に撃つとき、カクつかないように)
	if (logo.IsSlideFinished())
	{
		EnemyBullet::PreloadStep();
	}

	switch (state)
	{
	case enState_Logo:
		UpdateLogo();
		break;
	case enState_LogoOut:
		UpdateLogoOut();
		break;
	case enState_MenuIn:
		UpdateMenuIn();
		break;
	case enState_Menu:
		UpdateMenu();
		break;
	case enState_MenuOut:
		UpdateMenuOut();
		break;
	case enState_LogoIn:
		UpdateLogoIn();
		break;
	case enState_HowToPlay:
		UpdateHowToPlay();
		break;
	case enState_FadeOut:
		UpdateFadeOut();
		break;
	case enState_Loading:
		UpdateLoading();
		break;
	}
}

// ---------- 段階ごとの更新 ----------

// ロゴが出てきて光る。Aボタンで、ロゴを右へ出していく
void Title::UpdateLogo()
{
	logo.UpdateIdle();

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		logo.StartLeave();
		state = enState_LogoOut;
	}
}

// ロゴが右の外へ出きったら、ボタンを流し始める
void Title::UpdateLogoOut()
{
	if (logo.UpdateLeave())
	{
		state = enState_MenuIn;
	}
}

// 最後のボタンが着いたら、選べるようにする
void Title::UpdateMenuIn()
{
	if (menu.UpdateSlideIn())
	{
		state = enState_Menu;
	}
}

// ボタンを選んで、Aボタンで決める
void Title::UpdateMenu()
{
	menu.UpdateSelect();
	menu.UpdateGlow(true);

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);

		if (menu.GetSelected() == 0)
		{
			state = enState_FadeOut;   // 暗くしてから、ゲームを始める
		}
		else
		{
			howToPlay.Open();           // 操作説明を、ふわっと出す
			state = enState_HowToPlay;
		}
		return;   // 同じフレームの B ボタンで、すぐ閉じないようにする
	}

	// Bボタンで、ロゴの画面へ戻る
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		Game::PlaySe(enSe_MenuMove);
		state = enState_MenuOut;
	}
}

// ボタンが全部戻ったら、ロゴを戻し始める
void Title::UpdateMenuOut()
{
	if (menu.UpdateSlideOut())
	{
		state = enState_LogoIn;
	}
}

// ロゴが戻りきったら、またAボタン待ち
void Title::UpdateLogoIn()
{
	if (logo.UpdateReturn())
	{
		state = enState_Logo;
	}
}

// 操作説明が閉じきったら、ボタンを選ぶ画面へ戻る
void Title::UpdateHowToPlay()
{
	menu.UpdateGlow(false);   // 後ろのボタンの光は、消えていく

	if (howToPlay.Update())
	{
		state = enState_Menu;
	}
}

// 画面が真っ暗になったら、ゲームを始める
void Title::UpdateFadeOut()
{
	if (fade.UpdateFadeOut())
	{
		StartGame();
	}
}

// ゲームの準備が終わって、ゲームの最初の絵が出るまで、暗い画面を出し続けてから、タイトルを消す
void Title::UpdateLoading()
{
	if (fade.UpdateLoadWait())
	{
		DeleteGO(this);
	}
}

// ---------- BGM ----------

void Title::StartBgm()
{
	g_soundEngine->ResistWaveFileBank(BGM_NUMBER, BGM_PATH);   // 同じ番号は2回目から何もしないので、タイトルに戻ってきても大丈夫

	SoundSource* bgm = NewGO<SoundSource>(0, BGM_NAME);
	bgm->Init(BGM_NUMBER);
	bgm->SetVolume(BGM_VOLUME);
	bgm->Play(true);
}

void Title::StopBgm()
{
	SoundSource* bgm = FindGO<SoundSource>(BGM_NAME);
	if (bgm != nullptr)
	{
		DeleteGO(bgm);
	}
}

// ---------- ゲームの開始 ----------

void Title::StartGame()
{
	StopBgm();
	NewGO<Game>(6, "game");   // 一時停止の画面を一番手前に描くため、優先度を大きくしてある
	state = enState_Loading;   // タイトルは、準備が終わるまで消さずに、暗い画面を出し続ける
}

// ---------- 描画 ----------

void Title::Render(RenderContext& rc)
{
	titleRender.Draw(rc);

	if (state == enState_Logo || state == enState_LogoOut || state == enState_LogoIn)
	{
		logo.Draw(rc);
		return;
	}

	menu.Draw(rc);

	// 操作説明:ボタンの上に重ねる
	if (state == enState_HowToPlay)
	{
		howToPlay.Draw(rc);
	}

	// 暗転:いちばん上に黒を重ねる
	if (state == enState_FadeOut || state == enState_Loading)
	{
		fade.Draw(rc);
	}
}