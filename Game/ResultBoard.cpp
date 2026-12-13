#include "stdafx.h"
#include "ResultBoard.h"
#include "Game.h"
#include "UiMove.h"

namespace
{
	// ---- タイムとスコア(0:タイム 1:スコア。時間は、文字が出そろったときから数える) ----
	const char* PANEL_PATH[ResultBoard::PANEL_COUNT] =
	{
		"Assets/sprite/outgame/result/resulttimepanel.DDS",
		"Assets/sprite/outgame/result/resultscorepanel.DDS",
	};
	const float PANEL_WIDTH = 832.0f;       // 元の絵(1040×250)を、0.8倍にした大きさ
	const float PANEL_HEIGHT = 200.0f;
	const float PANEL_Y[ResultBoard::PANEL_COUNT] = { 80.0f, -130.0f };
	const float PANEL_START_X[ResultBoard::PANEL_COUNT] = { -1400.0f, 1400.0f };   // 滑り込む前の、画面の外の位置(タイムは左、スコアは右)
	const float PANEL_START[ResultBoard::PANEL_COUNT] = { 0.0f, 0.15f };           // 滑り込み始める時間
	const float PANEL_SLIDE_TIME = 0.5f;    // 滑り込む時間(少し行きすぎてから戻る)
	const float NUMBER_X = 128.0f;          // 数字の位置:枠の右側の、暗い部分の真ん中
	const float NUMBER_OFFSET_Y = 9.0f;
	const float NUMBER_SCALE = 2.0f;        // 数字の大きさ
	const float DIGIT_WIDTH = 22.0f;        // フォント(myfile.spritefont)の、数字1つ分の幅
	const float GLYPH_CENTER_Y = 19.5f;     // フォントの、数字の真ん中の高さ(行の上から)
	const float COUNT_START[ResultBoard::PANEL_COUNT] = { 0.6f, 1.5f };   // 数字が数え上がり始める時間
	const float COUNT_TIME[ResultBoard::PANEL_COUNT] = { 0.8f, 1.2f };    // 数え上がる時間
	const float FINISH_START = 2.8f;        // 数字が止まった瞬間に、「バン」と弾ませる
	const float FINISH_GROW_TIME = 0.1f;
	const float FINISH_SETTLE_TIME = 0.15f;
	const float FINISH_MAX_SCALE = 1.2f;    // 弾んだときの、一番大きいときの倍率
	const float SCORE_STOP_TIME = COUNT_START[1] + COUNT_TIME[1];   // スコアの数字が止まる時間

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

			float progress = UiMove::Limit01((rate - slot * place) / slot);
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
}

void ResultBoard::Init(int seconds, int score)
{
	targetNumber[0] = seconds;
	targetNumber[1] = score;

	for (int i = 0; i < PANEL_COUNT; i++)
	{
		panelRender[i].Init(PANEL_PATH[i], PANEL_WIDTH, PANEL_HEIGHT);
		numberFont[i].SetColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	}
}

void ResultBoard::Update(float time, const Vector3& shake)
{
	timer = time;
	UpdatePanels(shake);
	UpdateNumbers(shake);
}

// 文字が出そろったあと、枠を、左右から、少し行きすぎて戻りながら滑り込ませる
void ResultBoard::UpdatePanels(const Vector3& shake)
{
	for (int i = 0; i < PANEL_COUNT; i++)
	{
		float rate = UiMove::GoPastAndBack(UiMove::Limit01((timer - PANEL_START[i]) / PANEL_SLIDE_TIME));
		panelRender[i].SetPosition(Vector3(PANEL_START_X[i] * (1.0f - rate) + shake.x, PANEL_Y[i] + shake.y, 0.0f));
		panelRender[i].Update();
	}
}

// 数字を、1の位から順に回して止める。全部止まった瞬間に、「バン」と大きくする
void ResultBoard::UpdateNumbers(const Vector3& shake)
{
	for (int i = 0; i < PANEL_COUNT; i++)
	{
		int digitCount = CountDigits(targetNumber[i]);
		float rate = UiMove::Limit01((timer - COUNT_START[i]) / COUNT_TIME[i]);
		int value = CalcRollingValue(targetNumber[i], digitCount, rate);
		int shownDigits = min(digitCount, static_cast<int>(rate * digitCount) + 1);   // 回り始めた桁まで出す(上の桁は、回り始めるまで出さない)
		int key = value * 10 + shownDigits;   // 数字か、桁の数が変わったときだけ、文字を作り直す
		if (timer >= COUNT_START[i] && key != shownNumber[i])
		{
			shownNumber[i] = key;
			SePlayer::Play(enSe_ResultCount);   // 数字が変わるたびに鳴らす(鳴らす間隔は、Game.cpp の SE_INFO で決めている)
			wchar_t text[16];
			swprintf_s(text, 16, L"%0*d", shownDigits, value);
			numberFont[i].SetText(text);
			// 数字の真ん中を基準にする(エンジンは、基準を、文字の中の位置(ピクセル)で受け取る。高さは上下が逆)
			numberFont[i].SetPivot(Vector2(wcslen(text) * DIGIT_WIDTH * 0.5f, 1.0f - GLYPH_CENTER_Y));
		}
		numberFont[i].SetPosition(Vector3(NUMBER_X + shake.x, PANEL_Y[i] + NUMBER_OFFSET_Y + shake.y, 0.0f));
		numberFont[i].SetScale(NUMBER_SCALE * UiMove::PopScale(timer - FINISH_START, 1.0f, FINISH_MAX_SCALE, FINISH_GROW_TIME, FINISH_SETTLE_TIME));
	}
}

void ResultBoard::Draw(RenderContext& rc)
{
	for (int i = 0; i < PANEL_COUNT; i++)
	{
		if (timer >= PANEL_START[i])
		{
			panelRender[i].Draw(rc);
		}
		if (shownNumber[i] >= 0)
		{
			numberFont[i].Draw(rc);
		}
	}
}

float ResultBoard::GetEndTime() const
{
	return SCORE_STOP_TIME;
}