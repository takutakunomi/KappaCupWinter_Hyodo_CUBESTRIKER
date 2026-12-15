#pragma once
// 【ファイルの役割】2面「夕焼けの空」の進行
//   できること:2面の出現の表(ランタン・トンボ・カカシ → ユウクジラ → ユウヒオウ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Lantern・Dragonfly・Scarecrow・DuskWhale・SunsetSol を作る
#include "StageBase.h"

class Sunsetsky : public StageBase
{
public:
	Sunsetsky() {}
	~Sunsetsky() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};