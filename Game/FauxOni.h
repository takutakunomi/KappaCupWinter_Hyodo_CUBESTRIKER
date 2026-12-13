#pragma once
#include "BossBase.h"

// 1面 ボス ニセオニ(Faux Oni)
//   HPが4分の1減るごとに、撃つ弾の種類が1つずつ増える
//   中玉 → 中玉と米玉 → 中玉と米玉と小玉 → 中玉と米玉と小玉と大玉
class FauxOni : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾が増える段階の数(= 弾の種類の数)

	FauxOni();
	~FauxOni() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnDefeated() override; // 倒されたときの音を鳴らす
};