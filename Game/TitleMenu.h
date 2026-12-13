#pragma once

// タイトルのメニュー(「ゲームスタート」「操作説明」のボタン)
//   左から順に流れてきて、選んでいるボタンだけが光る。流れてきた動きは、逆戻しにして戻せる
class TitleMenu
{
public:
	static const int MENU_COUNT = 2;   // ボタンの数(0:ゲームスタート 1:操作説明)

public:
	void Init();

	bool UpdateSlideIn();    // ボタンを、左から順に流す。全部着いたら true
	bool UpdateSlideOut();   // 流れてきた動きを逆戻しにする。全部戻ったら true(選んでいるボタンは、最初に戻る)
	void UpdateSelect();     // 十字キー・スティックで、選ぶボタンを動かす
	void UpdateGlow(bool canSelect);   // 選んでいるボタンだけ光らせる(canSelect が false のときは、全部消していく)

	int GetSelected() const { return selected; }

	void Draw(RenderContext& rc);

private:
	void SetButtonPosition(int index, float x);   // ボタン(光なしと光あり)を、横の位置 x に動かす
	void SetSlidePosition();                      // menuTimer に合わせて、全部のボタンを置く
	int ReadMove();                               // 上に1つ:-1  下に1つ:+1  動かない:0

private:
	SpriteRender menuRender[MENU_COUNT];       // ボタン(光なし)
	SpriteRender menuGlowRender[MENU_COUNT];   // ボタン(光あり):選んでいるものだけ重ねる

	float menuTimer = 0.0f;                    // ボタンが流れ始めてからの時間(秒)
	float menuGlowAlpha[MENU_COUNT] = {};      // 各ボタンの、いまの光の濃さ(0.0〜1.0)
	int selected = 0;                          // 選んでいるボタンの番号
	bool wasStickTilted = false;               // 前のフレームで、スティックを倒していたか
};