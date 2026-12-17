// 【ファイルの役割】ライフの表示(画面左下のライフゲージ)
//   できること:ライフの数の受け取り・ゲージの長さの変化・ダメージの残像・ライフが少ないときの赤色への切りかえ・ハートの表示
//   つながり:GameUI が部品として持ち、Init・SetCount・Update・Draw を呼ぶ。ライフの数は、GameUI が Player から受け取って渡す
#include "stdafx.h"
#include "Life.h"

namespace
{
	// ---- 絵 ----
	const char* BACK_PATH = "Assets/sprite/ingame/ui/life/player_life_01_background.DDS";   // 枠
	const char* TRAIL_PATH = "Assets/sprite/ingame/ui/life/player_life_02_damage.DDS";      // ダメージの残像(黄色)
	const char* HP_PATH = "Assets/sprite/ingame/ui/life/player_life_03_hp.DDS";             // いまのライフ(緑)
	const char* LOW_PATH = "Assets/sprite/ingame/ui/life/player_life_03_hp_low.DDS";        // ライフが少ないとき(赤)
	const char* ICON_PATH = "Assets/sprite/ingame/ui/life/player_life_04_icon.DDS";         // ハートのマーク

	// ---- 大きさと位置(画面中央が原点) ----
	const float BAR_WIDTH = 480.0f;      // 枠の絵の大きさ
	const float BAR_HEIGHT = 64.0f;
	const float BAR_LEFT = -860.0f;      // 枠の左はし
	const float BAR_Y = -470.0f;         // 画面左下
	const float ICON_SIZE = 48.0f;
	const float ICON_X = -890.0f;        // ハートのマークの中心(枠の左)

	// ゲージの絵は、中身(色のついた部分)が左から 24 〜 456 の間にある
	const float FILL_LEFT = 24.0f;
	const float FILL_WIDTH = 432.0f;

	const int LOW_COUNT = 4;             // この数以下になったら(最大の2割)、赤にする

	// ---- 残像の動き ----
	const float TRAIL_DELAY = 0.5f;      // 最後のダメージから、残像が減り始めるまでの時間(秒)
	const float TRAIL_SPEED = 0.6f;      // 残像が減る速さ(1秒に、全体の何割か)
}

void Life::Init()
{
	backRender.Init(BACK_PATH, BAR_WIDTH, BAR_HEIGHT);
	trailRender.Init(TRAIL_PATH, BAR_WIDTH, BAR_HEIGHT);
	hpRender.Init(HP_PATH, BAR_WIDTH, BAR_HEIGHT);
	lowRender.Init(LOW_PATH, BAR_WIDTH, BAR_HEIGHT);
	iconRender.Init(ICON_PATH, ICON_SIZE, ICON_SIZE);

	// 枠とマークは動かないので、位置は、ここで1回だけ決める
	backRender.SetPosition(Vector3(BAR_LEFT + BAR_WIDTH * 0.5f, BAR_Y, 0.0f));
	backRender.Update();
	iconRender.SetPosition(Vector3(ICON_X, BAR_Y, 0.0f));
	iconRender.Update();

	trailRatio = static_cast<float>(count) / MAX_LIFE;
	UpdateGauge(trailRender, trailRatio);
	UpdateGauge(hpRender, trailRatio);
	UpdateGauge(lowRender, trailRatio);
}

void Life::SetCount(int newCount)
{
	int oldCount = count;
	count = max(0, min(newCount, MAX_LIFE));

	// ライフが減ったら、残像を少しの間とめておく
	if (count < oldCount)
	{
		damageTimer = TRAIL_DELAY;
	}
}

void Life::Update()
{
	float ratio = static_cast<float>(count) / MAX_LIFE;

	// 残像がいまのライフより短くなっていたら(回復など)、ライフに合わせる
	if (trailRatio < ratio)
	{
		trailRatio = ratio;
	}
	else if (damageTimer > 0.0f)
	{
		damageTimer -= g_gameTime->GetFrameDeltaTime();   // ダメージの直後は、残像をとめておく
	}
	else
	{
		trailRatio -= TRAIL_SPEED * g_gameTime->GetFrameDeltaTime();   // そのあと、いまのライフまで減らす
		if (trailRatio < ratio)
		{
			trailRatio = ratio;
		}
	}

	UpdateGauge(trailRender, trailRatio);
	UpdateGauge(hpRender, ratio);
	UpdateGauge(lowRender, ratio);
}

// 中身の左はしを固定して、右へ伸び縮みするように見せる(絵ごと横に縮める)
void Life::UpdateGauge(SpriteRender& render, float ratio)
{
	ratio = max(0.0f, min(1.0f, ratio));

	float fillLeftX = BAR_LEFT + FILL_LEFT;                         // 中身の左はし(動かさない)
	float spriteLeftX = fillLeftX - FILL_LEFT * ratio;              // 縮めた絵の左はし
	float centerX = spriteLeftX + BAR_WIDTH * ratio * 0.5f;         // 縮めた絵の中心

	render.SetPosition(Vector3(centerX, BAR_Y, 0.0f));
	render.SetScale(Vector3(ratio, 1.0f, 1.0f));
	render.Update();
}

void Life::Draw(RenderContext& rc)
{
	// 下から順に重ねる
	backRender.Draw(rc);

	trailRender.Draw(rc);   // ライフが減った直後は、残像が見える

	if (count > 0)
	{
		// ライフが少ないときだけ、赤にする
		if (count <= LOW_COUNT)
		{
			lowRender.Draw(rc);
		}
		else
		{
			hpRender.Draw(rc);
		}
	}

	iconRender.Draw(rc);
}
