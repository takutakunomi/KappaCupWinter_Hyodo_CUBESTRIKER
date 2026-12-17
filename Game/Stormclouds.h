#pragma once
// 【ファイルの役割】3面「あらしの雲」の進行
//   できること:3面の出現の表(テルテル・ナマズ・カエル → アラシクラゲ → ライゴウ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Teruteru・Catfish・Frog・StormJelly・ThunderDrum を作る
#include "StageBase.h"

class Stormclouds : public StageBase
{
public:
	Stormclouds() {}
	~Stormclouds() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};
