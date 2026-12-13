#include "stdafx.h"
#include "DefeatEffect.h"
#include "Game.h"
#include "ScreenView.h"

namespace
{
	// ---- 演出の種類ごとの情報 ----
	struct EffectInfo
	{
		const char* pathFormat;   // 絵のパス(番号の部分が %02d)
		int frameCount;           // 絵の枚数(DefeatEffect::MAX_FRAME_COUNT 以下にする)
		float frameSize;          // 絵の大きさ(ピクセル)。大きいほど、派手に見える
		float frameTime;          // 1枚を見せる時間(秒)。短いほど、速く流れる
	};

	// EnDefeatEffect と同じ順番で書く
	const EffectInfo EFFECT_INFO[enEffect_Count] =
	{
		{ "Assets/sprite/ingame/effect/zako_defeat/zako_defeat_%02d.dds",       8, 300.0f, 0.06f },   // 雑魚
		{ "Assets/sprite/ingame/effect/midboss_defeat/midboss_defeat_%02d.DDS", 12, 480.0f, 0.07f },   // 中ボス
	};

	const float SCALE_DISTANCE = 1000.0f;   // この距離のとき、絵が等倍(敵の弾と同じ)
	const float MIN_SCALE = 0.3f;           // 遠くても、この大きさは残す
	const float MAX_SCALE = 2.0f;           // 近づいても、この大きさまでにする
}

void DefeatEffect::Play(const Vector3& position, EnDefeatEffect effectType)
{
	// 爆発と一緒に音を鳴らす(雑魚は短い音、中ボスは大きな音)
	SePlayer::Play(effectType == enEffect_Zako ? enSe_EnemyDefeat : enSe_BossDefeat);

	DefeatEffect* effect = NewGO<DefeatEffect>(0, "defeateffect");
	effect->SetPosition(position);
	effect->SetType(effectType);
}

bool DefeatEffect::Start()
{
	ReadyFrame(0);
	UpdateSprite();
	return true;
}

void DefeatEffect::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	timer += g_gameTime->GetFrameDeltaTime();

	// 全部の絵を見せ終わったら、消える
	const EffectInfo& info = EFFECT_INFO[type];
	int frame = static_cast<int>(timer / info.frameTime);
	if (frame >= info.frameCount)
	{
		DeleteGO(this);
		return;
	}

	currentFrame = frame;
	ReadyFrame(currentFrame);
	UpdateSprite();
}

// 絵は、見せる直前に1枚ずつ読み込む(8枚を一度に読み込むと、一瞬止まってしまうため)
void DefeatEffect::ReadyFrame(int index)
{
	if (isFrameReady[index])
	{
		return;
	}

	const EffectInfo& info = EFFECT_INFO[type];
	char path[128];
	sprintf_s(path, sizeof(path), info.pathFormat, index + 1);
	frameRender[index].Init(path, info.frameSize, info.frameSize);
	isFrameReady[index] = true;
}

void DefeatEffect::UpdateSprite()
{
	ScreenView::Point point;
	isVisible = ScreenView::WorldToScreen(position, point);
	if (!isVisible)
	{
		return;
	}

	float scale = SCALE_DISTANCE / point.distance;
	scale = max(MIN_SCALE, min(MAX_SCALE, scale));

	SpriteRender& render = frameRender[currentFrame];
	render.SetPosition(Vector3(point.x, point.y, 0.0f));
	render.SetScale(Vector3(scale, scale, 1.0f));
	render.Update();
}

void DefeatEffect::Render(RenderContext& rc)
{
	if (isVisible)
	{
		frameRender[currentFrame].Draw(rc);
	}
}