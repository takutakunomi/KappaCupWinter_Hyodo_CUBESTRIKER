#pragma once

#include "Level3DRender/LevelRender.h"
#include "Stage.h"
#include "SePlayer.h"    // ほかの画面が、Game.h だけで、効果音の種類(EnSe)を使えるようにしている
#include "PauseMenu.h"

class Player;
class GameCamera;
class BackGround;
class GameUI;
class Timer;
class Score;

// ゲーム中の流れ(面の進み方、一時停止の開閉、始まりと終わりの暗転)を受け持つ
//   部品:PauseMenu(一時停止の画面)  効果音は SePlayer が受け持つ
class Game : public IGameObject
{
public:
	Game() {}
	~Game() {}
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void Finish();   // ゲームを終わらせる(ゲーム中のものを全部消す)
	void StopBgm();   // BGMを止める(すでに止まっていれば何もしない)
	void GoToNextStage();   // いまの面を片づけて、次の面へ進む(最後の面なら、ゲームクリア)

	// 一時停止中か。ゲーム中の部品(自機・敵・弾など)は、Update の最初で調べて、止まっていたら何もしない
	static bool IsPaused() { return isPaused; }

	// ゲームの始まりの暗転が、まだ残っているか(面の始まりの演出や、敵の出現の時間は、明るくなってから始める)
	bool IsFadingIn() const { return blackAlpha > 0.0f; }

	Player* player;
	GameCamera* gameCamera;
	BackGround* backGround;
	GameUI* gameUI;
	Timer* timer;
	Score* score;

	bool isGameOver = false;   // ゲームオーバー画面を出したか

private:
	void CreateBackGround();   // いまの面の背景を作る
	void CreateStageObject();  // いまの面の進行役(敵を出す係)を作る
	void ClearStage();         // いまの面のもの(背景・進行役・敵・弾・BGM)を全部消す

	// ---- 一時停止(Startボタン) ----
	void UpdatePause();        // Startボタンで開閉して、開いている間は、メニューの結果に合わせて動く
	bool CanPause() const;     // いま、一時停止してよいか(ゲームオーバーや面クリアの最中はだめ)
	void OpenPause();          // 一時停止して、BGMも止める
	void ClosePause();         // 一時停止をやめて、BGMを続きから流す
	void StartLeaveToTitle();  // 「タイトルへ」を選んだとき。画面を暗くして、あとの流れを始める
	void UpdateLeaveToTitle(); // 「タイトルへ」のあと、暗い画面を出したまま、タイトルを作って、ゲームを片づける

	// ---- 暗転(ゲームの始まりと、「タイトルへ」のとき) ----
	void UpdateFadeIn();       // ゲームの始まりに、真っ暗な画面から、だんだん明るくする
	void RenderBlack(RenderContext& rc);   // 黒い絵を、いちばん上に重ねて描く

private:
	EnStage stage = enStage_Seaofclouds;   // いまの面
	IGameObject* stageObject = nullptr;    // いまの面の進行役(Seaofclouds など)

	static bool isPaused;                  // 一時停止中か
	PauseMenu pauseMenu;                   // 一時停止の画面
	int leaveStep = 0;                     // 「タイトルへ」の進み具合(0:なし 1:暗くした 2:タイトルを作った)
	float fadeInTimer = 0.0f;              // 明るくなり始めてからの時間(秒)
	float blackAlpha = 1.0f;               // 黒い絵の濃さ(1:真っ暗 0:見えない)
	SpriteRender blackRender;              // 暗転用の黒い絵
};