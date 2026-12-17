#pragma once
// 【ファイルの役割】ヤモリ(5面Cの雑魚)
//   できること:左右へ素早く走って止まる動き・止まっている間の星弾の全方位5way
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 5面C ヤモリ
class Gecko : public Enemy
{
public:
	Gecko();
	~Gecko() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;   // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	bool isStopped = false;   // いま、止まっているか
	float shotTimer = 0.0f;   // 前に撃ってからの時間(秒)
};
