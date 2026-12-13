#include "stdafx.h"
#include "TitlePlayer.h"

namespace
{
	// 絵のパス(番号の部分が %02d。00 から 35 まで)
	const char* PATH_FORMAT = "Assets/sprite/outgame/title/player/player_%02d.DDS";

	// ---- 見え方(ここの数字を変えると、位置と大きさが変わる) ----
	const float SPRITE_SIZE = 512.0f;                          // 絵の大きさ(ピクセル。正方形)
	const Vector3 SPRITE_POSITION(0.0f, 0.0f, 0.0f);       // 位置(画面の中央が原点。画面は 1920×1080。x:右がプラス y:上がプラス)
	const float SPRITE_SCALE = 0.9f;                           // 大きさの倍率(1.0 で 512 ピクセル)

	const float TURN_TIME = 6.0f;                              // 1周する時間(秒)
	const float FRAME_TIME = TURN_TIME / TitlePlayer::FRAME_COUNT;   // 1枚を見せる時間(秒)
}

void TitlePlayer::Init()
{
	for (int i = 0; i < FRAME_COUNT; i++)
	{
		char path[128];
		sprintf_s(path, sizeof(path), PATH_FORMAT, i);

		frameRender[i].Init(path, SPRITE_SIZE, SPRITE_SIZE);
		frameRender[i].SetPosition(SPRITE_POSITION);
		frameRender[i].SetScale(Vector3(SPRITE_SCALE, SPRITE_SCALE, 1.0f));
		frameRender[i].Update();
	}
}

// FRAME_TIME 秒たつごとに、次の絵へ進める(最後の絵の次は、最初の絵)
void TitlePlayer::Update()
{
	frameTimer += g_gameTime->GetFrameDeltaTime();

	while (frameTimer >= FRAME_TIME)
	{
		frameTimer -= FRAME_TIME;
		currentFrame = (currentFrame + 1) % FRAME_COUNT;
	}
}

void TitlePlayer::Draw(RenderContext& rc)
{
	frameRender[currentFrame].Draw(rc);
}