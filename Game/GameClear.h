#pragma once
#include "ClearText.h"
#include "BlinkButton.h"

// ゲームクリア画面(画面の流れと、BGMを受け持つ。見た目の動きは、部品のクラスに任せる)
//   背景の上に、文字が「パッ」と出て、ゆっくり揺れ続ける。「次へ」ボタンが出て、Aボタンでリザルト画面へ進む
//
//   部品:ClearText(文字)  BlinkButton(「次へ」ボタン)
class GameClear : public IGameObject
{
public:
	GameClear() {}
	~GameClear() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	void StartBgm();        // クリアのBGMを流す
	void StopBgm();         // クリアのBGMを止める
	void GoToResult();      // ゲームを片づけて、リザルト画面へ進む

private:
	SpriteRender spriteRender;   // 背景
	ClearText clearText;         // 「GAME CLEAR」の文字
	BlinkButton nextButton;      // 「次へ」ボタン
	float waitTimer = 0.0f;      // 出てからの時間(秒)
};