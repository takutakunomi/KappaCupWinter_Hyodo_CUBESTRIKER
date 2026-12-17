#pragma once
// 【ファイルの役割】ナマズ(3面Bの雑魚)
//   できること:画面の内側へ、波うちながら進む動き・自機の方向への扇状3wayの射撃(なまずひげ)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 3面B ナマズ
class Catfish : public Enemy
{
public:
	Catfish();
	~Catfish() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
