#include "stdafx.h"
#include "Result.h"
#include "Game.h"
#include "Title.h"
#include "Score.h"
#include "Timer.h"

namespace
{
	const char* BACK_PATH = "Assets/sprite/outgame/result/resultbackground.DDS";
	const char* RIBBON_PATH = "Assets/sprite/outgame/result/resultribbon.DDS";

	// 文字(R E S U L T の順)
	const char* LETTER_PATH[Result::LETTER_COUNT] =
	{
		"Assets/sprite/outgame/result/resultr.DDS",
		"Assets/sprite/outgame/result/resulte.DDS",
		"Assets/sprite/outgame/result/results.DDS",
		"Assets/sprite/outgame/result/resultu.DDS",
		"Assets/sprite/outgame/result/resultl.DDS",
		"Assets/sprite/outgame/result/resultt.DDS",
	};

	// ---- 大きさと位置(画面中央が原点、上がプラス) ----
	const float SCREEN_WIDTH = 1920.0f;
	const float SCREEN_HEIGHT = 1080.0f;
	const float RIBBON_WIDTH = 1280.0f;     // 元の絵(1600×300)を、0.8倍にした大きさ
	const float RIBBON_HEIGHT = 240.0f;
	const float RIBBON_Y = 330.0f;          // リボンと文字の高さ
	const float LETTER_WIDTH = 224.0f;      // 元の絵(320×360)を、0.7倍にした大きさ
	const float LETTER_HEIGHT = 252.0f;
	const float LETTER_PITCH = 155.0f;      // 文字と文字の間隔

	// ---- 動き(秒) ----
	const float RIBBON_TIME = 0.2f;         // リボンが、横幅0から本来の幅まで広がる時間
	const float LETTER_INTERVAL = 0.08f;    // 次の文字が出るまでの遅れ
	const float POP_GROW_TIME = 0.12f;      // 文字が、大きさ0から最大まで、一気に大きくなる時間
	const float POP_SETTLE_TIME = 0.08f;    // 最大から、本来の大きさへ戻る時間
	const float POP_MAX_SCALE = 1.2f;       // 弾んだときの、一番大きいときの倍率
	const float POP_TIME = POP_GROW_TIME + POP_SETTLE_TIME;

	// 全部出そろってからの、上下の揺れ
	const float BOB_START = RIBBON_TIME + LETTER_INTERVAL * (Result::LETTER_COUNT - 1) + POP_TIME;   // 最後の文字が出そろう時間
	const float BOB_FADE_TIME = 0.5f;       // 揺れが、0から本来の大きさになるまでの時間(急に動き出さないため)
	const float BOB_HEIGHT = 10.0f;         // 揺れの大きさ(上下に、この距離まで)
	const float BOB_PERIOD = 1.6f;          // 1往復にかかる時間
	const float BOB_PHASE_STEP = 0.7f;      // 文字ごとの、揺れのずれ(ラジアン)

	// ---- タイムとスコア(0:タイム 1:スコア。時間は、文字が出そろったときから数える) ----
	const char* PANEL_PATH[Result::PANEL_COUNT] =
	{
		"Assets/sprite/outgame/result/resulttimepanel.DDS",
		"Assets/sprite/outgame/result/resultscorepanel.DDS",
	};
	const float PANEL_WIDTH = 832.0f;       // 元の絵(1040×250)を、0.8倍にした大きさ
	const float PANEL_HEIGHT = 200.0f;
	const float PANEL_Y[Result::PANEL_COUNT] = { 80.0f, -130.0f };
	const float PANEL_START_X[Result::PANEL_COUNT] = { -1400.0f, 1400.0f };   // 滑り込む前の、画面の外の位置(タイムは左、スコアは右)
	const float PANEL_START[Result::PANEL_COUNT] = { 0.0f, 0.15f };           // 滑り込み始める時間
	const float PANEL_SLIDE_TIME = 0.5f;    // 滑り込む時間(少し行き過ぎてから戻る)
	const float NUMBER_X = 128.0f;          // 数字の位置:枠の右側の、暗い部分の真ん中
	const float NUMBER_OFFSET_Y = 9.0f;
	const float NUMBER_SCALE = 2.0f;        // 数字の大きさ
	const float DIGIT_WIDTH = 22.0f;        // フォント(myfile.spritefont)の、数字1つ分の幅
	const float GLYPH_CENTER_Y = 19.5f;     // フォントの、数字の真ん中の高さ(行の上から)
	const float COUNT_START[Result::PANEL_COUNT] = { 0.6f, 1.5f };   // 数字が数え上がり始める時間
	const float COUNT_TIME[Result::PANEL_COUNT] = { 0.8f, 1.2f };    // 数え上がる時間
	const float FINISH_START = 2.8f;        // 数字が止まった瞬間に、「バン」と弾ませる
	const float FINISH_GROW_TIME = 0.1f;
	const float FINISH_SETTLE_TIME = 0.15f;
	const float SCORE_STOP_TIME = COUNT_START[1] + COUNT_TIME[1];   // スコアの数字が止まる時間(ランクの動きは、ここから数える)

	const float PI = 3.14159265f;

	float Clamp01(float value)
	{
		return max(0.0f, min(value, 1.0f));
	}

	// 最初は速く、だんだん遅くなる(t は 0 〜 1)
	float EaseOutCubic(float t)
	{
		return 1.0f - powf(1.0f - t, 3.0f);
	}

	// 弾む大きさ:from → 1.2倍 → 1.0倍(t は弾み始めてからの秒数。始まる前は from)
	float CalcPopScale(float t, float from, float growTime, float settleTime)
	{
		if (t <= 0.0f)
		{
			return from;
		}
		if (t < growTime)
		{
			return from + (POP_MAX_SCALE - from) * EaseOutCubic(t / growTime);
		}
		if (t < growTime + settleTime)
		{
			return POP_MAX_SCALE - (POP_MAX_SCALE - 1.0f) * EaseOutCubic((t - growTime) / settleTime);
		}
		return 1.0f;
	}

	// 少し行き過ぎてから戻る(t は 0 〜 1)
	float EaseOutBack(float t)
	{
		const float OVERSHOOT = 1.70158f;
		float u = t - 1.0f;
		return 1.0f + (OVERSHOOT + 1.0f) * u * u * u + OVERSHOOT * u * u;
	}

	// 桁の数(0 のときも1桁)
	int CountDigits(int value)
	{
		int digits = 1;
		for (int rest = value; rest >= 10; rest /= 10)
		{
			digits++;
		}
		return digits;
	}

	// 1の位から順に、1桁ずつ回して止める。rate は 0 〜 1(数え上げ全体の進み具合)
	//   1つの桁は、0 1 2 … 9 0 と回って、止まる数字で止まる。止まったら、次の位(10の位、100の位…)が回り始める
	int CalcRollingValue(int target, int digitCount, float rate)
	{
		float slot = 1.0f / digitCount;   // 1つの桁が回っている時間の割合
		int value = 0;
		int unit = 1;
		int rest = target;

		for (int place = 0; place < digitCount; place++)
		{
			int finalDigit = rest % 10;
			rest /= 10;

			float progress = Clamp01((rate - slot * place) / slot);
			int digit = finalDigit;
			if (progress < 1.0f)
			{
				digit = static_cast<int>(progress * (10 + finalDigit + 1)) % 10;   // 一周(0〜9)して、止まる数字まで進む
			}
			value += digit * unit;
			unit *= 10;
		}
		return value;
	}

	// 文字の、止まる位置の横
	float CalcLetterX(int index)
	{
		return (index - (Result::LETTER_COUNT - 1) * 0.5f) * LETTER_PITCH;
	}

	// ---- ランク(点数が、この値以上なら、そのランク。上から順に調べる) ----
	const int RANK_COUNT = 4;
	const int RANK_MIN_SCORE[RANK_COUNT] = { 12000, 9000, 6000, 0 };   // S A B C
	const char* RANK_PATH[RANK_COUNT] =
	{
		"Assets/sprite/outgame/result/ranks.DDS",
		"Assets/sprite/outgame/result/ranka.DDS",
		"Assets/sprite/outgame/result/rankb.DDS",
		"Assets/sprite/outgame/result/rankc.DDS",
	};

	// ---- メダル(画面中央が原点、上がプラス) ----
	const float MEDAL_SIZE = 330.0f;        // 元の絵(440×440)を、0.75倍にした大きさ
	const float MEDAL_X = 640.0f;           // 枠の右側
	const float MEDAL_Y = -25.0f;

	// ---- 動き(スコアが止まってからの秒数) ----
	const float MEDAL_START = 0.5f;         // 上からハンコを押すように、ドンと置く
	const float MEDAL_DROP_TIME = 0.15f;    // 大きく半透明な状態から、1倍までくっきりする時間
	const float MEDAL_DROP_SCALE = 2.0f;
	const float MEDAL_DROP_ALPHA = 0.5f;
	const float LAND_TIME = MEDAL_START + MEDAL_DROP_TIME;   // 置いた瞬間
	const float SHAKE_TIME = 0.1f;          // 置いた瞬間から、画面が揺れる時間
	const float SHAKE_POWER = 8.0f;         // 揺れの大きさ(ピクセル)
	const float SHAKE_SPEED = 45.0f;        // 揺れの速さ
	const float BOUNCE_GROW_TIME = 0.075f;  // 置いたあと、1.1倍まで大きくなる時間
	const float BOUNCE_SETTLE_TIME = 0.075f;   // 1.1倍から1.0倍へ戻る時間
	const float BOUNCE_MAX_SCALE = 1.1f;
	const float MENU_START = 1.5f;          // ボタンが出始める時間
	const float MENU_FADE_TIME = 0.3f;      // ボタンが、だんだん濃くなって出きるまで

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
	const float MENU_Y = -370.0f;
	const float BLINK_PERIOD = 1.0f;        // 光が1回点滅する時間
	const char* BLACK_PATH = "Assets/sprite/ingame/ui/stageclear/black.dds";   // 面クリアと同じ黒い絵
	const float FADE_TIME = 0.6f;           // 真っ暗になるまでの時間
	const int BLACK_HOLD_FRAMES = 1;        // 真っ暗になってから、次の画面を作り始めるまで、何フレーム待つか(黒い絵を、確実に画面に出すため)
	const int LOAD_WAIT_FRAMES = 3;         // 次の画面を作ったあと、何フレーム、黒い絵を出し続けるか(準備で画面が止まっても、暗いままにするため)
	const float STICK_THRESHOLD = 0.5f;     // スティックを、この長さ以上倒したら「動かした」とする

	// 点数から、ランクの番号(0:S 1:A 2:B 3:C)を求める
	int CalcRank(int score)
	{
		for (int i = 0; i < RANK_COUNT - 1; i++)
		{
			if (score >= RANK_MIN_SCORE[i])
			{
				return i;
			}
		}
		return RANK_COUNT - 1;
	}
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
	ribbonRender.Init(RIBBON_PATH, RIBBON_WIDTH, RIBBON_HEIGHT);
	ribbonRender.SetPosition(Vector3(0.0f, RIBBON_Y, 0.0f));
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Init(LETTER_PATH[i], LETTER_WIDTH, LETTER_HEIGHT);
	}

	for (int i = 0; i < PANEL_COUNT; i++)
	{
		panelRender[i].Init(PANEL_PATH[i], PANEL_WIDTH, PANEL_HEIGHT);

		numberFont[i].SetColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	}

	InitRank();
	return true;
}

void Result::Update()
{
	float previousRankTimer = rankTimer;
	waitTimer += g_gameTime->GetFrameDeltaTime();
	panelTimer = waitTimer - BOB_START;          // 文字が出そろってからの時間
	rankTimer = panelTimer - SCORE_STOP_TIME;    // スコアの数字が止まってからの時間

	// メダルを置いた瞬間に、音を鳴らす
	if (previousRankTimer < LAND_TIME && rankTimer >= LAND_TIME)
	{
		Game::PlaySe(enSe_ResultRank);
	}

	UpdateShake();   // 揺れは、先に決めておく(あとの、位置を決めるところで使う)
	UpdateRibbon();
	UpdateLetters();
	UpdatePanels();
	UpdateNumbers();
	UpdateMedal();
	UpdateMenu();
	UpdateExit();
}

// リボンを、真ん中から左右へ「シュッ」と広げる(横の長さだけを変える)
void Result::UpdateRibbon()
{
	ribbonScale = EaseOutCubic(Clamp01(waitTimer / RIBBON_TIME));
	ribbonRender.SetPosition(Vector3(shakeOffset.x, RIBBON_Y + shakeOffset.y, 0.0f));
	ribbonRender.SetScale(Vector3(ribbonScale, 1.0f, 1.0f));
	ribbonRender.Update();
}

// リボンが広がったあと、文字を左から順に弾ませて出す。出そろったら、上下に揺らし続ける
void Result::UpdateLetters()
{
	float bobTime = waitTimer - BOB_START;
	float bobRate = Clamp01(bobTime / BOB_FADE_TIME);

	for (int i = 0; i < LETTER_COUNT; i++)
	{
		float startTime = RIBBON_TIME + LETTER_INTERVAL * i;
		letterScale[i] = CalcPopScale(waitTimer - startTime, 0.0f, POP_GROW_TIME, POP_SETTLE_TIME);

		// 揺れ:文字ごとに、位相をずらす(揺れ始める前は、bobRate が 0 なので動かない)
		float bobY = BOB_HEIGHT * bobRate * sinf(2.0f * PI * bobTime / BOB_PERIOD - BOB_PHASE_STEP * i);

		letterRender[i].SetPosition(Vector3(CalcLetterX(i) + shakeOffset.x, RIBBON_Y + bobY + shakeOffset.y, 0.0f));
		letterRender[i].SetScale(Vector3(letterScale[i], letterScale[i], 1.0f));
		letterRender[i].Update();
	}
}

// 文字が出そろったあと、枠を、左右から、少し行き過ぎて戻りながら滑り込ませる
void Result::UpdatePanels()
{
	for (int i = 0; i < PANEL_COUNT; i++)
	{
		float rate = EaseOutBack(Clamp01((panelTimer - PANEL_START[i]) / PANEL_SLIDE_TIME));
		panelRender[i].SetPosition(Vector3(PANEL_START_X[i] * (1.0f - rate) + shakeOffset.x, PANEL_Y[i] + shakeOffset.y, 0.0f));
		panelRender[i].Update();
	}
}

// 数字を、1の位から順に回して止める。全部止まった瞬間に、「バン」と大きくする
void Result::UpdateNumbers()
{
	const int target[PANEL_COUNT] = { capturedSeconds, capturedScore };
	for (int i = 0; i < PANEL_COUNT; i++)
	{
		int digitCount = CountDigits(target[i]);
		float rate = Clamp01((panelTimer - COUNT_START[i]) / COUNT_TIME[i]);
		int value = CalcRollingValue(target[i], digitCount, rate);
		int shownDigits = min(digitCount, static_cast<int>(rate * digitCount) + 1);   // 回り始めた桁まで出す(上の桁は、回り始めるまで出さない)
		int key = value * 10 + shownDigits;   // 数字か、桁の数が変わったときだけ、文字を作り直す
		if (panelTimer >= COUNT_START[i] && key != shownNumber[i])
		{
			shownNumber[i] = key;
			Game::PlaySe(enSe_ResultCount);   // 数字が変わるたびに鳴らす(鳴らす間隔は、Game.cpp の SE_INFO で決めている)
			wchar_t text[16];
			swprintf_s(text, 16, L"%0*d", shownDigits, value);
			numberFont[i].SetText(text);
			// 数字の真ん中を基準にする(エンジンは、基準を、文字の中の位置(ピクセル)で受け取る。高さは上下が逆)
			numberFont[i].SetPivot(Vector2(wcslen(text) * DIGIT_WIDTH * 0.5f, 1.0f - GLYPH_CENTER_Y));
		}
		numberFont[i].SetPosition(Vector3(NUMBER_X + shakeOffset.x, PANEL_Y[i] + NUMBER_OFFSET_Y + shakeOffset.y, 0.0f));
		numberFont[i].SetScale(NUMBER_SCALE * CalcPopScale(panelTimer - FINISH_START, 1.0f, FINISH_GROW_TIME, FINISH_SETTLE_TIME));
	}
}

void Result::Render(RenderContext& rc)
{
	backRender.Draw(rc);

	// 大きさ0のものは、描かない(まだ出ていない)
	if (ribbonScale > 0.0f)
	{
		ribbonRender.Draw(rc);
	}

	for (int i = 0; i < LETTER_COUNT; i++)
	{
		if (letterScale[i] > 0.0f)
		{
			letterRender[i].Draw(rc);
		}
	}

	for (int i = 0; i < PANEL_COUNT; i++)
	{
		if (panelTimer >= PANEL_START[i])
		{
			panelRender[i].Draw(rc);
		}
		if (shownNumber[i] >= 0)
		{
			numberFont[i].Draw(rc);
		}
	}

	RenderRank(rc);
}

void Result::InitRank()
{
	blackRender.Init(BLACK_PATH, 1920.0f, 1080.0f);
	blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
	blackRender.Update();

	medalRender.Init(RANK_PATH[CalcRank(capturedScore)], MEDAL_SIZE, MEDAL_SIZE);

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuRender[i].Init(MENU_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuRender[i].SetPosition(Vector3(MENU_X[i], MENU_Y, 0.0f));
		menuGlowRender[i].Init(MENU_GLOW_PATH[i], MENU_WIDTH, MENU_HEIGHT);
		menuGlowRender[i].SetPosition(Vector3(MENU_X[i], MENU_Y, 0.0f));
	}
}

// メダルを置いた瞬間から、短い間だけ、画面を小さく揺らす(だんだん弱くなる)
void Result::UpdateShake()
{
	float t = rankTimer - LAND_TIME;
	float power = (t > 0.0f && t < SHAKE_TIME) ? SHAKE_POWER * (1.0f - t / SHAKE_TIME) : 0.0f;

	shakeOffset = Vector3(power * sinf(2.0f * PI * SHAKE_SPEED * t), power * cosf(2.0f * PI * SHAKE_SPEED * 1.3f * t), 0.0f);
}

// メダルを、大きく半透明な状態から、1倍まで縮めながら置く。置いたあと、少し弾ませる
void Result::UpdateMedal()
{
	float dropRate = EaseOutCubic(Clamp01((rankTimer - MEDAL_START) / MEDAL_DROP_TIME));
	float bounceTime = rankTimer - LAND_TIME;

	medalScale = MEDAL_DROP_SCALE + (1.0f - MEDAL_DROP_SCALE) * dropRate;
	if (bounceTime > 0.0f && bounceTime < BOUNCE_GROW_TIME)
	{
		medalScale = 1.0f + (BOUNCE_MAX_SCALE - 1.0f) * EaseOutCubic(bounceTime / BOUNCE_GROW_TIME);
	}
	else if (bounceTime >= BOUNCE_GROW_TIME && bounceTime < BOUNCE_GROW_TIME + BOUNCE_SETTLE_TIME)
	{
		medalScale = BOUNCE_MAX_SCALE - (BOUNCE_MAX_SCALE - 1.0f) * EaseOutCubic((bounceTime - BOUNCE_GROW_TIME) / BOUNCE_SETTLE_TIME);
	}

	if (rankTimer < MEDAL_START)
	{
		medalScale = 0.0f;   // まだ出さない
	}

	medalRender.SetPosition(Vector3(MEDAL_X + shakeOffset.x, MEDAL_Y + shakeOffset.y, 0.0f));
	medalRender.SetScale(Vector3(medalScale, medalScale, 1.0f));
	medalRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, MEDAL_DROP_ALPHA + (1.0f - MEDAL_DROP_ALPHA) * dropRate));
	medalRender.Update();
}

// ボタンを、だんだん濃くして出す。選んでいるボタンの光だけ、点滅させる。出きってから、選べるようにする
void Result::UpdateMenu()
{
	menuAlpha = Clamp01((rankTimer - MENU_START) / MENU_FADE_TIME);
	float blink = 0.5f + 0.5f * sinf(2.0f * PI * max(0.0f, rankTimer - MENU_START) / BLINK_PERIOD);

	for (int i = 0; i < MENU_COUNT; i++)
	{
		float glowAlpha = (i == selected) ? menuAlpha * blink : 0.0f;
		menuRender[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, menuAlpha));
		menuGlowRender[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, glowAlpha));
		menuRender[i].Update();
		menuGlowRender[i].Update();
	}

	if (menuAlpha < 1.0f || exitState != enExit_None)
	{
		return;   // 出きるまでは、受け付けない(撃っていたAボタンで飛ばさないため)。暗くなり始めたあとも、受け付けない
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
		exitState = enExit_FadeOut;
	}
}

// 十字キー、または左スティックで、選ぶボタンを動かす向きを読む(GameOver と同じ操作。ボタンが左右に並ぶので、左右で動かす)
int Result::ReadMenuMove()
{
	if (g_pad[0]->IsTrigger(enButtonLeft))
	{
		return -1;
	}
	if (g_pad[0]->IsTrigger(enButtonRight))
	{
		return 1;
	}

	// スティックは、倒した瞬間だけ「動かした」とする(倒しっぱなしで走り続けないように)
	float stickX = g_pad[0]->GetLStickXF();
	bool isTilted = fabsf(stickX) > STICK_THRESHOLD;
	int move = 0;
	if (isTilted && !wasStickTilted)
	{
		move = (stickX > 0.0f) ? 1 : -1;
	}
	wasStickTilted = isTilted;

	return move;
}

// 画面を暗くして、次の画面を作る。次の画面が出るまで、暗い画面を出し続けてから、自分を消す
//   次の画面の準備の間は、画面が止まる。止まっている画面が、灰色ではなく、暗いままになるようにする
void Result::UpdateExit()
{
	if (exitState == enExit_FadeOut)
	{
		fadeTimer += g_gameTime->GetFrameDeltaTime();
		float alpha = Clamp01(fadeTimer / FADE_TIME);
		blackRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, alpha));
		blackRender.Update();

		if (alpha >= 1.0f && ++blackFrameCount > BLACK_HOLD_FRAMES)
		{
			Execute();
			exitState = enExit_Loading;
		}
	}
	else if (exitState == enExit_Loading && ++loadFrameCount >= LOAD_WAIT_FRAMES)
	{
		DeleteGO(this);
	}
}

// 選んだことを行う:リトライならゲームをやり直し、次へならタイトルへ(ゲームは、ここへ来る前に片づけてある)
void Result::Execute()
{
	if (selected == MENU_RETRY)
	{
		NewGO<Game>(6, "game");   // 一時停止の画面を一番手前に描くため、優先度を大きくしてある(Title と同じ)
	}
	else
	{
		NewGO<Title>(0, "title");
	}
}

void Result::RenderRank(RenderContext& rc)
{
	if (medalScale > 0.0f)
	{
		medalRender.Draw(rc);
	}

	if (menuAlpha > 0.0f)
	{
		for (int i = 0; i < MENU_COUNT; i++)
		{
			menuRender[i].Draw(rc);
			menuGlowRender[i].Draw(rc);
		}
	}

	if (exitState != enExit_None)
	{
		blackRender.Draw(rc);   // いちばん上
	}
}