#pragma once
// 【ファイルの役割】ヒガンバナ(6面Aの雑魚)
//   できること:その場でゆれる動き・レーザー(予告線のあと、赤い花びらが高速で走る)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 6面A ヒガンバナ
class Spiderlily : public Enemy
{
public:
	Spiderlily();
	~Spiderlily() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
