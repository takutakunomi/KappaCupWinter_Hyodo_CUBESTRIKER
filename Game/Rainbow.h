#pragma once
// 【ファイルの役割】ニジダマ(1面の雑魚A)
//   できること:ふわふわ上下の動き・自機狙いの射撃(虹のかけら)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 1面A ニジダマ:ふわふわ上下にゆれて、止まって撃つ
class Rainbow : public Enemy
{
public:
	Rainbow();
	~Rainbow() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};