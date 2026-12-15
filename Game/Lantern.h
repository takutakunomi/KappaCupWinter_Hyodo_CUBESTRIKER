#pragma once
// 【ファイルの役割】ランタン(2面Aの雑魚)
//   できること:その場でゆらゆらゆれる動き・自機狙いの射撃(火の玉)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 2面A ランタン:ゆらゆらゆれて、止まって撃つ
class Lantern : public Enemy
{
public:
	Lantern();
	~Lantern() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;     // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};