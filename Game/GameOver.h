#pragma once

// ゲームオーバー画面
//   1. 背景の上に、「GAME OVER」の文字が、1文字ずつ上から落ちてくる
//   2. 文字が止まったら、「リトライ」「次へ」のボタンが出る(選んでいるほうが光る)
//   3. Aボタンで決める。画面を暗くしてから、リトライならゲームをやり直し、次へならタイトルへ進む
class GameOver : public IGameObject
{
public:
	static const int LETTER_COUNT = 8;   // 文字の数(G A M E O V E R)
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

	void UpdateLetters();    // 文字を、時間に合わせて落とす
	void UpdateMenu();       // ボタンを出して、選んで、決める
	void UpdateFadeOut();    // 画面を暗くして、真っ暗になったら、決めたことを行う
	void UpdateLoading();    // 次の画面が出るまで待ってから、自分を消す
	void UpdateMenuGlow();   // 選んでいるボタンだけ光らせる(切り替わりはなめらか)
	int ReadMenuMove();      // 上に1つ:-1  下に1つ:+1  動かない:0
	void Execute();          // 選んだこと(リトライ / 次へ)を行う

private:
	SpriteRender backRender;                      // 背景
	SpriteRender letterRender[LETTER_COUNT];      // 文字(G A M E O V E R の順)
	SpriteRender menuRender[MENU_COUNT];          // ボタン(光なし):いつも出す
	SpriteRender menuGlowRender[MENU_COUNT];      // ボタン(光あり):選んでいるものだけ重ねる
	SpriteRender blackRender;                     // 暗転用の黒い絵

	EnState state = enState_Fall;
	float waitTimer = 0.0f;                       // 出てからの時間(秒)
	float menuTimer = 0.0f;                       // ボタンが出始めてからの時間(秒)
	float fadeTimer = 0.0f;                       // 暗くなり始めてからの時間(秒)
	float menuGlowAlpha[MENU_COUNT] = {};         // 各ボタンの、いまの光の濃さ(0.0〜1.0)
	int selected = 0;                             // 選んでいるボタンの番号
	bool wasStickTilted = false;                  // 前のフレームで、スティックを倒していたか
	int blackFrameCount = 0;                      // 真っ暗な絵を、画面に出したフレームの数
	int loadFrameCount = 0;                       // 次の画面を作ってから、待ったフレームの数
};