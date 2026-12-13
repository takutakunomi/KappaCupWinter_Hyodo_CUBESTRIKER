#pragma once

// 面の始まりの演出(「STAGE 1」の文字と、面の名前)
//   1. 「STAGE 1」と左右のラインが、ふわっと出る
//   2. 面の名前が、右から滑り込みながら出る
//   3. しばらく見せて、消える(消えたあとは、何もしない)
//   面ごとの絵を渡せば、どの面でも使える
class StageStart
{
public:
	// labelPath:「STAGE ○」の絵  namePath:面の名前の絵(2枚とも同じ大きさで、同じ位置に重ねて置く)
	void Init(const char* labelPath, const char* namePath);

	void Update();                // 演出を進める(終わったあとは、何もしない)
	void Skip() { isFinished = true; }   // 演出を出さずに終わらせる(確認用)
	void Draw(RenderContext& rc);

private:
	void SetAlpha(SpriteRender& render, float alpha);   // 絵の濃さを変える(0 で透明、1 で不透明)

private:
	SpriteRender labelRender;    // 「STAGE 1」の文字と、左右のライン
	SpriteRender nameRender;     // 面の名前
	float timer = 0.0f;          // 演出が始まってからの時間(秒)
	bool isFinished = false;     // 演出が終わったか
};