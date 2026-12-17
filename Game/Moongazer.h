#pragma once
// 【ファイルの役割】ヨゾラオウ(4面のボス)
//   できること:夜空でゆっくり漂う動き・HPに合わせた弾の切りかえ(流れ星→星のかけら→月のかけら→目の光)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 4面 ボス ヨゾラオウ:HPが4等分ずつ減るごとに、撃つ弾が切りかわる
class Moongazer : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾の段階の数(= 弾の種類の数)

	Moongazer();
	~Moongazer() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
