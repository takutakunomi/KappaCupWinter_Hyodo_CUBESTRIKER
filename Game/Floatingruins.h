#pragma once
// 【ファイルの役割】5面「浮かぶ遺跡」の進行
//   できること:5面の出現の表(コケダマ・ツボ・ヤモリ → ギンキシ → イセキモリ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Mossball・Pot・Gecko・SilverKnight・RuinWarden を作る
#include "StageBase.h"

class Floatingruins : public StageBase
{
public:
	Floatingruins() {}
	~Floatingruins() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};
