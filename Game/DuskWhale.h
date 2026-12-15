#pragma once
// 【ファイルの役割】ユウクジラ(2面の中ボス)
//   できること:ゆったり横へ泳いで止まる動き・止まっている間だけの射撃・HPに合わせた弾の切りかえ(しおふき→うろこ→ヒレ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 2面 中ボス ユウクジラ(Duskwhale):ゆったり泳ぐように横へ動き、止まって潮を吹く
//   HPが3等分ずつ減るごとに、撃つ弾が切りかわる: しおふき(ばらまき) → 夕焼けのうろこ(全方位8way) → 小さなヒレ(扇状3way)
class DuskWhale : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾の段階の数(= 弾の種類の数)

	DuskWhale();
	~DuskWhale() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 泳いでから、弾を撃つ
	bool CanShoot() const override { return isStopped; }   // 止まっている間だけ、撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	void Move();   // ゆったり横へ泳いで、止まる

	bool isStopped = true;   // いま、止まっているか
};