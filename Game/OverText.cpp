#include "stdafx.h"
#include "OverText.h"
#include "UiMove.h"

namespace
{
	// 文字(G A M E O V E R の順)
	const char* LETTER_PATH[OverText::LETTER_COUNT] =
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

	// ---- 大きさと位置(画面中央が原点、上がプラス) ----
	const float SCREEN_HEIGHT = 1080.0f;
	const float LETTER_WIDTH = 255.0f;      // 元の絵(300×320)を、0.85倍にした大きさ
	const float LETTER_HEIGHT = 272.0f;
	const float LETTER_PITCH = 210.0f;      // 文字と文字の間隔
	const int WORD_BREAK_INDEX = 4;         // この番号の文字(O)の前に、すきまを空ける(GAME と OVER の間)
	const float WORD_GAP = 100.0f;          // GAME と OVER の間の、追加のすきま
	const float LETTER_Y = 80.0f;           // 文字が止まる高さ
	const float LETTER_START_Y = SCREEN_HEIGHT * 0.5f + LETTER_HEIGHT * 0.5f + 20.0f;   // 落ち始める高さ(画面の上の外)

	// ---- 時間(秒) ----
	const float FIRST_DELAY = 0.3f;         // 出てから、最初の文字が落ち始めるまで
	const float LETTER_INTERVAL = 0.2f;     // 次の文字が落ち始めるまでの間隔
	const float FALL_TIME = 0.7f;           // 1文字が、落ちて、はずんで、止まるまで
	const float LETTERS_DONE_TIME = FIRST_DELAY + LETTER_INTERVAL * (OverText::LETTER_COUNT - 1) + FALL_TIME;   // 最後の文字が止まる時間

	// 文字の、止まる位置の横(番号が大きいほど右。GAME と OVER の間は、すきまを空ける)
	float CalcLetterX(int index)
	{
		float totalWidth = LETTER_PITCH * (OverText::LETTER_COUNT - 1) + WORD_GAP;
		float x = -totalWidth * 0.5f + LETTER_PITCH * index;
		if (index >= WORD_BREAK_INDEX)
		{
			x += WORD_GAP;
		}
		return x;
	}
}

// 文字は、画面の上の外に置いておく
void OverText::Init()
{
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Init(LETTER_PATH[i], LETTER_WIDTH, LETTER_HEIGHT);
		letterRender[i].SetPosition(Vector3(CalcLetterX(i), LETTER_START_Y, 0.0f));
		letterRender[i].Update();
	}
}

// 文字を、1文字ずつ時間をずらして、上から落とす
void OverText::Update(float time)
{
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		float startTime = FIRST_DELAY + LETTER_INTERVAL * i;
		float t = UiMove::Limit01((time - startTime) / FALL_TIME);

		float y = LETTER_START_Y + (LETTER_Y - LETTER_START_Y) * UiMove::FallAndJump(t);
		letterRender[i].SetPosition(Vector3(CalcLetterX(i), y, 0.0f));
		letterRender[i].Update();
	}
}

void OverText::Draw(RenderContext& rc)
{
	for (int i = 0; i < LETTER_COUNT; i++)
	{
		letterRender[i].Draw(rc);
	}
}

float OverText::GetStartTime() const
{
	return FIRST_DELAY;
}

float OverText::GetEndTime() const
{
	return LETTERS_DONE_TIME;
}