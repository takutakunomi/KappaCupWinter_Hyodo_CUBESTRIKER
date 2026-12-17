#pragma once
// 【ファイルの役割】イセキモリ(5面のボス)
//   できること:遺跡の上でゆっくり動く・HPに合わせた弾の切りかえ(石つぶて→遺跡のかけら→石板の光→こけの粒)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 5面 ボス イセキモリ:HPが4等分ずつ減るごとに、撃つ弾が切りかわる
class RuinWarden : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾の段階の数(= 弾の種類の数)

	RuinWarden();
	~RuinWarden() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
