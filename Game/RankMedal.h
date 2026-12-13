#pragma once

// リザルトのランクのメダル
//   1. 点数からランク(S A B C)を決める
//   2. 上からハンコを押すように、大きく半透明な状態から、ドンと置く(置いた瞬間に音が鳴る)
//   3. 置いたあと、少し弾む。置いた瞬間に、画面が小さく揺れる(揺れは、ほかの部品にも渡す)
class RankMedal
{
public:
	void Init(int score);
	Vector3 CalcShake(float time) const;                // 画面の揺れ(位置のずれ)を求める
	void Update(float time, const Vector3& shake);      // time:スコアが止まってからの時間(秒)
	void Draw(RenderContext& rc);

private:
	SpriteRender medalRender;     // メダルの絵
	float medalScale = 0.0f;      // メダルの大きさ(0 のときは描かない)
	float previousTime = -1.0f;   // 前のフレームの time(置いた瞬間を見つけるため)
};