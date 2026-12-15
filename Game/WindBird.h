#pragma once
// 【ファイルの役割】カゼトリ(1面の中ボス)
//   できること:左右に飛ぶ・8秒ごとの急降下・HPに合わせた弾の切りかえ(風→羽根→ひよこ)
//   つながり:BossBase を継承。弾の表だけをここに書く
#include "BossBase.h"

// 1面 中ボス カゼトリ(Windbird)
//   できること:風を切って左右に飛び、ときどき急降下する / HPが3分の1減るごとに、撃つ弾が切りかわる
//   風(自機狙い) → 羽根(扇状3way) → ひよこ(ばらまき)
class WindBird : public BossBase
{
public:
	static const int STEP_COUNT = 3;   // 弾が増える段階の数(= 弾の種類の数)

	WindBird();
	~WindBird() {}

protected:
	const char* GetModelPath() override;
	EnemyCollider GetCollider() override;
	const ShotSetting* GetShotSettings() override;
	int GetStepCount() const override { return STEP_COUNT; }
	void OnUpdate() override;     // 動いてから、弾を撃つ
	void OnDefeated() override;   // 倒されたとき、爆発の演出を出す

private:
	void Move();   // 左右に飛んで、ときどき急降下する
};