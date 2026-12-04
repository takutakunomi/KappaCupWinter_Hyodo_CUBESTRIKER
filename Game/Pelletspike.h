#pragma once
#include "Enemy.h"

// 1面C ツブトゲ
class Pelletspike : public Enemy
{
public:
	Pelletspike();
	~Pelletspike() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 蛇行しながら、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};