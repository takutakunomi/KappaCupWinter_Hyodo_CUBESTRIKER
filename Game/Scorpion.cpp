// 【ファイルの役割】サソリ(6面Cの雑魚)
//   できること:自機の横の位置へ向かって横歩きしながら降りる動き・自機狙いの射撃(毒針)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Scorpion.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"
#include "Player.h"

namespace
{
	const float SIDE_LENGTH = 140.0f;   // 本体の一辺
	const int MAX_HP = 40;
	const int SCORE = 500;
	const float FALL_SPEED = 25.0f;     // 降りる速さ
	const float CHASE_SPEED = 140.0f;   // 自機の横の位置へ寄る速さ
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 450.0f;  // 弾の速さ
}

Scorpion::Scorpion()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Scorpion::GetModelPath()
{
	return "Assets/modelData/enemy/crimsonsky/scorpion/scorpion.tkm";
}

EnemyCollider Scorpion::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Scorpion::OnUpdate()
{
	position.y = startPosition.y - FALL_SPEED * GetElapsedTime();

	// 自機の横の位置へ、横歩きで寄る
	Player* player = FindGO<Player>("player");
	if (player != nullptr)
	{
		float step = CHASE_SPEED * g_gameTime->GetFrameDeltaTime();
		float diff = player->GetPosition().x - position.x;
		position.x += max(-step, min(step, diff));
	}

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Scorpion, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Scorpion::OnDefeated()
{
	DefeatEffect::Play(position);
}
