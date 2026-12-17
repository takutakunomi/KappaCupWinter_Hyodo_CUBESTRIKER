// 【ファイルの役割】テルテル(3面Aの雑魚)
//   できること:左右にゆれながらゆっくり降りてくる動き・自機狙いの射撃(しずく)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Teruteru.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 200;
	const float MOVE_SPEED = 220.0f;    // 降りてくる速さ(1秒に進む距離)
	const float SWAY_WIDTH = 80.0f;     // 左右にゆれる幅
	const float SWAY_PERIOD = 2.5f;     // 左右に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 400.0f;  // 弾の速さ
}

Teruteru::Teruteru()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Teruteru::GetModelPath()
{
	return "Assets/modelData/enemy/stormclouds/teruteru/teruteru.tkm";
}

EnemyCollider Teruteru::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Teruteru::OnUpdate()
{
	float time = GetElapsedTime();
	float swayX = sinf(time / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH;
	position = startPosition + Vector3(swayX, -MOVE_SPEED * time, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Teruteru, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Teruteru::OnDefeated()
{
	DefeatEffect::Play(position);
}
