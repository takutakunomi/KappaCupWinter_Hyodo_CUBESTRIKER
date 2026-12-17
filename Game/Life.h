#pragma once
// 【ファイルの役割】ライフの表示(画面左下のライフゲージ)
//   できること:ライフの数の受け取り・ゲージの長さの変化・ダメージの残像・ライフが少ないときの赤色への切りかえ・ハートの表示
//   つながり:GameUI が部品として持ち、Init・SetCount・Update・Draw を呼ぶ。ライフの数は、GameUI が Player から受け取って渡す

// ライフの表示(画面左下)。数の管理はせず、渡された数を絵にするだけ
//   使い方: Init() で絵を読み込む → 毎フレーム SetCount(数) と Update() → Render で Draw(rc)
class Life
{
public:
	static const int MAX_LIFE = 20;  // ライフの最大の数(Player の最初のライフも、これを使う)

	void Init();                       // 絵の読み込みと、位置の決定
	void SetCount(int count);          // いま残っているライフの数を決める(0 〜 MAX_LIFE に収める)
	void Update();                     // ダメージの残像を動かす
	void Draw(RenderContext& rc);      // 下から順に重ねて描く

private:
	void UpdateGauge(SpriteRender& render, float ratio);   // ゲージの長さを、割合(0〜1)に合わせる

private:
	SpriteRender backRender;    // 枠(一番下)
	SpriteRender trailRender;   // ダメージの残像(黄色)
	SpriteRender hpRender;      // いまのライフ(緑)
	SpriteRender lowRender;     // ライフが少ないときのライフ(赤)
	SpriteRender iconRender;    // ハートのマーク(枠の左)

	int count = MAX_LIFE;       // いま残っているライフの数
	float trailRatio = 1.0f;    // 残像ゲージの長さ(0〜1)
	float damageTimer = 0.0f;   // 残像を止めておく、残り時間(秒)
};
