// 【ファイルの役割】ホタル(4面Aの雑魚)
//   できること:ふわふわ漂いながら少しずつ降りる動き・星弾の全方位5way
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Firefly.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 250;
	const float DRIFT_WIDTH = 100.0f;   // 左右に漂う幅
	const float DRIFT_PERIOD = 3.0f;    // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 25.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 2.0f;      // 上下に1往復する時間(秒)
	const float FALL_SPEED = 30.0f;     // 少しずつ下がる速さ
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 2.2f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 300.0f;  // 弾の速さ
	const int RING_COUNT = 5;           // 1回に撃つ数
	const float RING_ANGLE = 25.0f;     // 輪の広がり(度)
}

Firefly::Firefly()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Firefly::GetModelPath()
{
	return "Assets/modelData/enemy/moonlitstarrysky/firefly/firefly.tkm";
}

EnemyCollider Firefly::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Firefly::OnUpdate()
{
	float time = GetElapsedTime();
	float driftX = sinf(time / DRIFT_PERIOD * TWO_PI) * DRIFT_WIDTH;
	float bobY = sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT;
	position = startPosition + Vector3(driftX, bobY - FALL_SPEED * time, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootRing(CalcMuzzlePosition(), enBullet_Firefly, BULLET_SPEED, RING_COUNT, RING_ANGLE, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Firefly::OnDefeated()
{
	DefeatEffect::Play(position);
}
