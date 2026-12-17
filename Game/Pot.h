#pragma once
// 【ファイルの役割】ツボ(5面Bの雑魚)
//   できること:その場に止まって、ときどきガタガタ震える動き・自機狙いの射撃(ナイフ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 5面B ツボ
class Pot : public Enemy
{
public:
	Pot();
	~Pot() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
