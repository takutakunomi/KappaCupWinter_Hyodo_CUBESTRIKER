#include "stdafx.h"
#include "ClearText.h"
#include "UiMove.h"

namespace
{
	const char* TEXT_PATH = "Assets/sprite/outgame/gameclear/gameclearlogo.DDS";
	const float TEXT_WIDTH = 1408.0f;    // 元の絵(1760×620)を、0.8倍にした大きさ
	const float TEXT_HEIGHT = 496.0f;
	const float TEXT_Y = 100.0f;         // 文字の高さ(画面中央が原点、上がプラス)

	// ---- 弾んで出る動き(秒) ----
	const float POP_START_SCALE = 0.2f;  // 出始めの、小さい大きさ
	const float POP_GROW_TIME = 0.2f;    // 小さい大きさから、1.1倍まで大きくなる時間
	const float POP_SETTLE_TIME = 0.1f;  // 1.1倍から、1.0倍に戻る時間(合わせて0.3秒)
	const float POP_MAX_SCALE = 1.1f;
	const float POP_TIME = POP_GROW_TIME + POP_SETTLE_TIME;

	// ---- 揺れ ----
	const float BOB_FADE_TIME = 0.5f;    // 揺れが、0から本来の大きさになるまでの時間(急に動き出さないため)
	const float BOB_HEIGHT = 12.0f;      // 揺れの大きさ(上下に、この距離まで)
	const float BOB_PERIOD = 2.4f;       // 1往復にかかる時間(ゆっくり)
}

void ClearText::Init()
{
	textRender.Init(TEXT_PATH, TEXT_WIDTH, TEXT_HEIGHT);
}

// 文字を「パッ」と出して、そのあと、ゆっくり上下に揺らし続ける
void ClearText::Update(float time)
{
	float scale = UiMove::PopScale(time, POP_START_SCALE, POP_MAX_SCALE, POP_GROW_TIME, POP_SETTLE_TIME);

	// 揺れ:出きったあとから、だんだん大きくする
	float bobTime = time - POP_TIME;
	float bobRate = UiMove::Limit01(bobTime / BOB_FADE_TIME);
	float bobY = BOB_HEIGHT * bobRate * sinf(2.0f * UiMove::PI * bobTime / BOB_PERIOD);

	textRender.SetPosition(Vector3(0.0f, TEXT_Y + bobY, 0.0f));
	textRender.SetScale(Vector3(scale, scale, 1.0f));
	textRender.Update();
}

void ClearText::Draw(RenderContext& rc)
{
	textRender.Draw(rc);
}