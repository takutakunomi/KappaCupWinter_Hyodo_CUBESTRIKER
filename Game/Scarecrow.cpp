// 【ファイルの役割】カカシ(2面Cの雑魚)
//   できること:止まって溜める動きと、下へ突進する動き・直線高速の射撃(わら束)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Scarecrow.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 150;
	const float CHARGE_TIME = 2.0f;     // 止まって溜める時間(秒)。そのあと、突進する
	const float SHAKE_WIDTH = 5.0f;     // 溜めているときの、ふるえの幅(だんだん大きくなる)
	const float SHAKE_SPEED = 40.0f;    // ふるえの速さ
	const float SHOT_TIME = 1.5f;       // 溜め始めてから、わら束を撃つまでの時間(秒)
	const float BULLET_SPEED = 900.0f;  // 弾の速さ(直線高速)
	const float DASH_SPEED = 650.0f;    // 突進する速さ(1秒に進む距離)
}

Scarecrow::Scarecrow()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Scarecrow::GetModelPath()
{
	return "Assets/modelData/enemy/sunsetsky/scarecrow/scarecrow.tkm";
}

EnemyCollider Scarecrow::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 止まって溜めながら、わら束を1発撃ち、そのあと下へ突進する(画面の外へ出たら、去る)
void Scarecrow::OnUpdate()
{
	float time = GetElapsedTime();

	if (time < CHARGE_TIME)
	{
		// 溜めている間:だんだん大きくふるえる
		float shake = sinf(time * SHAKE_SPEED) * SHAKE_WIDTH * (time / CHARGE_TIME);
		position = startPosition + Vector3(shake, 0.0f, 0.0f);

		if (!hasShot && time >= SHOT_TIME)
		{
			hasShot = true;
			BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Scarecrow, BULLET_SPEED, GetId());
		}
		return;
	}

	// 突進:まっすぐ下へ
	position = startPosition + Vector3(0.0f, -DASH_SPEED * (time - CHARGE_TIME), 0.0f);
}

// 倒されたとき、その場所で爆発の演出を出す
void Scarecrow::OnDefeated()
{
	DefeatEffect::Play(position);
}