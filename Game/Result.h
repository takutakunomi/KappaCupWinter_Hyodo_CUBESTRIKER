#pragma once
#include "ResultText.h"
#include "ResultBoard.h"
#include "RankMedal.h"
#include "ButtonMenu.h"
#include "BlackScreen.h"

// リザルト画面(画面の流れと、時間の管理を受け持つ。見た目の動きは、部品のクラスに任せる)
//   (ゲームクリア画面・ゲームオーバー画面のあとに出る)
//   1. リボンと「RESULT」の文字が、動いて出る
//   2. タイムとスコアの枠が滑り込み、数字が0から数え上がる
//   3. スコアが止まったあと、ランクのメダルが「ドン!」と置かれて、画面が揺れる
//   4. 「リトライ」「次へ」のボタンが出て、選んだほうが点滅する(リトライはゲームをやり直し、次へはタイトルへ)
//
//   部品:ResultText(見出し)  ResultBoard(タイムとスコア)  RankMedal(メダルと画面の揺れ)
//         ButtonMenu(ボタン)  BlackScreen(暗転)
class Result : public IGameObject
{
public:
	static const int MENU_COUNT = 2;     // ボタンの数(0:リトライ 1:次へ)

public:
	Result() {}
	~Result() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ゲームを片づける前に呼ぶ。いまのスコアとタイムを覚えておく(片づけると消えてしまうため)
	static void Capture();

private:
	// リザルト画面の段階
	enum EnState
	{
		enState_Show,      // 普通に表示している
		enState_FadeOut,   // 画面が、だんだん暗くなる
		enState_Loading,   // 次の画面を作ったあと。暗い画面を、少しの間、出し続ける
	};

	void UpdateExit();   // 画面を暗くして、次の画面へ進む
	void Execute();      // 選んだことを行う

private:
	static int capturedScore;     // 覚えておいたスコア
	static int capturedSeconds;   // 覚えておいたタイム(秒)

	SpriteRender backRender;   // 背景
	ResultText resultText;     // 「RESULT」の見出し
	ResultBoard board;         // タイムとスコア
	RankMedal medal;           // ランクのメダル
	ButtonMenu menu;           // 「リトライ」「次へ」のボタン
	BlackScreen blackScreen;   // 暗転

	EnState state = enState_Show;
	float waitTimer = 0.0f;    // 出てからの時間(秒)
};