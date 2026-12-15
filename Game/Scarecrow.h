#pragma once
// 【ファイルの役割】カカシ(2面Cの雑魚)
//   できること:止まって溜める動きと、下へ突進する動き・直線高速の射撃(わら束)
//   つながり:Enemy を継承。弾は BulletPattern で撃つ
#include "Enemy.h"

// 2面C カカシ:止まって溜めて(ふるえて)、わら束を撃ってから、下へ突進する
class Scarecrow : public Enemy
{
public:
	Scarecrow();
	~Scarecrow() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	void OnUpdate() override;     // 動いて、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	bool hasShot = false;   // 溜めている間の射撃を、もう撃ったか
};