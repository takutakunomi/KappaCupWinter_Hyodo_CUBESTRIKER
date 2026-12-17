#pragma once
// 【ファイルの役割】ヨルノコ(4面Bの雑魚)
//   できること:その場でわずかにゆれる動き・星弾の全方位5way
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 4面B ヨルノコ
class Nightshroom : public Enemy
{
public:
	Nightshroom();
	~Nightshroom() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
