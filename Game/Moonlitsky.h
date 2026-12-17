#pragma once
// 【ファイルの役割】4面「月夜の星空」の進行
//   できること:4面の出現の表(ホタル・ヨルノコ・フクロウ → ツキネコ → ヨゾラオウ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Firefly・Nightshroom・Owl・MoonCat・Moongazer を作る
#include "StageBase.h"

class Moonlitsky : public StageBase
{
public:
	Moonlitsky() {}
	~Moonlitsky() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};
