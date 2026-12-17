#pragma once
// 【ファイルの役割】フクロウ(4面Cの雑魚)
//   できること:画面の内側へ、弧を描いてすべるように飛ぶ動き・自機狙いの射撃(針弾・高速)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 4面C フクロウ
class Owl : public Enemy
{
public:
	Owl();
	~Owl() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
