#pragma once
// 【ファイルの役割】フウセン(1面の雑魚B)
//   できること:上へ浮かぶ・左右にゆれる動き・扇状3wayの射撃(小さな風船)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 1面B コメトゲ
class Balloon : public Enemy
{
public:
	Balloon();
	~Balloon() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 直進しながら、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};