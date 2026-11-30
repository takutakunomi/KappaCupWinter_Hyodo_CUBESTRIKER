#pragma once

// 面クリアの演出:「STAGE CLEAR」の文字 → 暗転 → 次の面へ切りかえ → 明転
class StageClear : public IGameObject
{
public:
	StageClear() {}
	~StageClear() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	// 演出の流れ
	enum EnState
	{
		enState_TextIn,     // 文字が、だんだん出てくる
		enState_TextHold,   // 文字を見せる
		enState_FadeOut,    // 画面が、だんだん暗くなる
		enState_Black,      // 真っ暗(この間に、次の面へ切りかえる)
		enState_FadeIn,     // 画面が、だんだん明るくなる
	};

	void UpdateTextIn();
	void UpdateTextHold();
	void UpdateFadeOut();
	void UpdateBlack();
	void UpdateFadeIn();

	void ChangeState(EnState nextState);                   // 状態を変えて、タイマーを 0 に戻す
	void SetAlpha(SpriteRender& render, float alpha);      // 絵の濃さを変える(0 で透明、1 で不透明)

private:
	SpriteRender textRender;    // 「STAGE CLEAR」の文字
	SpriteRender blackRender;   // 画面全体をおおう黒
	EnState state = enState_TextIn;
	float stateTimer = 0.0f;    // いまの状態になってからの時間(秒)
};