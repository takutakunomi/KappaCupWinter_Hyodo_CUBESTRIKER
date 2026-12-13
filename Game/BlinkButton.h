#pragma once

// 点滅するボタン
//   時間がたつと、だんだん濃くなって出て、出きったあと、光が点滅する
class BlinkButton
{
public:
	// path:光なしの絵  glowPath:光ありの絵  position:置く場所
	// startTime:出始める時間(秒)  fadeTime:出きるまでの時間(秒)  blinkPeriod:光が1回点滅する時間(秒)
	void Init(const char* path, const char* glowPath, float width, float height, const Vector3& position,
		float startTime, float fadeTime, float blinkPeriod);

	void Update(float time);   // time:画面が出てからの時間(秒)
	bool IsReady() const { return alpha >= 1.0f; }   // 出きって、押せるか
	void Draw(RenderContext& rc);

private:
	SpriteRender buttonRender;       // ボタン(光なし)
	SpriteRender glowRender;         // ボタン(光あり):これを点滅させる
	float startTime = 0.0f;          // 出始める時間(秒)
	float fadeTime = 0.0f;           // 出きるまでの時間(秒)
	float blinkPeriod = 0.0f;        // 光が1回点滅する時間(秒)
	float alpha = 0.0f;              // ボタンの濃さ(0 〜 1)
};