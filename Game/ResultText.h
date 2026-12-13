#pragma once

// リザルトの「RESULT」の見出し(リボンと文字)
//   1. リボンが、真ん中から左右へ「シュッ」と広がる
//   2. 「R E S U L T」の文字が、左から順に、少しずつ遅れて「ポン」と弾んで出る
//   3. 出そろったら、文字が上下にゆっくり揺れ続ける
class ResultText
{
public:
	static const int LETTER_COUNT = 6;   // 文字の数(R E S U L T)

public:
	void Init();
	void Update(float time, const Vector3& shake);   // time:画面が出てからの時間(秒)  shake:画面の揺れ(位置のずれ)
	void Draw(RenderContext& rc);

	float GetEndTime() const;   // 最後の文字が出そろう時間(秒)

private:
	SpriteRender ribbonRender;                  // リボン
	SpriteRender letterRender[LETTER_COUNT];    // 文字(R E S U L T の順)
	float ribbonScale = 0.0f;                   // リボンの横の長さ(0 〜 1。0 のときは描かない)
	float letterScale[LETTER_COUNT] = {};       // 各文字の大きさ(0 〜 1.2。0 のときは描かない)
};