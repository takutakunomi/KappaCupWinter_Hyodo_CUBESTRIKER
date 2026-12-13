#pragma once

// ゲームオーバーの文字(「GAME OVER」)
//   1文字ずつ、時間をずらして、上から落ちてきて、はずんで止まる
class OverText
{
public:
	static const int LETTER_COUNT = 8;   // 文字の数(G A M E O V E R)

public:
	void Init();
	void Update(float time);          // time:画面が出てからの時間(秒)
	void Draw(RenderContext& rc);

	float GetStartTime() const;       // 最初の文字が落ち始める時間(秒)
	float GetEndTime() const;         // 最後の文字が止まる時間(秒)

private:
	SpriteRender letterRender[LETTER_COUNT];   // 文字(G A M E O V E R の順)
};