#pragma once

// リザルト画面:背景の上に、リボンと「RESULT」の文字が動いて出て、そのあと、タイムとスコアとランクを見せる
//   (ゲームクリア画面・ゲームオーバー画面のあとに出る)
//   1. リボンが、真ん中から左右へ「シュッ」と広がる
//   2. 「R E S U L T」の文字が、左から順に、少しずつ遅れて「ポン」と弾んで出る。出そろったら、上下にゆっくり揺れ続ける
//   3. 文字が出そろったあと、タイムの枠が左から、スコアの枠が右から滑り込む
//   4. タイム、スコアの順に、数字が0から数え上がり、最後に「バン」と大きくなって戻る
//   5. スコアが止まったあと、ランクのメダルが「ドン!」と置かれて、画面が揺れる
//   6. 「リトライ」「次へ」のボタンが出て、選んだほうが点滅する(リトライはゲームをやり直し、次へはタイトルへ)
class Result : public IGameObject
{
public:
	static const int LETTER_COUNT = 6;   // 文字の数(R E S U L T)
	static const int PANEL_COUNT = 2;    // 枠の数(0:タイム 1:スコア)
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
	void UpdateRibbon();    // リボンを、時間に合わせて横に広げる
	void UpdateLetters();   // 文字を、時間に合わせて、弾ませて出して、揺らす
	void UpdatePanels();    // タイムとスコアの枠を、滑り込ませる
	void UpdateNumbers();   // タイムとスコアの数字を、数え上げて、最後に弾ませる
	void UpdateShake();     // 画面の揺れ(位置のずれ)を決める
	void UpdateMedal();     // ランクのメダルを、置いて、弾ませる
	void UpdateMenu();      // ボタンを、出して、選んで、決める
	void InitRank();        // スコアからランクを決めて、そのメダルの絵を読み込む
	void RenderRank(RenderContext& rc);   // メダルとボタンを描く
	int ReadMenuMove();     // 十字キー、または左スティックで、選ぶボタンを動かす向きを読む
	void UpdateExit();      // 画面を暗くして、次の画面へ進む
	void Execute();         // 選んだことを行う

private:
	static int capturedScore;     // 覚えておいたスコア
	static int capturedSeconds;   // 覚えておいたタイム(秒)

	SpriteRender backRender;                      // 背景
	SpriteRender ribbonRender;                    // リボン
	SpriteRender letterRender[LETTER_COUNT];      // 文字(R E S U L T の順)
	SpriteRender panelRender[PANEL_COUNT];        // タイムとスコアの枠
	SpriteRender blackRender;                     // 暗転用の黒い絵
	SpriteRender medalRender;                     // ランクのメダル
	SpriteRender menuRender[MENU_COUNT];          // ボタン(0:リトライ 1:次へ)
	SpriteRender menuGlowRender[MENU_COUNT];      // ボタンの光(選んでいるボタンだけ点滅する)
	FontRender numberFont[PANEL_COUNT];           // タイムとスコアの数字

	float waitTimer = 0.0f;                       // 出てからの時間(秒)
	float ribbonScale = 0.0f;                     // リボンの横の長さ(0 〜 1)
	float letterScale[LETTER_COUNT] = {};         // 各文字の大きさ(0 〜 1.2。0 のときは描かない)
	float panelTimer = -1.0f;                     // 文字が出そろってからの時間(秒)。マイナスの間は、枠はまだ出ない
	float rankTimer = -1.0f;                      // スコアが止まってからの時間(秒)。マイナスの間は、まだ出ない
	Vector3 shakeOffset;                          // 画面の揺れによる、位置のずれ
	float menuAlpha = 0.0f;                       // ボタンの濃さ(0 〜 1)
	float medalScale = 0.0f;                      // メダルの大きさ(0 のときは描かない)
	enum EnExit
	{
		enExit_None,      // 普通に表示している
		enExit_FadeOut,   // 画面が、だんだん暗くなる
		enExit_Loading,   // 次の画面を作ったあと。暗い画面を、少しの間、出し続ける
	};
	EnExit exitState = enExit_None;
	float fadeTimer = 0.0f;                       // 暗くなり始めてからの時間(秒)
	int blackFrameCount = 0;                      // 真っ暗になってから、数えたフレーム
	int loadFrameCount = 0;                       // 次の画面を作ってから、数えたフレーム
	int selected = 0;                             // 選んでいるボタン
	bool wasStickTilted = false;                  // 前のフレームで、スティックを倒していたか
	int shownNumber[PANEL_COUNT] = { -1, -1 };    // 画面に出している数字(-1 のときは、まだ出さない)
};