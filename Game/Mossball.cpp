// 【ファイルの役割】コケダマ(5面Aの雑魚)
//   できること:自機の横の位置へ向かって転がりながら降りる動き・自機狙いの射撃(ナイフ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Mossball.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"
#include "Player.h"

namespace
{
	const float SIDE_LENGTH = 120.0f;   // 本体の一辺
	const int MAX_HP = 30;
	const int SCORE = 350;
	const float FALL_SPEED = 90.0f;     // 降りる速さ
	const float CHASE_SPEED = 150.0f;   // 自機の横の位置へ寄る速さ
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 420.0f;  // 弾の速さ
}

Mossball::Mossball()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Mossball::GetModelPath()
{
	return "Assets/modelData/enemy/floatingruins/mossball/mossball.tkm";
}

EnemyCollider Mossball::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Mossball::OnUpdate()
{
	position.y = startPosition.y - FALL_SPEED * GetElapsedTime();

	// 自機の横の位置へ、少しずつ寄る
	Player* player = FindGO<Player>("player");
	if (player != nullptr)
	{
		float step = CHASE_SPEED * g_gameTime->GetFrameDeltaTime();
		float diff = player->GetPosition().x - position.x;
		position.x += max(-step, min(step, diff));
	}

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Mossball, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Mossball::OnDefeated()
{
	DefeatEffect::Play(position);
}
