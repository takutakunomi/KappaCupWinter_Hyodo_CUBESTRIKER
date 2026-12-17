#pragma once
// 【ファイルの役割】ゲーム中の画面の表示(ライフ・スコア枠・タイム枠)
//   できること:各表示の読み込みと描画・プレイヤーのライフの数を Life に渡す
//   つながり:ライフの表示は Life に任せる。Player からライフの数を受け取る。Game が作る
#include "Life.h"

class GameUI : public IGameObject
{
public:
	GameUI() {}
	~GameUI() {}

	bool Start();

	void Update();
	void Render(RenderContext& rc);

	// ライフ表示(ゲージ)。絵と数の表示は Life が受け持つ
	Life life;

	//スコア表示
	SpriteRender scoreRender;

	//タイム表示
	SpriteRender timeRender;
};