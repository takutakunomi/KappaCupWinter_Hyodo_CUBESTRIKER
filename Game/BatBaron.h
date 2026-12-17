#pragma once
// 【ファイルの役割】ヤミコウモリ(6面の中ボス)
//   できること:左右へ素早く飛び回る動き・HPに合わせた弾の切りかえ(黒い羽→きば→超音波のわ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 6面 中ボス ヤミコウモリ:HPが3等分ずつ減るごとに、撃つ弾が切りかわる
class BatBaron : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾の段階の数(= 弾の種類の数)

	BatBaron();
	~BatBaron() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
