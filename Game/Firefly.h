#pragma once
// 【ファイルの役割】ホタル(4面Aの雑魚)
//   できること:ふわふわ漂いながら少しずつ降りる動き・星弾の全方位5way
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 4面A ホタル
class Firefly : public Enemy
{
public:
	Firefly();
	~Firefly() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
