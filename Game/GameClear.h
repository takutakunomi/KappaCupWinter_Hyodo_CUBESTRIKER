#pragma once

// ゲームクリア画面:背景の上に、ロゴが「パッ」と出て、ゆっくり揺れ続ける。「次へ」ボタンが出て、Aボタンでリザルト画面へ進む
class GameClear : public IGameObject
{
public:
	GameClear() {}
	~GameClear() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	void UpdateLogo();      // ロゴを、出して、揺らす
	void UpdateNext();      // 「次へ」ボタンを、出して、点滅させる
	void StartBgm();        // クリアのBGMを流す
	void StopBgm();         // クリアのBGMを止める
	void GoToResult();      // ゲームを片づけて、リザルト画面へ進む

private:
	SpriteRender spriteRender;   // 背景
	SpriteRender logoRender;     // 「GAME CLEAR」のロゴ
	SpriteRender nextRender;     // 「次へ」ボタン
	SpriteRender nextGlowRender; // 「次へ」の光(これを点滅させる)
	float waitTimer = 0.0f;   // 出てからの時間(秒)
	float nextAlpha = 0.0f;   // 「次へ」ボタンの濃さ(0 〜 1)
};