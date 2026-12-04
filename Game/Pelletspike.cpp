#include "stdafx.h"
#include "Pelletspike.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const float MOVE_SPEED = 220.0f;    // 進む速さ(1秒に進む距離)
	const float WAVE_WIDTH = 70.0f;     // 蛇行の振れ幅(進行方向と直角に、左右へ何ふれるか)
	const float WAVE_PERIOD = 2.0f;     // 蛇行が1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 1.5f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 350.0f;  // 弾の速さ
	const int SPREAD_COUNT = 11;         // 1回に撃つ数
	const float SPREAD_ANGLE = 40.0f;   // ばらける角度(度)
}

Pelletspike::Pelletspike()
{
	maxHp = 10;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = 120;
}

const char* Pelletspike::GetModelPath()
{
	return "Assets/modelData/enemy/seaofclouds/pelletspike/pelletspike.tkm";
}

EnemyCollider Pelletspike::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 画面の内側へ蛇行しながら進み、一定時間ごとに、自機の方向へ小玉をばらまく
void Pelletspike::OnUpdate()
{
	// まっすぐ進む位置(出現位置 + 向き × 速さ × 経過時間)
	Vector3 direction = CalcInwardDirection();
	Vector3 forward = startPosition + direction * MOVE_SPEED * GetElapsedTime();

	// 進行方向と直角の向き(右へ進むなら上、下へ進むなら右)に、sin で揺らす
	Vector3 side(-direction.y, direction.x, 0.0f);
	float wave = sinf(GetElapsedTime() / WAVE_PERIOD * TWO_PI) * WAVE_WIDTH;

	position = forward + side * wave;

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootSpread(CalcMuzzlePosition(), enBullet_PelletSmall, BULLET_SPEED, SPREAD_COUNT, SPREAD_ANGLE, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Pelletspike::OnDefeated()
{
	DefeatEffect::Play(position);
}