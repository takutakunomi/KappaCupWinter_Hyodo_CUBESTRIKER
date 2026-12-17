#pragma once
// 【ファイルの役割】ドクロ(6面Bの雑魚)
//   できること:ガタガタ震えながら進む動き・自機狙いの射撃(ほね)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 6面B ドクロ
class Skull : public Enemy
{
public:
	Skull();
	~Skull() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
