#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "EnemyBullet.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/title/title.DDS";

	// ---- 操作説明の画面 ----
	const char* CONTROLS_PATH = "Assets/sprite/outgame/controls/Controls_Screen.DDS";
	const float CONTROLS_FADE_TIME = 0.25f;   // 出る・閉じるのに、かける時間(秒)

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

	// ---- ロゴ ----
	const char* LOGO_PATH = "Assets/sprite/outgame/title/titlenoglow.DDS";   // 光なし
	const char* LOGO_GLOW_PATH = "Assets/sprite/outgame/title/titleglow.DDS";     // 光あり
	const float LOGO_WIDTH = 1560.0f;
	const float LOGO_HEIGHT = 420.0f;
	const float LOGO_Y = 0.0f;              // ロゴの高さ(画面の中央が0、上がプラス)

	const float SLIDE_START_X = -1740.0f;   // 滑り込みを始める位置(ロゴが画面の左の外に隠れる位置)
	const float SLIDE_TIME = 1.2f;          // 中央に着くまでの時間(秒)
	const float LEAVE_TIME = 0.8f;          // Aボタンのあと、ロゴが右の外へ出きるまでの時間(秒)
	const float LEAVE_END_X = 1740.0f;      // 出ていく先の位置(ロゴが画面の右の外に隠れる位置)

	// ---- ボタン(0:ゲームスタート 1:操作説明) ----
	const char* MENU_PATH[Title::MENU_COUNT] =
	{
		"Assets/sprite/outgame/title/gamestartnoglow.DDS",
		"Assets/sprite/outgame/title/controlsbutton_noglow.DDS",
	};
	const char* MENU_GLOW_PATH[Title::MENU_COUNT] =
	{
		"Assets/sprite/outgame/title/gamestartglow.DDS",
		"Assets/sprite/outgame/title/controlsbuttonglow.DDS",
	};
	const float MENU_WIDTH = 1080.0f;
	const float MENU_HEIGHT = 320.0f;
	const float MENU_Y[Title::MENU_COUNT] = { 80.0f, -200.0f };   // 各ボタンの高さ

	const float MENU_START_X = -1500.0f;    // 流れ始める位置(ボタンが画面の左の外に隠れる位置)
	const float MENU_SLIDE_TIME = 0.9f;     // 1つのボタンが中央に着くまでの時間(秒)
	const float MENU_DELAY = 0.2f;          // 次のボタンが流れ始めるまでの遅れ(秒)
	const float MENU_TOTAL_TIME = MENU_SLIDE_TIME + MENU_DELAY * (Title::MENU_COUNT - 1);   // 全部のボタンが着くまでの時間(秒)

	const float STICK_THRESHOLD = 0.5f;     // スティックを、これ以上倒したら「動かした」とする

	// ---- 光の点滅(ロゴもボタンも共通) ----
	const float BLINK_PERIOD = 2.0f;        // 光が1往復する時間(秒)
	const float MIN_GLOW_ALPHA = 0.1f;      // 一番暗いときの光の濃さ(0.0 で完全に消える)
	const float PI = 3.14159265f;

	const float GLOW_CHANGE_SPEED = 6.0f;   // ボタンの光が、点いたり消えたりする速さ(1秒あたりの濃さの変化量)

	// 最初は速く、終わりに近づくほどゆっくり止まる(t は 0 〜 1)
	float EaseOut(float t)
	{
		return 1.0f - powf(1.0f - t, 3.0f);
	}

	// 最初はゆっくり、だんだん速くなる(t は 0 〜 1)
	float EaseIn(float t)
	{
		return t * t;
	}

	// 光の濃さ:timer が 0 のとき一番暗く、BLINK_PERIOD の半分のとき一番明るい
	float CalcGlowAlpha(float timer)
	{
		float wave = 0.5f - 0.5f * cosf(timer * 2.0f * PI / BLINK_PERIOD);
		return MIN_GLOW_ALPHA + (1.0f - MIN_GLOW_ALPHA) * wave;
	}

	float Clamp01(float value)
	{
		return max(0.0f, min(value, 1.0f));
	}
}

bool Title::Start()
{
	titleRender.Init(BACK_PATH, 1920.0f, 1080.0f);
	titleRender.Update();

	controlsRender.Init(CONTROLS_PATH, 1920.0f, 1080.0f);
	controlsRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	controlsRender.Update();

	blackRender.Init(BLACK_PATH, 1920.0f, 1080.0f);
	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	blackRender.Update();

	// ロゴ:左の外に置いて、光は一番弱くしておく
	logoRender.Init(LOGO_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	logoGlowRender.Init(LOGO_GLOW_PATH, LOGO_WIDTH, LOGO_HEIGHT);
	logoGlowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, MIN_GLOW_ALPHA));
	SetLogoPosition(SLIDE_START_X);

	// ボタン:左の外に置いて、光は消しておく
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Init(MENU_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].Init(MENU_GLOW_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		SetMenuPosition(i, MENU_START_X);
	}

	Game::PreloadSe();   // 効果音を、先に読み込んでおく(ゲーム中に鳴らす瞬間、画面が止まらないように)
	StartBgm();

	return true;
}

void Title::Update()
{
	// ロゴが着いたら、ゲームで使う敵の弾を、少しずつ作っておく(ゲーム中に撃つとき、カクつかないように)
	if (slideTimer >= SLIDE_TIME)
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
	case enState_Controls:
		UpdateControls();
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
	UpdateSlide();
	UpdateBlink();

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		Game::PlaySe(enSe_MenuDecide);
		state = enState_LogoOut;
		leaveStartX = logoX;   // 途中で押されたら、いまの位置から出ていく
	}
}

// ロゴを右の外へ動かす。出きったら、ボタンを流し始める
void Title::UpdateLogoOut()
{
	leaveTimer = min(leaveTimer + g_gameTime->GetFrameDeltaTime(), LEAVE_TIME);
	SetLogoLeavePosition();

	if (leaveTimer >= LEAVE_TIME)
	{
		state = enState_MenuIn;
	}
}

// ボタンを、上から順に少しずつ遅らせて、左から中央へ流す
void Title::UpdateMenuIn()
{
	menuTimer = min(menuTimer + g_gameTime->GetFrameDeltaTime(), MENU_TOTAL_TIME);
	SetMenuSlidePosition();

	// 最後のボタンが着いたら、選べるようにする
	if (menuTimer >= MENU_TOTAL_TIME)
	{
		state = enState_Menu;
	}

	UpdateMenuGlow();
}

// ボタンを選んで、Aボタンで決める
void Title::UpdateMenu()
{
	int move = ReadMenuMove();   // 1フレームに1回だけ読む(min/max の中で呼ぶと、何回も呼ばれてしまう)
	int nextSelected = max(0, min(selected + move, MENU_COUNT - 1));
	if (nextSelected != selected)
	{
		Game::PlaySe(enSe_MenuMove);   // 端で止まって、動かなかったときは鳴らさない
	}
	selected = nextSelected;

	UpdateMenuGlow();

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		if (selected == 0)
		{
			Game::PlaySe(enSe_MenuDecide);
			state = enState_FadeOut;   // 暗くしてから、ゲームを始める
		}
		else
		{
			Game::PlaySe(enSe_MenuDecide);
			isControlsClosing = false;
			state = enState_Controls;   // 操作説明を、ふわっと出す
			return;   // 同じフレームの B ボタンで、すぐ閉じないようにする
		}
	}

	// Bボタンで、ロゴの画面へ戻る
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		Game::PlaySe(enSe_MenuMove);
		state = enState_MenuOut;
	}
}

// 操作説明の画面を、ふわっと出して、A / B ボタンで、ふわっと閉じる。閉じたら、ボタンを選ぶ画面へ戻る
void Title::UpdateControls()
{
	float step = g_gameTime->GetFrameDeltaTime() / CONTROLS_FADE_TIME;

	if (isControlsClosing)
	{
		controlsAlpha = max(controlsAlpha - step, 0.0f);
	}
	else
	{
		controlsAlpha = min(controlsAlpha + step, 1.0f);

		// 出きってから、閉じられるようにする
		if (controlsAlpha >= 1.0f &&
			(g_pad[0]->IsTrigger(enButtonA) || g_pad[0]->IsTrigger(enButtonB)))
		{
			Game::PlaySe(enSe_MenuMove);
			isControlsClosing = true;
		}
	}

	controlsRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, controlsAlpha));
	controlsRender.Update();

	UpdateMenuGlow();   // 後ろのボタンの光は、消えていく

	if (isControlsClosing && controlsAlpha <= 0.0f)
	{
		state = enState_Menu;
	}
}

// ボタンが流れてきた動きを、逆戻しにする(あとから来たボタンが、先に戻る)
void Title::UpdateMenuOut()
{
	menuTimer = max(menuTimer - g_gameTime->GetFrameDeltaTime(), 0.0f);
	SetMenuSlidePosition();

	UpdateMenuGlow();   // 光は消えていく

	// 全部戻ったら、ロゴを戻し始める
	if (menuTimer <= 0.0f)
	{
		state = enState_LogoIn;
		selected = 0;   // 次に開いたときは、ゲームスタートから
	}
}

// ロゴが出ていった動きを、逆戻しにする。戻りきったら、またAボタン待ち
void Title::UpdateLogoIn()
{
	leaveTimer = max(leaveTimer - g_gameTime->GetFrameDeltaTime(), 0.0f);
	SetLogoLeavePosition();

	UpdateBlink();

	if (leaveTimer <= 0.0f)
	{
		state = enState_Logo;
	}
}

// ---------- ロゴ ----------

// ロゴを、画面の左の外から中央へ動かす
void Title::UpdateSlide()
{
	// 着いたあとは、動かさない
	if (slideTimer >= SLIDE_TIME)
	{
		return;
	}

	slideTimer = min(slideTimer + g_gameTime->GetFrameDeltaTime(), SLIDE_TIME);

	float eased = EaseOut(slideTimer / SLIDE_TIME);
	SetLogoPosition(SLIDE_START_X * (1.0f - eased));   // 左の外 → 中央(0)
}

// 光ありのロゴの透明度を、なめらかに上げ下げする(光なし ⇔ 光あり)
void Title::UpdateBlink()
{
	// 滑り込んでいる間は、光らせない(着いてから点滅を始める)
	if (slideTimer < SLIDE_TIME)
	{
		return;
	}

	blinkTimer += g_gameTime->GetFrameDeltaTime();

	logoGlowRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, CalcGlowAlpha(blinkTimer)));
	logoGlowRender.Update();
}

// ロゴを、leaveTimer に合わせた位置に置く(0 で出ていく前、LEAVE_TIME で右の外)
void Title::SetLogoLeavePosition()
{
	float eased = EaseIn(leaveTimer / LEAVE_TIME);
	SetLogoPosition(leaveStartX + (LEAVE_END_X - leaveStartX) * eased);
}

// 光なしと光ありのロゴを、同じ位置に動かす
void Title::SetLogoPosition(float x)
{
	logoX = x;

	Vector3 position(x, LOGO_Y, 0.0f);
	logoRender.SetPosition(position);
	logoRender.Update();
	logoGlowRender.SetPosition(position);
	logoGlowRender.Update();
}

// ---------- ボタン ----------

// ボタン(光なしと光あり)を、横の位置 x に動かす
void Title::SetMenuPosition(int index, float x)
{
	Vector3 position(x, MENU_Y[index], 0.0f);
	menuRender[index].SetPosition(position);
	menuRender[index].Update();
	menuGlowRender[index].SetPosition(position);
	menuGlowRender[index].Update();
}

// ボタンを、menuTimer に合わせた位置に置く(0 で左の外、MENU_TOTAL_TIME で全部中央)
void Title::SetMenuSlidePosition()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		float t = Clamp01((menuTimer - MENU_DELAY * i) / MENU_SLIDE_TIME);
		SetMenuPosition(i, MENU_START_X * (1.0f - EaseOut(t)));
	}
}

// 選んでいるボタンだけ光らせる。濃さを少しずつ目標に近づけて、切り替わりをなめらかにする
// (流れてくる間は、全部消しておく)
void Title::UpdateMenuGlow()
{
	float step = GLOW_CHANGE_SPEED * g_gameTime->GetFrameDeltaTime();

	for (int i = 0; i < MENU_COUNT; i++)
	{
		bool isLit = (state == enState_Menu && i == selected);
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

// 十字キー、または左スティックで、選ぶボタンを動かす向きを読む
int Title::ReadMenuMove()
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

// 画面を暗くする。真っ暗な絵を画面に出してから、ゲームを作り始める
//   ゲームの準備の間は、画面の描き替えが止まる。止まっている画面が、灰色ではなく、暗いままになるようにする
void Title::UpdateFadeOut()
{
	fadeTimer += g_gameTime->GetFrameDeltaTime();
	float alpha = Clamp01(fadeTimer / FADE_TIME);
	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
	blackRender.Update();

	if (alpha < 1.0f)
	{
		return;
	}

	blackFrameCount++;
	if (blackFrameCount > BLACK_HOLD_FRAMES)
	{
		StartGame();
	}
}

// ゲームの準備が終わって、ゲームの最初の絵が出るまで、暗い画面を出し続けてから、タイトルを消す
void Title::UpdateLoading()
{
	loadFrameCount++;
	if (loadFrameCount >= LOAD_WAIT_FRAMES)
	{
		DeleteGO(this);
	}
}

void Title::StartGame()
{
	StopBgm();
	NewGO<Game>(6, "game");   // 一時停止の画面を一番手前に描くため、優先度を大きくしてある
	state = enState_Loading;   // タイトルは、準備が終わるまで消さずに、暗い画面を出し続ける
}

void Title::Render(RenderContext& rc)
{
	titleRender.Draw(rc);

	if (state == enState_Logo || state == enState_LogoOut || state == enState_LogoIn)
	{
		logoRender.Draw(rc);
		logoGlowRender.Draw(rc);   // 光ありを、光なしの上に重ねる
		return;
	}

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Draw(rc);
		menuGlowRender[i].Draw(rc);
	}

	// 操作説明:ボタンの上に重ねる
	if (state == enState_Controls)
	{
		controlsRender.Draw(rc);
	}

	// 暗転:いちばん上に黒を重ねる
	if (state == enState_FadeOut || state == enState_Loading)
	{
		blackRender.Draw(rc);
	}
}