#pragma once

// リザルトのタイムとスコアの表(枠と数字)
//   1. タイムの枠が左から、スコアの枠が右から、少し行きすぎてから戻りながら滑り込む
//   2. タイム、スコアの順に、数字が1の位から回って止まる
//   3. 数字が止まった瞬間に、「バン」と大きくなって戻る
class ResultBoard
{
public:
	static const int PANEL_COUNT = 2;    // 枠の数(0:タイム 1:スコア)

public:
	void Init(int seconds, int score);   // seconds:クリアまでの時間(秒)  score:点数
	void Update(float time, const Vector3& shake);   // time:文字が出そろってからの時間(秒)  shake:画面の揺れ
	void Draw(RenderContext& rc);

	float GetEndTime() const;   // スコアの数字が止まる時間(秒)

private:
	void UpdatePanels(const Vector3& shake);   // 枠を滑り込ませる
	void UpdateNumbers(const Vector3& shake);  // 数字を回して、止めて、弾ませる

private:
	SpriteRender panelRender[PANEL_COUNT];     // タイムとスコアの枠
	FontRender numberFont[PANEL_COUNT];        // タイムとスコアの数字

	int targetNumber[PANEL_COUNT] = {};        // 最後に見せる数(0:タイム 1:スコア)
	int shownNumber[PANEL_COUNT] = { -1, -1 }; // 画面に出している数字(-1 のときは、まだ出さない)
	float timer = -1.0f;                       // 文字が出そろってからの時間(秒)。マイナスの間は、枠はまだ出ない
};