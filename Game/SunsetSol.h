#pragma once
// 【ファイルの役割】ユウヒオウ(2面のボス)
//   できること:空高くで、ゆっくり円を描いて左右に動く・HPを4等分した弾の切りかえ(夕日の火の玉→日光の線→夕焼けの羽→火のかけら)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 2面 ボス ユウヒオウ(Sunset Sol):空高くで、ゆっくり円を描いて動く
//   HPが4等分ずつ減るごとに、撃つ弾が切りかわる: 夕日の火の玉(ゆっくり大弾) → 日光の線(直線高速) → 夕焼けの羽(扇状3way) → 火のかけら(ばらまき)
class SunsetSol : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾の段階の数(= 弾の種類の数)

	SunsetSol();
	~SunsetSol() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;   // ゆっくり円を描いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	void Move();   // ゆっくり円を描いて動く
};