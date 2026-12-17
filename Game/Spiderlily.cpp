// 【ファイルの役割】ヒガンバナ(6面Aの雑魚)
//   できること:その場でゆれる動き・レーザー(予告線のあと、赤い花びらが高速で走る)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Spiderlily.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 140.0f;   // 本体の一辺
	const int MAX_HP = 40;
	const int SCORE = 450;
	const float SWAY_WIDTH = 20.0f;     // 左右にゆれる幅
	const float SWAY_PERIOD = 3.0f;     // 左右に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 3.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 1100.0f; // 弾の速さ(レーザー・高速)
}

Spiderlily::Spiderlily()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Spiderlily::GetModelPath()
{
	return "Assets/modelData/enemy/crimsonsky/spiderlily/spiderlily.tkm";
}

EnemyCollider Spiderlily::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Spiderlily::OnUpdate()
{
	float swayX = sinf(GetElapsedTime() / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH;
	position = startPosition + Vector3(swayX, 0.0f, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootLaser(CalcMuzzlePosition(), enBullet_Spiderlily, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Spiderlily::OnDefeated()
{
	DefeatEffect::Play(position);
}
