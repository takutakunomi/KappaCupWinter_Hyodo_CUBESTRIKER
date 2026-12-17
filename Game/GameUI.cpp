// 【ファイルの役割】ゲーム中の画面の表示(ライフ・スコア枠・タイム枠)
//   できること:各表示の読み込みと描画・プレイヤーのライフの数を Life に渡して動かす
//   つながり:ライフの表示は Life に任せる。Player からライフの数を受け取る。Game が作る
#include "stdafx.h"
#include "GameUI.h"
#include "Player.h"

bool GameUI::Start()
{
	// ライフ(画面左下)
	life.Init();

	// スコア枠(画面左上)
	const float scoreW = 400.0f;
	const float scoreH = 76.0f;
	const float scoreX = -740.0f;   // 画像の中心
	const float scoreY = 470.0f;

	scoreRender.Init("Assets/sprite/ingame/ui/score/score.DDS", scoreW, scoreH);
	scoreRender.SetPosition(Vector3(scoreX, scoreY, 0.0f));
	scoreRender.Update();

	// タイム枠(スコア枠の下)
	const float timeW = 400.0f;
	const float timeH = 76.0f;
	const float timeX = -740.0f;    // スコアと同じ中心X
	const float timeY = 380.0f;     // スコア(470)の下に90ずらす

	timeRender.Init("Assets/sprite/ingame/ui/time/time.DDS", timeW, timeH);
	timeRender.SetPosition(Vector3(timeX, timeY, 0.0f));
	timeRender.Update();

	return true;
}

void GameUI::Update()
{
	// プレイヤーのライフを、表示に反映する
	Player* player = FindGO<Player>("player");
	if (player != nullptr)
	{
		life.SetCount(player->GetLife());
	}
	life.Update();
}

void GameUI::Render(RenderContext& rc)
{
	// ライフ(ゲージ)
	life.Draw(rc);

	//スコア
	scoreRender.Draw(rc);

	//タイム
	timeRender.Draw(rc);
}