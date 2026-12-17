#pragma once
// 【ファイルの役割】カエル(3面Cの雑魚)
//   できること:自機の横の位置へ向かってぴょんぴょん跳ねる動き・自機狙いの射撃(ベロ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 3面C カエル
class Frog : public Enemy
{
public:
	Frog();
	~Frog() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	int lastHop = -1;          // 前のフレームで、何回目の跳ねだったか
	float hopFromX = 0.0f;     // 今回の跳ねの、始まりの横の位置
	float hopToX = 0.0f;       // 今回の跳ねの、着地する横の位置
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
