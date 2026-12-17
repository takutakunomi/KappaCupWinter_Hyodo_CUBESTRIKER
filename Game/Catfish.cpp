// 【ファイルの役割】ナマズ(3面Bの雑魚)
//   できること:画面の内側へ、波うちながら進む動き・自機の方向への扇状3wayの射撃(なまずひげ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "stdafx.h"
#include "Catfish.h"
#include "BulletPattern.h"
#include "DefeatEffect.h"

namespace
{
	const float SIDE_LENGTH = 100.0f;   // 本体の一辺
	const int MAX_HP = 20;
	const int SCORE = 200;
	const float MOVE_SPEED = 300.0f;    // 進む速さ(1秒に進む距離)
	const float WAVE_WIDTH = 60.0f;     // 波うつ振れ幅
	const float WAVE_PERIOD = 1.5f;     // 波が1往復する時間(秒)
	const float TWO_PI = 6.2831853f;
	const float SHOT_INTERVAL = 1.8f;   // 撃つ間隔(秒)
	const float BULLET_SPEED = 400.0f;  // 弾の速さ
	const int FAN_COUNT = 3;            // 1回に撃つ数
	const float FAN_ANGLE = 15.0f;      // 弾と弾の間の角度(度)
}

Catfish::Catfish()
{
	maxHp = MAX_HP;
	isFacingPlayer = true;   // プレイヤーの方を向く
	centerOffset = Vector3(0.0f, SIDE_LENGTH * 0.5f, 0.0f);   // モデルの原点は足元なので、本体の中心は、半分の高さだけ上
	score = SCORE;
}

const char* Catfish::GetModelPath()
{
	return "Assets/modelData/enemy/stormclouds/catfish/catfish.tkm";
}

EnemyCollider Catfish::GetCollider()
{
	return MakeBoxCollider(SIDE_LENGTH);
}

// 動いて、一定時間ごとに弾を撃つ
void Catfish::OnUpdate()
{
	Vector3 direction = CalcInwardDirection();
	Vector3 forward = startPosition + direction * MOVE_SPEED * GetElapsedTime();

	// 進む向きと直角に、sin で揺らす
	Vector3 side(-direction.y, direction.x, 0.0f);
	float wave = sinf(GetElapsedTime() / WAVE_PERIOD * TWO_PI) * WAVE_WIDTH;
	position = forward + side * wave;

	if (CountUpTimer(shotTimer, SHOT_INTERVAL))
	{
		BulletPattern::ShootFan(CalcMuzzlePosition(), enBullet_Catfish, BULLET_SPEED, FAN_COUNT, FAN_ANGLE, GetId());
	}
}

// 倒されたとき、その場所で爆発の演出を出す
void Catfish::OnDefeated()
{
	DefeatEffect::Play(position);
}
