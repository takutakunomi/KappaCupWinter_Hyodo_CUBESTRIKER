// 【ファイルの役割】ニジダマ(1面の雑魚A)
//   できること:ふわふわ上下の動き・自機狙いの射撃(虹のかけら)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Rainbow.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 500.0f;  // 弾の速さ
	const float BOB_HEIGHT = 40.0f;     // ふわふわゆれる高さ(出現した高さから、下へこれだけ下がる)
	const float BOB_PERIOD = 2.5f;      // 上下に1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
}

Rainbow::Rainbow()
{
	maxHp = 10;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = 100;
}

const char* Rainbow::GetModelPath()
{
	return "Assets/modelData/enemy/seaofclouds/rainbow/rainbow.tkm";
}

EnemyCollider Rainbow::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// その場でふわふわ上下にゆれながら、一定時間ごとに、自機に向けて虹のかけらを1発撃つ
void Rainbow::OnUpdate()
{
	// 出現した高さを一番上にして、下へゆれる(上へゆれると、画面の上の外へ出てしまうため)
	float wave = 0.5f - 0.5f * cosf(GetElapsedTime() / BOB_PERIOD * TWO_PI);   // 0 → 1 → 0 をくり返す
	position = startPosition - Vector3(0.0f, BOB_HEIGHT * wave, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Rainbow, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Rainbow::OnDefeated()
{
	DefeatEffect::Play(position);
}