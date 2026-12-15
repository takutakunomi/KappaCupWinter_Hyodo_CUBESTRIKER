// 【ファイルの役割】ランタン(2面Aの雑魚)
//   できること:その場でゆらゆらゆれる動き・自機狙いの射撃(火の玉)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Lantern.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 150;
	const float SWAY_WIDTH = 40.0f;     // 左右にゆれる幅
	const float SWAY_PERIOD = 3.0f;     // 左右に1往復する時間(秒)
	const float BOB_HEIGHT = 20.0f;     // 上下にゆれる幅
	const float BOB_PERIOD = 2.0f;      // 上下に1往復する時間(秒)
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 450.0f;  // 弾の速さ
	const float TWO_PI = 6.2831853f;
}

Lantern::Lantern()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Lantern::GetModelPath()
{
	return "Assets/modelData/enemy/sunsetsky/lantern/lantern.tkm";
}

EnemyCollider Lantern::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 出現した場所でゆらゆらゆれながら、一定時間ごとに、自機に向けて火の玉を1発撃つ
void Lantern::OnUpdate()
{
	float time = GetElapsedTime();
	float swayX = sinf(time / SWAY_PERIOD * TWO_PI) * SWAY_WIDTH;
	float swayY = sinf(time / BOB_PERIOD * TWO_PI) * BOB_HEIGHT;
	position = startPosition + Vector3(swayX, swayY, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Lantern, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Lantern::OnDefeated()
{
	DefeatEffect::Play(position);
}