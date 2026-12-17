#include "stdafx.h"
#include "RankMedal.h"
#include "Game.h"
#include "UiMove.h"

namespace
{
	// ---- ランク(点数が、この値以上なら、そのランク。上から順に調べる) ----
	const int RANK_COUNT = 4;
	const int RANK_MIN_SCORE[RANK_COUNT] = { 30000, 20000, 10000, 0 };   // S A B C(10000点ごとに上がる)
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

void RankMedal::Init(int score)
{
	medalRender.Init(RANK_PATH[CalcRank(score)], MEDAL_SIZE, MEDAL_SIZE);
}

// メダルを置いた瞬間から、短い間だけ、画面を小さく揺らす(だんだん弱くなる)
Vector3 RankMedal::CalcShake(float time) const
{
	float t = time - LAND_TIME;
	float power = (t > 0.0f && t < SHAKE_TIME) ? SHAKE_POWER * (1.0f - t / SHAKE_TIME) : 0.0f;

	return Vector3(power * sinf(2.0f * UiMove::PI * SHAKE_SPEED * t), power * cosf(2.0f * UiMove::PI * SHAKE_SPEED * 1.3f * t), 0.0f);
}

// メダルを、大きく半透明な状態から、1倍まで縮めながら置く。置いたあと、少し弾ませる
void RankMedal::Update(float time, const Vector3& shake)
{
	// 置いた瞬間に、音を鳴らす
	if (previousTime < LAND_TIME && time >= LAND_TIME)
	{
		SePlayer::Play(enSe_ResultRank);
	}
	previousTime = time;

	float dropRate = UiMove::SlowStop(UiMove::Limit01((time - MEDAL_START) / MEDAL_DROP_TIME));
	float bounceTime = time - LAND_TIME;

	medalScale = MEDAL_DROP_SCALE + (1.0f - MEDAL_DROP_SCALE) * dropRate;
	if (bounceTime > 0.0f && bounceTime < BOUNCE_GROW_TIME)
	{
		medalScale = 1.0f + (BOUNCE_MAX_SCALE - 1.0f) * UiMove::SlowStop(bounceTime / BOUNCE_GROW_TIME);
	}
	else if (bounceTime >= BOUNCE_GROW_TIME && bounceTime < BOUNCE_GROW_TIME + BOUNCE_SETTLE_TIME)
	{
		medalScale = BOUNCE_MAX_SCALE - (BOUNCE_MAX_SCALE - 1.0f) * UiMove::SlowStop((bounceTime - BOUNCE_GROW_TIME) / BOUNCE_SETTLE_TIME);
	}

	if (time < MEDAL_START)
	{
		medalScale = 0.0f;   // まだ出さない
	}

	medalRender.SetPosition(Vector3(MEDAL_X + shake.x, MEDAL_Y + shake.y, 0.0f));
	medalRender.SetScale(Vector3(medalScale, medalScale, 1.0f));
	medalRender.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, MEDAL_DROP_ALPHA + (1.0f - MEDAL_DROP_ALPHA) * dropRate));
	medalRender.Update();
}

void RankMedal::Draw(RenderContext& rc)
{
	if (medalScale > 0.0f)
	{
		medalRender.Draw(rc);
	}
}