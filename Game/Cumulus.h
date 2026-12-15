#pragma once
// 【ファイルの役割】ワタグモ(1面のボス)
//   できること:ゆっくり左右に動く・HPを4等分した弾の切りかえ(雲→ほっぺ→しずく→いなずま)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 1面 ボス ワタグモ(Cumulus)
//   できること:ゆっくり左右に動く / HPが4等分ずつ減るごとに、撃つ弾が切りかわる
//   雲(ゆっくり大弾) → ほっぺ(自機狙い) → しずく(ばらまき) → いなずま(扇状3way)
class Cumulus : public BossBase
{
public:
	static const int STEP_COUNT = 4;       // 弾の段階の数(= 弾の種類の数)

	Cumulus();
	~Cumulus() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;   // 左右に動いてから、弾を撃つ
	void OnDefeated() override; // 倒されたときの音を鳴らす
};