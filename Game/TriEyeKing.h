#pragma once
// 【ファイルの役割】ミツメ大王(6面のボス)
//   できること:その場でどっしり構えて、ときどき手前へ踏み出す動き・HPに合わせた弾の切りかえ(目玉ビーム→きば→黒いトゲ→まぶたのかけら)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 6面 ボス ミツメ大王:HPが4等分ずつ減るごとに、撃つ弾が切りかわる
class TriEyeKing : public BossBase
{
public:
	static const int STEP_COUNT = 4;   // 弾の段階の数(= 弾の種類の数)

	TriEyeKing();
	~TriEyeKing() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたときの演出
};
