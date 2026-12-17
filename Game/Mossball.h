#pragma once
// 【ファイルの役割】コケダマ(5面Aの雑魚)
//   できること:自機の横の位置へ向かって転がりながら降りる動き・自機狙いの射撃(ナイフ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 5面A コケダマ
class Mossball : public Enemy
{
public:
	Mossball();
	~Mossball() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
