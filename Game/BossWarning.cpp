// 【ファイルの役割】ボスが出る前の「WARNING ボス接近!」の演出
//   できること:上下で逆向きに流れる黄色と黒の帯・光る文字と光らない文字の切りかえ・3秒たつと全部消える
//   つながり:StageBase が、ボスを出す前に作る。演出が終わって消えたら、StageBase がボスを出す
#include "stdafx.h"
#include "BossWarning.h"
#include "Game.h"

namespace
{
	// ---- 絵 ----
	const char* TEXT_PATH = "Assets/sprite/ingame/ui/warning/Warning_NoGlow.DDS";
	const char* GLOW_PATH = "Assets/sprite/ingame/ui/warning/Warning_Glow.DDS";
	const char* BAND_PATH = "Assets/sprite/ingame/ui/warning/Warning_Band.DDS";
	const float TEXT_WIDTH = 1600.0f;
	const float TEXT_HEIGHT = 400.0f;
	const float BAND_WIDTH = 1920.0f;      // 帯1枚の長さ(画面の幅と同じ)
	const float BAND_HEIGHT = 120.0f;

	// ---- 置く場所(画面の中央が原点、上がプラス) ----
	const float TEXT_Y = 0.0f;
	const float BAND_Y = 250.0f;           // 上の帯は +、下の帯は - の高さ

	// ---- 時間(秒) ----
	const float TOTAL_TIME = 3.0f;         // 演出の長さ(終わったら、全部消える)
	const float SWITCH_TIME = 0.25f;       // 光る文字と光らない文字を、切りかえる間隔

	// ---- 帯 ----
	const float STRIPE_PERIOD = 80.0f;     // 帯の しま模様 の1周期(ピクセル)。この距離だけ動いたら、元の位置に戻す
	const float BAND_SPEED = 240.0f;       // 帯が1秒に流れる距離
}

bool BossWarning::Start()
{
	textRender.Init(TEXT_PATH, TEXT_WIDTH, TEXT_HEIGHT);
	glowRender.Init(GLOW_PATH, TEXT_WIDTH, TEXT_HEIGHT);
	bandRender.Init(BAND_PATH, BAND_WIDTH, BAND_HEIGHT);

	textRender.SetPosition(Vector3(0.0f, TEXT_Y, 0.0f));
	glowRender.SetPosition(Vector3(0.0f, TEXT_Y, 0.0f));
	return true;
}

void BossWarning::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	timer += g_gameTime->GetFrameDeltaTime();
	if (timer >= TOTAL_TIME)
	{
		DeleteGO(this);   // 消えたことで、StageBase が「終わった」と分かる
	}
}

// 帯を、shiftX だけ横にずらして描く
//   しま模様は STRIPE_PERIOD ごとに同じ形なので、1周期ぶん手前にもう1枚描くと、ずらしてもすき間があかない
void BossWarning::DrawBand(RenderContext& rc, float y, float shiftX)
{
	float backX = (shiftX > 0.0f) ? shiftX - STRIPE_PERIOD : shiftX + STRIPE_PERIOD;

	bandRender.SetPosition(Vector3(shiftX, y, 0.0f));
	bandRender.Update();
	bandRender.Draw(rc);

	bandRender.SetPosition(Vector3(backX, y, 0.0f));
	bandRender.Update();
	bandRender.Draw(rc);
}

void BossWarning::Render(RenderContext& rc)
{
	// 帯:上は右へ、下は左へ流れる(shift は 0 〜 STRIPE_PERIOD をくり返すので、ずっと流れて見える)
	float shift = fmodf(timer * BAND_SPEED, STRIPE_PERIOD);
	DrawBand(rc, BAND_Y, shift);
	DrawBand(rc, -BAND_Y, -shift);

	// 文字:0.25秒ごとに、光る版と光らない版を切りかえる
	bool isGlow = (static_cast<int>(timer / SWITCH_TIME) % 2 == 0);
	if (isGlow)
	{
		glowRender.Draw(rc);
	}
	else
	{
		textRender.Draw(rc);
	}
}