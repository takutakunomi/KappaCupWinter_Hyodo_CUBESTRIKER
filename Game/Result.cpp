#include "stdafx.h"
#include "Result.h"
#include "Game.h"
#include "Title.h"
#include "Score.h"
#include "Timer.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/result/resultbackground.DDS";
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;

	// ---- ボタン(0:リトライ 1:次へ) ----
	const int MENU_RETRY = 0;
	const char* MENU_PATH[Result::MENU_COUNT] =
	{
		"Assets/sprite/outgame/result/resultretrynoglow.DDS",
		"Assets/sprite/outgame/result/ResultToTitle_NoGlow.DDS",
	};
	const char* MENU_GLOW_PATH[Result::MENU_COUNT] =
	{
		"Assets/sprite/outgame/result/resultretryglow.DDS",
		"Assets/sprite/outgame/result/ResultToTitle_Glow.DDS",
	};
	const float MENU_WIDTH = 550.0f;        // 元の絵(1100×340)を、半分にした大きさ
	const float MENU_HEIGHT = 170.0f;
	const float MENU_X[Result::MENU_COUNT] = { -300.0f, 300.0f };   // リトライが左、次へが右
	const float MENU_Y[Result::MENU_COUNT] = { -370.0f, -370.0f };
	const float MENU_START = 1.5f;          // スコアが止まってから、ボタンが出始めるまでの時間(秒)
	const float MENU_FADE_TIME = 0.3f;      // ボタンが、だんだん濃くなって出きるまで(出きってから、選べるようになる)
	const float BLINK_PERIOD = 1.0f;        // 光が1回点滅する時間

	// ---- 暗転 ----
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 面クリアと同じ黒い絵
	const float FADE_TIME = 0.6f;           // 真っ暗になるまでの時間
	const int BLACK_HOLD_FRAMES = 1;        // 真っ暗な絵を、これだけのフレーム数、画面に出してから、次の画面を作る
	const int LOAD_WAIT_FRAMES = 3;         // 次の画面を作ってから、これだけのフレーム数、暗いまま待つ
}

int Result::capturedScore = 0;
int Result::capturedSeconds = 0;

void Result::Capture()
{
	Score* score = FindGO<Score>("score");
	Timer* timer = FindGO<Timer>("timer");
	if (score != nullptr && timer != nullptr)
	{
		capturedScore = score->GetScore();
		capturedSeconds = timer->GetSeconds();
	}
}

bool Result::Start()
{
	backRender.Init(BACK_PATH, SCREEN_WIDTH, SCREEN_HEIGHT);
	backRender.Update();

	resultText.Init();
	board.Init(capturedSeconds, capturedScore);
	medal.Init(capturedScore);

	ButtonMenuSetting menuSetting;
	menuSetting.count = MENU_COUNT;
	menuSetting.paths = MENU_PATH;
	menuSetting.glowPaths = MENU_GLOW_PATH;
	menuSetting.xs = MENU_X;
	menuSetting.ys = MENU_Y;
	menuSetting.width = MENU_WIDTH;
	menuSetting.height = MENU_HEIGHT;
	menuSetting.fadeTime = MENU_FADE_TIME;
	menuSetting.inputWaitTime = MENU_FADE_TIME;   // 出きってから、選べるようにする(撃っていたAボタンで飛ばさないため)
	menuSetting.blinkPeriod = BLINK_PERIOD;       // 選んだボタンの光を、点滅させる
	menuSetting.isSideBySide = true;              // 横に並ぶ
	menu.Init(menuSetting);

	blackScreen.Init(BLACK_PATH, FADE_TIME, BLACK_HOLD_FRAMES, LOAD_WAIT_FRAMES);

	return true;
}

void Result::Update()
{
	waitTimer += g_gameTime->GetFrameDeltaTime();

	// 時間は、前の動きが終わったときから数える
	float boardTimer = waitTimer - resultText.GetEndTime();   // 文字が出そろってからの時間
	float medalTimer = boardTimer - board.GetEndTime();       // スコアの数字が止まってからの時間

	Vector3 shake = medal.CalcShake(medalTimer);   // 揺れは、先に決めておく(あとの、位置を決めるところで使う)

	resultText.Update(waitTimer, shake);
	board.Update(boardTimer, shake);
	medal.Update(medalTimer, shake);

	// ボタン:暗くなり始めたあとは、見た目だけ動かして、選ぶことは受け付けない
	bool isDecided = menu.Update(medalTimer - MENU_START, state == enState_Show);
	if (isDecided)
	{
		state = enState_FadeOut;
	}

	UpdateExit();
}

// 画面を暗くして、次の画面を作る。次の画面が出るまで、暗い画面を出し続けてから、自分を消す
//   次の画面の準備の間は、画面が止まる。止まっている画面が、灰色ではなく、暗いままになるようにする
void Result::UpdateExit()
{
	if (state == enState_FadeOut)
	{
		if (blackScreen.UpdateFadeOut())
		{
			Execute();
			state = enState_Loading;   // 自分は、準備が終わるまで消さずに、暗い画面を出し続ける
		}
	}
	else if (state == enState_Loading)
	{
		if (blackScreen.UpdateLoadWait())
		{
			DeleteGO(this);
		}
	}
}

// 選んだことを行う:リトライならゲームをやり直し、次へならタイトルへ(ゲームは、ここへ来る前に片づけてある)
void Result::Execute()
{
	if (menu.GetSelected() == MENU_RETRY)
	{
		NewGO<Game>(6, "game");   // 一時停止の画面を一番手前に描くため、優先度を大きくしてある(Title と同じ)
	}
	else
	{
		NewGO<Title>(0, "title");
	}
}

void Result::Render(RenderContext& rc)
{
	backRender.Draw(rc);
	resultText.Draw(rc);
	board.Draw(rc);
	medal.Draw(rc);
	menu.Draw(rc);

	// 暗転:いちばん上に黒を重ねる(暗くなり始めるまでは、透明)
	if (state != enState_Show)
	{
		blackScreen.Draw(rc);
	}
}