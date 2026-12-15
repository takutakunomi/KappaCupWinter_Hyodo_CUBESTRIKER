// 【ファイルの役割】トンボ(2面Bの雑魚)
//   できること:すばやい蛇行と、ぴたっと止まる動き・自機狙い2連の射撃(透きとおる羽)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Dragonfly.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 150;
	const float MOVE_SPEED = 300.0f;    // 進む速さ(1秒に進む距離)
	const float MOVE_TIME = 1.0f;       // 動いている時間(秒)。そのあと、ぴたっと止まる
	const float WAVE_WIDTH = 60.0f;     // 蛇行の振れ幅
	const int WAVE_COUNT = 2;           // 止まるまでに、蛇行が何往復するか
	const float SHOT_INTERVAL = 1.8f;   // 止まってから、撃つ間隔(秒)
	const float DOUBLE_GAP = 0.25f;     // 2連の、1発目と2発目の間(秒)
	const float BULLET_SPEED = 600.0f;  // 弾の速さ
	const float TWO_PI = 6.2831853f;
}

Dragonfly::Dragonfly()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Dragonfly::GetModelPath()
{
	return "Assets/modelData/enemy/sunsetsky/dragonfly/dragonfly.tkm";
}

EnemyCollider Dragonfly::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 画面の内側へ、すばやく蛇行して進み、ぴたっと止まる。止まってから、自機狙いを2連で撃つ
void Dragonfly::OnUpdate()
{
	// 止まるまでの時間で、動きを止める(止まるときは、蛇行のふれが0に戻っている)
	float time = min(GetElapsedTime(), MOVE_TIME);

	Vector3 direction = CalcInwardDirection();
	Vector3 forward = startPosition + direction * MOVE_SPEED * time;

	// 進行方向と直角の向き(右へ進むなら上、下へ進むなら右)に、sin で揺らす
	Vector3 side(-direction.y, direction.x, 0.0f);
	float wave = sinf(time / MOVE_TIME * WAVE_COUNT * TWO_PI) * WAVE_WIDTH;
	position = forward + side * wave;

	if (GetElapsedTime() < MOVE_TIME)
	{
		return;   // 止まるまでは、撃たない
	}

	// 2発目を撃つ(1発目から、少しあと)
	if (secondShotTimer >= 0.0f)
	{
		secondShotTimer -= g_gameTime->GetFrameDeltaTime();
		if (secondShotTimer < 0.0f)
		{
			BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Dragonfly, BULLET_SPEED, GetId());
		}
	}

	// 1発目を撃つ
	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Dragonfly, BULLET_SPEED, GetId());
		secondShotTimer = DOUBLE_GAP;
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Dragonfly::OnDefeated()
{
	DefeatEffect::Play(position);
}