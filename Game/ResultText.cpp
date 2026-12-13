#include "stdafx.h"
#include "ResultText.h"
#include "UiMove.h"

namespace
{
	const char* RIBBON_PATH = "Assets/sprite/outgame/result/resultribbon.DDS";

	// 文字(R E S U L T の順)
	const char* LETTER_PATH[ResultText::LETTER_COUNT] =
	{
		"Assets/sprite/outgame/result/resultr.DDS",
		"Assets/sprite/outgame/result/resulte.DDS",
		"Assets/sprite/outgame/result/results.DDS",
		"Assets/sprite/outgame/result/resultu.DDS",
		"Assets/sprite/outgame/result/resultl.DDS",
		"Assets/sprite/outgame/result/resultt.DDS",
	};

	// ---- 大きさと位置(画面中央が原点、上がプラス) ----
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
	const float BOB_START = RIBBON_TIME + LETTER_INTERVAL * (ResultText::LETTER_COUNT - 1) + POP_TIME;   // 最後の文字が出そろう時間
	const float BOB_FADE_TIME = 0.5f;       // 揺れが、0から本来の大きさになるまでの時間(急に動き出さないため)
	const float BOB_HEIGHT = 10.0f;         // 揺れの大きさ(上下に、この距離まで)
	const float BOB_PERIOD = 1.6f;          // 1往復にかかる時間
	const float BOB_PHASE_STEP = 0.7f;      // 文字ごとの、揺れのずれ(ラジアン)

	// 文字の、止まる位置の横
	float CalcLetterX(int index)
	{
		return (index - (ResultText::LETTER_COUNT - 1) * 0.5f) * LETTER_PITCH;
	}
}

void ResultText::Init()
{
	ribbonRender.Init(RIBBON_PATH, RIBBON_WIDTH, RIBBON_HEIGHT);
	ribbonRender.SetPosition(Vector3(0.0f, RIBBON_Y, 0.0f));

	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Init(LETTER_PATH[i], LETTER_WIDTH, LETTER_HEIGHT);
	}
}

// リボンを広げて、広がったあとに、文字を弾ませて出す。出そろったら、上下に揺らし続ける
void ResultText::Update(float time, const Vector3& shake)
{
	// リボン:真ん中から左右へ「シュッ」と広げる(横の長さだけを変える)
	ribbonScale = UiMove::SlowStop(UiMove::Limit01(time / RIBBON_TIME));
	ribbonRender.SetPosition(Vector3(shake.x, RIBBON_Y + shake.y, 0.0f));
	ribbonRender.SetScale(Vector3(ribbonScale, 1.0f, 1.0f));
	ribbonRender.Update();

	// 文字:左から順に弾ませて出す
	float bobTime = time - BOB_START;
	float bobRate = UiMove::Limit01(bobTime / BOB_FADE_TIME);

	for (int i = 0; i < LETTER_COUNT; i++)
	{
		float startTime = RIBBON_TIME + LETTER_INTERVAL * i;
		letterScale[i] = UiMove::PopScale(time - startTime, 0.0f, POP_MAX_SCALE, POP_GROW_TIME, POP_SETTLE_TIME);

		// 揺れ:文字ごとに、ずらす(揺れ始める前は、bobRate が 0 なので動かない)
		float bobY = BOB_HEIGHT * bobRate * sinf(2.0f * UiMove::PI * bobTime / BOB_PERIOD - BOB_PHASE_STEP * i);

		letterRender[i].SetPosition(Vector3(CalcLetterX(i) + shake.x, RIBBON_Y + bobY + shake.y, 0.0f));
		letterRender[i].SetScale(Vector3(letterScale[i], letterScale[i], 1.0f));
		letterRender[i].Update();
	}
}

void ResultText::Draw(RenderContext& rc)
{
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
}

float ResultText::GetEndTime() const
{
	return BOB_START;
}