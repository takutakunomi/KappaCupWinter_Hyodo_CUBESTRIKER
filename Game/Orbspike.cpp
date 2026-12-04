#include "stdafx.h"
#include "Orbspike.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 500.0f;  // 弾の速さ
}

Orbspike::Orbspike()
{
	maxHp = 10;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = 100;
}

const char* Orbspike::GetModelPath()
{
	return "Assets/modelData/enemy/seaofclouds/orbspike/orbspike.tkm";
}

EnemyCollider Orbspike::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 一定時間ごとに、自機に向けて中玉を1発撃つ
void Orbspike::OnUpdate()
{
	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_OrbMedium, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Orbspike::OnDefeated()
{
	DefeatEffect::Play(position);
}