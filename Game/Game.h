#pragma once

#include "Level3DRender/LevelRender.h"
#include "Stage.h"

// 効果音の種類(Game.cpp の SE_INFO と同じ順番にする)
enum EnSe
{
	enSe_EnemyDefeat,     // 雑魚を倒した
	enSe_EnemyHit,        // 敵に弾が当たった
	enSe_MenuMove,        // メニューの選択を動かした
	enSe_MenuDecide,      // メニューで決めた
	enSe_BossDefeat,      // 中ボス・ボスを倒した
	enSe_ResultCount,     // リザルトの数字が回る
	enSe_ResultRank,      // リザルトのメダルを置いた
	enSe_GameClearLogo,   // ゲームクリアのロゴが出た
	enSe_GameOverDrop,    // ゲームオーバーの文字が落ちる
	enSe_StageClear,      // 面クリアの演出
	enSe_BossAppear,      // 中ボス・ボスが出た
	enSe_Pause,           // 一時停止を開く・閉じる
	enSe_Count,           // 音の数(表の大きさ)
};

class Player;
class GameCamera;
class BackGround;
class GameUI;
class Timer;
class Score;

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

	// ---- 効果音(どの画面からでも、Game::PlaySe(enSe_MenuDecide); のように鳴らせる) ----
	static void PreloadSe();          // すべての効果音を、先に読み込んでおく(鳴らす瞬間に、画面が止まらないように)
	static void PlaySe(EnSe se);      // 効果音を1回鳴らす(鳴り終わると、自動で消える)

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
	void InitPause();          // 一時停止の画面の絵を読み込んで、位置を決める
	void UpdatePause();        // Startボタンで開閉して、開いている間は、メニューを操作する
	bool CanPause() const;     // いま、一時停止してよいか(ゲームオーバーや面クリアの最中はだめ)
	void OpenPause();          // 一時停止して、BGMも止める
	void ClosePause();         // 一時停止をやめて、BGMを続きから流す
	void DecidePause();        // 選んでいる項目を実行する(再開 / タイトルへ)
	void UpdateLeaveToTitle(); // 「タイトルへ」のあと、暗い画面を出したまま、タイトルを作って、ゲームを片づける

	// ---- 暗転(ゲームの始まりと、「タイトルへ」のとき) ----
	void UpdateFadeIn();       // ゲームの始まりに、真っ暗な画面から、だんだん明るくする
	void RenderBlack(RenderContext& rc);   // 黒い絵を、いちばん上に重ねて描く
	int ReadPauseMove();       // 上に1つ:-1  下に1つ:+1  動かない:0
	void RenderPause(RenderContext& rc);   // 一時停止の画面を描く

private:
	EnStage stage = enStage_Seaofclouds;   // いまの面
	IGameObject* stageObject = nullptr;    // いまの面の進行役(Seaofclouds など)

	static bool isPaused;                  // 一時停止中か
	int pauseSelected = 0;                 // 選んでいる項目(0:再開 1:タイトルへ)
	bool wasPauseStickTilted = false;      // 前のフレームで、スティックを倒していたか
	bool isPauseLoaded = false;            // 一時停止の絵を、読み込んだか(初めて一時停止するときに読み込む)
	int leaveStep = 0;                     // 「タイトルへ」の進み具合(0:なし 1:暗くした 2:タイトルを作った)
	float fadeInTimer = 0.0f;              // 明るくなり始めてからの時間(秒)
	float blackAlpha = 1.0f;               // 黒い絵の濃さ(1:真っ暗 0:見えない)

	static const int PAUSE_ITEM_COUNT = 2;
	SpriteRender pauseBackRender;                            // 背景(枠)
	SpriteRender pauseLogoRender;                            // 「PAUSE」の文字
	SpriteRender blackRender;                                // 暗転用の黒い絵
	SpriteRender pauseItemRender[PAUSE_ITEM_COUNT];          // 項目(選んでいないとき)
	SpriteRender pauseItemSelectedRender[PAUSE_ITEM_COUNT];  // 項目(選んでいるとき)
};