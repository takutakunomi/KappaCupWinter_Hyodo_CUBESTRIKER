#pragma once
// 【ファイルの役割】サソリ(6面Cの雑魚)
//   できること:自機の横の位置へ向かって横歩きしながら降りる動き・自機狙いの射撃(毒針)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 6面C サソリ
class Scorpion : public Enemy
{
public:
	Scorpion();
	~Scorpion() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
