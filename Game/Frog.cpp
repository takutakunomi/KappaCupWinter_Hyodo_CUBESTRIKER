// 【ファイルの役割】カエル(3面Cの雑魚)
//   できること:自機の横の位置へ向かってぴょんぴょん跳ねる動き・自機狙いの射撃(ベロ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Frog.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"
#include "Player.h"

namespace
{
	const float SIDE_LENGTH = 120.0f;   // 本体の一辺
	const int MAX_HP = 30;
	const int SCORE = 300;
	const float HOP_PERIOD = 1.6f;      // 1回の跳ねる周期(秒)
	const float HOP_TIME = 0.6f;        // そのうち、空中にいる時間(秒)
	const float HOP_DISTANCE = 220.0f;  // 1回で動ける横の距離の最大
	const float HOP_HEIGHT = 80.0f;     // 跳ねる高さ
	const float FALL_SPEED = 40.0f;     // 少しずつ下がる速さ
	const float PI = 3.14159265f;
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 650.0f;  // 弾の速さ(針弾・高速)
}

Frog::Frog()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Frog::GetModelPath()
{
	return "Assets/modelData/enemy/stormclouds/frog/frog.tkm";
}

EnemyCollider Frog::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Frog::OnUpdate()
{
	float time = GetElapsedTime();
	int hop = static_cast<int>(time / HOP_PERIOD);
	float timeInHop = time - hop * HOP_PERIOD;

	// 新しい跳ねが始まったとき、自機の横の位置へ向かう着地点を決める
	if (hop != lastHop)
	{
		lastHop = hop;
		hopFromX = position.x;
		hopToX = hopFromX;

		Player* player = FindGO<Player>("player");
		if (player != nullptr)
		{
			float diff = player->GetPosition().x - hopFromX;
			hopToX = hopFromX + max(-HOP_DISTANCE, min(HOP_DISTANCE, diff));
		}
	}

	float progress = min(timeInHop / HOP_TIME, 1.0f);   // 0 → 1 で、跳ねの始まりから着地まで
	position.x = hopFromX + (hopToX - hopFromX) * progress;
	position.y = startPosition.y - FALL_SPEED * time + sinf(progress * PI) * HOP_HEIGHT;

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Frog, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Frog::OnDefeated()
{
	DefeatEffect::Play(position);
}
