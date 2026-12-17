// 【ファイルの役割】ツボ(5面Bの雑魚)
//   できること:その場に止まって、ときどきガタガタ震える動き・自機狙いの射撃(ナイフ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Pot.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 110.0f;   // 本体の一辺
	const int MAX_HP = 30;
	const int SCORE = 350;
	const float SHAKE_CYCLE = 3.0f;     // 震える周期(秒)
	const float SHAKE_TIME = 0.5f;      // そのうち、震えている時間(秒)
	const float SHAKE_WIDTH = 15.0f;    // 震える幅
	const float SHAKE_SPEED = 45.0f;    // 震える速さ
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 420.0f;  // 弾の速さ
}

Pot::Pot()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Pot::GetModelPath()
{
	return "Assets/modelData/enemy/floatingruins/pot/pot.tkm";
}

EnemyCollider Pot::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Pot::OnUpdate()
{
	float time = GetElapsedTime();
	float timeInCycle = time - static_cast<int>(time / SHAKE_CYCLE) * SHAKE_CYCLE;
	float shakeX = 0.0f;
	if (timeInCycle < SHAKE_TIME)
	{
		shakeX = sinf(time * SHAKE_SPEED) * SHAKE_WIDTH;
	}
	position = startPosition + Vector3(shakeX, 0.0f, 0.0f);

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Pot, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Pot::OnDefeated()
{
	DefeatEffect::Play(position);
}
