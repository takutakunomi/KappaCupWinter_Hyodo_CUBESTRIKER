#pragma once

// 一時停止メニューの結果
enum EnPauseResult
{
	enPause_None,     // まだ選んでいる
	enPause_Resume,   // 再開する
	enPause_ToTitle,  // タイトルへ戻る
};

// 一時停止の画面(「PAUSE」と、「再開」「タイトルへ」の項目)
//   十字キーかスティックで選んで、Aボタンで決める。StartボタンかBボタンで再開する
//   一時停止を開くか閉じるか、音やBGMをどうするかは、Game が受け持つ
class PauseMenu
{
public:
	static const int ITEM_COUNT = 2;   // 項目の数(0:再開 1:タイトルへ)

public:
	void Open();                  // 一時停止を開いたときに呼ぶ(選んでいる項目を、先頭に戻す)
	EnPauseResult Update();       // 項目を選んで、決めたら結果を返す
	void Draw(RenderContext& rc);

private:
	void Init();       // 絵を読み込んで、位置を決める
	int ReadMove();    // 上に1つ:-1  下に1つ:+1  動かない:0

private:
	SpriteRender backRender;                            // 背景(枠)
	SpriteRender logoRender;                            // 「PAUSE」の文字
	SpriteRender itemRender[ITEM_COUNT];                // 項目(選んでいないとき)
	SpriteRender itemSelectedRender[ITEM_COUNT];        // 項目(選んでいるとき)

	bool isLoaded = false;         // 絵を読み込んだか(初めて開くときに読み込む)
	int selected = 0;              // 選んでいる項目
	bool wasStickTilted = false;   // 前のフレームで、スティックを倒していたか
};