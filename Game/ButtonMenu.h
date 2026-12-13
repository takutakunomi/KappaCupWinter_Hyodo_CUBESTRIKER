#pragma once

// ボタンの並べ方と動きの設定(ButtonMenu::Init に渡す)
struct ButtonMenuSetting
{
	int count = 0;                              // ボタンの数
	const char* const* paths = nullptr;         // 光なしの絵
	const char* const* glowPaths = nullptr;     // 光ありの絵
	const float* xs = nullptr;                  // 各ボタンの横の位置(画面中央が原点)
	const float* ys = nullptr;                  // 各ボタンの高さ(画面中央が原点、上がプラス)
	float width = 0.0f;                         // ボタンの大きさ
	float height = 0.0f;
	float fadeTime = 0.0f;                      // 出きるまでの時間(秒)
	float inputWaitTime = 0.0f;                 // 出始めてから、受け付けるまでの時間(秒)
	float blinkPeriod = 0.0f;                   // 0:選んだボタンが、なめらかに光る  0より大きい:選んだボタンの光が、この時間(秒)で1回点滅する
	bool isSideBySide = false;                  // false:縦に並ぶ(上下で選ぶ)  true:横に並ぶ(左右で選ぶ)
};

// ボタンのメニュー(「リトライ」「次へ」など)
//   だんだん濃くなって出て、選んでいるボタンだけ光る。十字キーかスティックで選んで、Aボタンで決める
class ButtonMenu
{
public:
	static const int MAX_COUNT = 4;   // 並べられるボタンの数

public:
	void Init(const ButtonMenuSetting& setting);

	// time:メニューが出始めてからの時間(秒)  canInput:false のときは、見た目だけ動かして、選ぶことは受け付けない
	// Aボタンで決めたら true
	bool Update(float time, bool canInput = true);
	int GetSelected() const { return selected; }
	void Draw(RenderContext& rc);

private:
	void UpdateGlow(float time);   // 選んでいるボタンだけ、光らせる(ほかは消す)
	int ReadMove();                // 前のボタンへ:-1  次のボタンへ:+1  動かない:0

private:
	SpriteRender buttonRender[MAX_COUNT];   // ボタン(光なし)
	SpriteRender glowRender[MAX_COUNT];     // ボタン(光あり):選んでいるものだけ重ねる
	float glowAlpha[MAX_COUNT] = {};        // 各ボタンの、いまの光の濃さ(0.0〜1.0)

	int count = 0;                 // ボタンの数
	float fadeTime = 0.0f;         // 出きるまでの時間(秒)
	float inputWaitTime = 0.0f;    // 出始めてから、受け付けるまでの時間(秒)
	float blinkPeriod = 0.0f;      // 光の点滅の時間(0 のときは、点滅しない)
	bool isSideBySide = false;     // 横に並んでいるか
	float menuAlpha = 0.0f;        // ボタン全体の濃さ(0.0〜1.0)
	int selected = 0;              // 選んでいるボタンの番号
	bool wasStickTilted = false;   // 前のフレームで、スティックを倒していたか
};