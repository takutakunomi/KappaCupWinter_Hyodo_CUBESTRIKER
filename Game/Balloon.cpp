// 【ファイルの役割】フウセン(1面の雑魚B)
//   できること:上へ浮かぶ・左右にゆれる動き・扇状3wayの射撃(小さな風船)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Balloon.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const float RISE_SPEED = 80.0f;     // 上へ浮かぶ速さ(1秒に進む距離)
	const float SWAY_WIDTH = 120.0f;    // 左右にゆれる幅
	const float SWAY_PERIOD = 3.0f;     // 左右に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 2.5f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 400.0f;  // 弾の速さ
	const int FAN_COUNT = 3;            // 1回に撃つ数
	const float FAN_ANGLE = 15.0f;      // 弾と弾の間の角度(度)
}

Balloon::Balloon()
{
	maxHp = 10;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = 120;
}

const char* Balloon::GetModelPath()
{
	return "Assets/modelData/enemy/seaofclouds/balloon/balloon.tkm";
}

EnemyCollider Balloon::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// ゆっくり上へ浮かびながら左右にゆれ、一定時間ごとに、自機の方向へ小さな風船を扇状に3発撃つ
void Balloon::OnUpdate()
{
	// 出現位置 + 上へ(速さ × 経過時間) + 左右へ(sin でゆらす)
	float time = GetElapsedTime();
	float sway = sinf(time / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH;
	position = startPosition + Vector3(sway, RISE_SPEED * time, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootFan(CalcMuzzlePosition(), enBullet_Balloon, BULLET_SPEED, FAN_COUNT, FAN_ANGLE, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Balloon::OnDefeated()
{
	DefeatEffect::Play(position);
}