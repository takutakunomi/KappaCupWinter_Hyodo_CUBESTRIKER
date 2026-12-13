#pragma once
#include "BossBase.h"

// 1面 ボス ニセオニ(Faux Oni)
//   HPが300減るごとに、撃つ弾の種類が1つずつ増える
//   ほっぺ → いなずま → しずく → 雲 → あらしの雲 の順に、撃つ弾が切りかわる
class Cumulus : public BossBase
{
public:
	static const int STEP_COUNT = 5;       // 弾の段階の数(= 弾の種類の数)
	static const int HP_PER_STEP = 300;    // この量だけHPが減るごとに、次の段階へ進む

	Cumulus();
	~Cumulus() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	int GetHpPerStep() const override { return HP_PER_STEP; }   // HPが300減るごとに、次の弾へ
	void OnDefeated() override; // 倒されたときの音を鳴らす
};