#pragma once
#include "TitleName.h"
#include "TitleMenu.h"
#include "HowToPlay.h"
#include "BlackScreen.h"
#include "BgmPlayer.h"
#include "TitlePlayer.h"

// タイトル画面(画面の流れと、BGMを受け持つ。見た目の動きは、部品のクラスに任せる)
//   1. ロゴが左から出てきて、光る
//   2. Aボタンで、ロゴが右へ出ていく
//   3. 「ゲームスタート」「操作説明」のボタンが左から流れてくる
//   4. ボタンを選んで、Aボタンで決める
//   5. Bボタンで、3 → 2 を逆戻しにして、ロゴの画面へ戻る
//   6. 「操作説明」を決めると、操作説明の画面がふわっと出る。Bボタン(またはAボタン)で閉じて、3 へ戻る
//   7. 「ゲームスタート」を決めると、画面を暗くして、暗いままゲームの準備をする(準備の間、画面が止まるため)
//
//   部品:TitleName(ロゴ)  TitleMenu(ボタン)  HowToPlay(操作説明)  BlackScreen(暗転)  BgmPlayer(BGM)  TitlePlayer(回る自機)
class Title : public IGameObject
{
public:
	Title() {}
	~Title() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	// タイトル画面の段階
	enum EnState
	{
		enState_Logo,      // ロゴが出てきて、光っている(Aボタン待ち)
		enState_LogoOut,   // ロゴが右へ出ていく
		enState_MenuIn,    // ボタンが左から流れてくる
		enState_Menu,      // ボタンを選ぶ
		enState_MenuOut,   // ボタンが左へ戻っていく(流れてきた動きの逆戻し)
		enState_LogoIn,    // ロゴが右から戻ってくる(出ていった動きの逆戻し)
		enState_HowToPlay,  // 操作説明の画面を出している(出る・閉じるの動きも含む)
		enState_FadeOut,   // 画面が暗くなる(「ゲームスタート」を決めたあと)
		enState_Loading,   // 暗いまま、ゲームの準備が終わるのを待つ
	};

	// 段階ごとの更新
	void UpdateLogo();
	void UpdateLogoOut();
	void UpdateMenuIn();
	void UpdateMenu();
	void UpdateMenuOut();
	void UpdateLogoIn();
	void UpdateHowToPlay();
	void UpdateFadeOut();
	void UpdateLoading();

	void StartGame();

private:
	SpriteRender titleRender;   // 背景
	TitleName logo;             // ロゴ
	TitleMenu menu;             // ボタン
	HowToPlay howToPlay;    // 操作説明の画面
	BlackScreen fade;            // 暗転
	BgmPlayer bgm;               // BGM
	TitlePlayer player;          // くるくる回る自機

	EnState state = enState_Logo;
};