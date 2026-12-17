// 【ファイルの役割】フクロウ(4面Cの雑魚)
//   できること:画面の内側へ、弧を描いてすべるように飛ぶ動き・自機狙いの射撃(針弾・高速)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Owl.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 120.0f;   // 本体の一辺
	const int MAX_HP = 30;
	const int SCORE = 300;
	const float MOVE_SPEED = 250.0f;    // 進む速さ(1秒に進む距離)
	const float ARC_WIDTH = 160.0f;     // 弧のふくらみ
	const float ARC_TIME = 5.0f;        // 弧の半分(ふくらみの行って帰る)にかかる時間(秒)
	const float PI = 3.14159265f;
	const float SHOT_INTERVAL = 2.0f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 650.0f;  // 弾の速さ(針弾・高速)
}

Owl::Owl()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Owl::GetModelPath()
{
	return "Assets/modelData/enemy/moonlitstarrysky/owl/owl.tkm";
}

EnemyCollider Owl::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Owl::OnUpdate()
{
	Vector3 direction = CalcInwardDirection();
	Vector3 forward = startPosition + direction * MOVE_SPEED * GetElapsedTime();

	// 進む向きと直角に、sin の半周ぶん(ふくらんで戻る)ずらすと、弧になる
	Vector3 side(-direction.y, direction.x, 0.0f);
	float arc = sinf(GetElapsedTime() / ARC_TIME * PI) * ARC_WIDTH;
	position = forward + side * arc;

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootAimed(CalcMuzzlePosition(), enBullet_Owl, BULLET_SPEED, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Owl::OnDefeated()
{
	DefeatEffect::Play(position);
}
