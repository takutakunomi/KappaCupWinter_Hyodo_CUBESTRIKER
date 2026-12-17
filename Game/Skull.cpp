// 【ファイルの役割】ドクロ(6面Bの雑魚)
//   できること:ガタガタ震えながら進む動き・自機狙いの射撃(ほね)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Skull.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 110.0f;   // 本体の一辺
	const int MAX_HP = 30;
	const int SCORE = 400;
	const float MOVE_SPEED = 160.0f;    // 進む速さ(1秒に進む距離)
	const float SHAKE_WIDTH = 40.0f;    // 震える幅
	const float SHAKE_SPEED = 7.0f;     // 震える速さ
	const float SHOT_INTERVAL = 1.6f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 450.0f;  // 弾の速さ
}

Skull::Skull()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Skull::GetModelPath()
{
	return "Assets/modelData/enemy/crimsonsky/skull/skull.tkm";
}

EnemyCollider Skull::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Skull::OnUpdate()
{
	Vector3 direction = CalcInwardDirection();
	Vector3 forward = startPosition + direction * MOVE_SPEED * GetElapsedTime();

	// 進む向きと直角に、細かく揺らす
	Vector3 side(-direction.y, direction.x, 0.0f);
	float shake = sinf(GetElapsedTime() * SHAKE_SPEED) * SHAKE_WIDTH;
	position = forward + side * shake;

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Skull, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Skull::OnDefeated()
{
	DefeatEffect::Play(position);
}
