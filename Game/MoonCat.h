#pragma once
// 【ファイルの役割】ツキネコ(4面の中ボス)
//   できること:左右へ素早くジャンプする動き・HPに合わせた弾の切りかえ(ねこの爪→小さな月→肉球)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 4面 中ボス ツキネコ:HPが3等分ずつ減るごとに、撃つ弾が切りかわる
class MoonCat : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾の段階の数(= 弾の種類の数)

	MoonCat();
	~MoonCat() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
