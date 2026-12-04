#pragma once
#include "Enemy.h"

// 1面B コメトゲ
class Grainspike : public Enemy
{
public:
	Grainspike();
	~Grainspike() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 直進しながら、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};