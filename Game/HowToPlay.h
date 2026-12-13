#pragma once

// 操作説明の画面
//   絵がふわっと出て、出きったあと、AボタンかBボタンで、ふわっと閉じる
class HowToPlay
{
public:
	void Init();

	void Open();                // 開き始める
	bool Update();              // 出して、閉じる。閉じきったら true
	void Draw(RenderContext& rc);

private:
	SpriteRender howToPlayRender;       // 操作説明の絵(透明度を変えて、ふわっと出す)
	float alpha = 0.0f;                // いまの濃さ(0.0〜1.0)
	bool isClosing = false;            // 閉じている途中か
};