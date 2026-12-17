#pragma once
// 【ファイルの役割】ギンキシ(5面の中ボス)
//   できること:ゆっくり手前へ進んでくる動き・HPに合わせた弾の切りかえ(剣の波→盾のかけら→銀のつぶ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 5面 中ボス ギンキシ:HPが3等分ずつ減るごとに、撃つ弾が切りかわる
class SilverKnight : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾の段階の数(= 弾の種類の数)

	SilverKnight();
	~SilverKnight() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
