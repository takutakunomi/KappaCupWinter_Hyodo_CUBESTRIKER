#pragma once
// 【ファイルの役割】1面「昼の雲海」の進行
//   できること:1面の出現の表(ニジダマ・フウセン・タンポポ → カゼトリ → ワタグモ)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Rainbow・Balloon・Dandelion・WindBird・Cumulus を作る
#include "StageBase.h"

class Seaofclouds : public StageBase
{
public:
	Seaofclouds() {}
	~Seaofclouds() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};