#pragma once
#include "BossBase.h"

// 1面 中ボス ムラサキング(Purple Baron)
//   HPが3分の1減るごとに、撃つ弾の種類が1つずつ増える
//   中玉 → 中玉と米玉 → 中玉と米玉と小玉
class PurpleBaron : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾が増える段階の数(= 弾の種類の数)

	PurpleBaron();
	~PurpleBaron() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す
};