#pragma once
// 【ファイルの役割】6面「紅の空」の進行
//   できること:6面の出現の表(ヒガンバナ・ドクロ・サソリ → ヤミコウモリ → ミツメ大王)と、敵の作り方を決める
//   つながり:StageBase を継承。進み方は StageBase がやる。Spiderlily・Skull・Scorpion・BatBaron・TriEyeKing を作る
#include "StageBase.h"

class Crimsonsky : public StageBase
{
public:
	Crimsonsky() {}
	~Crimsonsky() {}

protected:
	const StageInfo& GetInfo() const override;
	Enemy* CreateZako(EnZako kind, float x, float y) override;
	Enemy* CreateMidBoss() override;
	Enemy* CreateBoss() override;
};
