#pragma once
#include "OverText.h"
#include "ButtonMenu.h"
#include "BlackScreen.h"
#include "BgmPlayer.h"

// ゲームオーバー画面(画面の流れと、BGM・効果音を受け持つ。見た目の動きは、部品のクラスに任せる)
//   1. 背景の上に、「GAME OVER」の文字が、1文字ずつ上から落ちてくる
//   2. 文字が止まったら、「リトライ」「次へ」のボタンが出る(選んでいるほうが光る)
//   3. Aボタンで決める。画面を暗くしてから、リトライならゲームをやり直し、次へならリザルトへ進む
//
//   部品:OverText(文字)  ButtonMenu(ボタン)  BlackScreen(暗転)  BgmPlayer(BGM)
class GameOver : public IGameObject
{
public:
	static const int MENU_COUNT = 2;     // ボタンの数(0:リトライ 1:次へ)

public:
	GameOver() {}
	~GameOver() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	// ゲームオーバー画面の段階
	enum EnState
	{
		enState_Fall,      // 文字が落ちてくる
		enState_Menu,      // ボタンを選ぶ
		enState_FadeOut,   // 画面が暗くなる
		enState_Loading,   // 暗いまま、次の画面の準備が終わるのを待つ
	};

	void UpdateFall();       // 文字を落として、止まったら、ボタンを出す段階へ進める
	void UpdateMenu();       // ボタンを出して、選んで、決める
	void UpdateFadeOut();    // 画面を暗くして、真っ暗になったら、決めたことを行う
	void UpdateLoading();    // 次の画面が出るまで待ってから、自分を消す
	void Execute();          // 選んだこと(リトライ / 次へ)を行う

private:
	SpriteRender backRender;   // 背景
	OverText overText;         // 「GAME OVER」の文字
	ButtonMenu menu;           // 「リトライ」「次へ」のボタン
	BlackScreen blackScreen;   // 暗転
	BgmPlayer bgm;             // BGM

	EnState state = enState_Fall;
	float waitTimer = 0.0f;    // 出てからの時間(秒)
	float menuTimer = 0.0f;    // ボタンが出始めてからの時間(秒)
};