#pragma once
// 【ファイルの役割】テルテル(3面Aの雑魚)
//   できること:左右にゆれながらゆっくり降りてくる動き・自機狙いの射撃(しずく)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 3面A テルテル
class Teruteru : public Enemy
{
public:
	Teruteru();
	~Teruteru() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
