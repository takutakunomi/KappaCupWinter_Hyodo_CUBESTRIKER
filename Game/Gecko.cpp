// 【ファイルの役割】ヤモリ(5面Cの雑魚)
//   できること:左右へ素早く走って止まる動き・止まっている間の星弾の全方位5way
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Gecko.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 140.0f;   // 本体の一辺
	const int MAX_HP = 40;
	const int SCORE = 400;
	const float STEP_TIME = 2.0f;       // 「走る→止まる」の1回の長さ(秒)
	const float DASH_TIME = 0.5f;       // そのうち、走っている時間(秒)
	const float DASH_WIDTH = 150.0f;    // 左右に走る幅
	const float FALL_SPEED = 25.0f;     // 少しずつ下がる速さ
	const float LIMIT_X = 480.0f;       // 横に出られる範囲
	const float SHOT_INTERVAL = 1.0f;   // 止まっている間に撃つ間隔(秒)
	const float BULLET_SPEED = 350.0f;  // 弾の速さ
	const int RING_COUNT = 5;           // 1回に撃つ数
	const float RING_ANGLE = 30.0f;     // 輪の広がり(度)
}

Gecko::Gecko()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Gecko::GetModelPath()
{
	return "Assets/modelData/enemy/floatingruins/gecko/gecko.tkm";
}

EnemyCollider Gecko::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Gecko::OnUpdate()
{
	float time = GetElapsedTime();
	int step = static_cast<int>(time / STEP_TIME);
	float timeInStep = time - step * STEP_TIME;

	// 0 → 1 へなめらかに進む(始めと終わりが、ゆっくり)
	float progress = min(timeInStep / DASH_TIME, 1.0f);
	float smooth = progress * progress * (3.0f - 2.0f * progress);
	isStopped = (timeInStep >= DASH_TIME);

	// 1回目は出現位置から右へ、そのあとは、左右を行ったり来たりする
	float toOffset = (step % 2 == 0) ? DASH_WIDTH : -DASH_WIDTH;
	float fromOffset = (step == 0) ? 0.0f : -toOffset;
	float offsetX = fromOffset + (toOffset - fromOffset) * smooth;

	position.x = max(-LIMIT_X, min(LIMIT_X, startPosition.x + offsetX));
	position.y = startPosition.y - FALL_SPEED * time;

	if (isStopped && CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootRing(CalcMuzzlePosition(), enBullet_Gecko, BULLET_SPEED, RING_COUNT, RING_ANGLE, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Gecko::OnDefeated()
{
	DefeatEffect::Play(position);
}
