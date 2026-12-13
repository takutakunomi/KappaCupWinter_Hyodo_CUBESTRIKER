#pragma once

// タイトル画面で、自機(ハコボ)がその場でくるくる回る絵を出す
//   できること:連番の絵を読み込む / 時間で次の絵へ進める(1周したら最初へ) / 描く
//   つながり:Title が持っていて、Start・Update・Render から呼ぶ
//   3Dのモデルは、背景の絵に隠れてしまうため、回っている様子を撮った連番の絵(2D)を使う
class TitlePlayer
{
public:
	static const int FRAME_COUNT = 36;   // 絵の枚数(1周ぶん)

	void Init();                  // 連番の絵を、すべて読み込む
	void Update();                // 時間がたったら、次の絵へ進める
	void Draw(RenderContext& rc); // いまの絵を描く

private:
	SpriteRender frameRender[FRAME_COUNT];
	int currentFrame = 0;
	float frameTimer = 0.0f;      // 前の絵に変わってからの時間(秒)
};