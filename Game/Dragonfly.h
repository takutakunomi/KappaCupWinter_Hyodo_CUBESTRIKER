#pragma once
// 【ファイルの役割】トンボ(2面Bの雑魚)
//   できること:すばやい蛇行と、ぴたっと止まる動き・自機狙い2連の射撃(透きとおる羽)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 2面B トンボ:すばやく蛇行して、ぴたっと止まって、自機狙いを2連で撃つ
class Dragonfly : public Enemy
{
public:
	Dragonfly();
	~Dragonfly() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;     // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;         // 前に撃ってからの時間(秒)
	float secondShotTimer = -1.0f;  // 2発目を撃つまでの時間(秒)。マイナスなら、2発目の待ちはない
};