#pragma once
// 【ファイルの役割】アラシクラゲ(3面の中ボス)
//   できること:ふわふわ浮かぶ動き・HPに合わせた弾の切りかえ(触手のかけら→いなずまのしずく→電気のあわ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 3面 中ボス アラシクラゲ:HPが3等分ずつ減るごとに、撃つ弾が切りかわる
class StormJelly : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾の段階の数(= 弾の種類の数)

	StormJelly();
	~StormJelly() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
