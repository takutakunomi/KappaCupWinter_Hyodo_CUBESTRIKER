#pragma once

// 画面を暗くする(暗転)
//   1. 黒い絵の透明度を上げて、画面を暗くする
//   2. 真っ暗な絵を、数フレーム出し続ける(次の画面の準備が重くて、画面が止まっても、灰色にならないようにする)
//   3. 次の画面を作ったあと、暗いまま、数フレーム待つ
class BlackScreen
{
public:
	// blackPath:黒い絵  fadeTime:真っ暗になるまでの時間(秒)
	// holdFrames:真っ暗な絵を出し続けるフレーム数  loadWaitFrames:次の画面を作ったあとに待つフレーム数
	void Init(const char* blackPath, float fadeTime, int holdFrames, int loadWaitFrames);

	bool UpdateFadeOut();    // 画面を暗くする。真っ暗な絵を出し終えたら true(次の画面を作ってよい)
	bool UpdateLoadWait();   // 次の画面を作ったあと、暗いまま待つ。待ち終えたら true(自分の画面を消してよい)
	void Draw(RenderContext& rc);

private:
	SpriteRender blackRender;     // 暗転用の黒い絵(透明度を変えて重ねる)
	float fadeTime = 0.0f;        // 真っ暗になるまでの時間(秒)
	int holdFrames = 0;           // 真っ暗な絵を出し続けるフレーム数
	int loadWaitFrames = 0;       // 次の画面を作ったあとに待つフレーム数
	float fadeTimer = 0.0f;       // 暗くなり始めてからの時間(秒)
	int blackFrameCount = 0;      // 真っ暗な絵を、画面に出したフレームの数
	int loadFrameCount = 0;       // 次の画面を作ってから、待ったフレームの数
};