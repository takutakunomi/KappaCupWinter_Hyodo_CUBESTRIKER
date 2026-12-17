#pragma once
// 【ファイルの役割】ライゴウ(3面のボス)
//   できること:左右へ瞬間移動する動き・HPに合わせた弾の切りかえ(いなずま→雷雲のかけら→大雨→雷の玉)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 3面 ボス ライゴウ:HPが4等分ずつ減るごとに、撃つ弾が切りかわる
class ThunderDrum : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾の段階の数(= 弾の種類の数)

	ThunderDrum();
	~ThunderDrum() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
