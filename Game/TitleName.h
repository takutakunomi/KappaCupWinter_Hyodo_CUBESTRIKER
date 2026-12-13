#pragma once

// タイトルのロゴ
//   左の外から滑り込んで、光が脈打つ。Aボタンで右の外へ出ていき、戻るときは、出ていった動きを逆戻しにする
class TitleName
{
public:
	void Init();

	void UpdateIdle();           // ロゴの画面での動き(滑り込みと、光の点滅)
	bool IsSlideFinished() const;   // ロゴが、中央に着いたか

	void StartLeave();           // 右の外へ出ていき始める
	bool UpdateLeave();          // 出ていく。出きったら true
	bool UpdateReturn();         // 出ていった動きを逆戻しにして、戻ってくる。戻りきったら true

	void Draw(RenderContext& rc);

private:
	void UpdateSlide();          // ロゴを、左の外から中央へ滑り込ませる
	void UpdateBlink();          // 光ありのロゴの透明度を、脈打つように変える
	void SetPosition(float x);   // 光なしと光ありのロゴを、同じ位置に動かす
	void SetLeavePosition();     // leaveTimer に合わせて、出ていく動きの位置にロゴを置く

private:
	SpriteRender logoRender;       // ロゴ(光なし):いつも出す
	SpriteRender logoGlowRender;   // ロゴ(光あり):透明度を変えて重ね、点滅させる

	float slideTimer = 0.0f;       // 滑り込み始めてからの時間(秒)
	float blinkTimer = 0.0f;       // 点滅を始めてからの時間(秒)
	float logoX = 0.0f;            // いまのロゴの横の位置
	float leaveTimer = 0.0f;       // 出ていき始めてからの時間(秒)
	float leaveStartX = 0.0f;      // 出ていき始めたときの位置
};