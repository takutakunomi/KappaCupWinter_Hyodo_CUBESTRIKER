#pragma once
// 【ファイルの役割】ボスが出る前の「WARNING ボス接近!」の演出
//   できること:上下で逆向きに流れる黄色と黒の帯・光る文字と光らない文字の切りかえ・3秒たつと全部消える
//   つながり:StageBase が、ボスを出す前に作る。演出が終わって消えたら、StageBase がボスを出す
class BossWarning : public IGameObject
{
public:
	BossWarning() {}
	~BossWarning() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

private:
	void DrawBand(RenderContext& rc, float y, float shiftX); // 帯を、流れた分だけずらして、2枚つないで描く

private:
	SpriteRender textRender;       // 「WARNING ボス接近!」(光らない版)
	SpriteRender glowRender;       // 「WARNING ボス接近!」(光る版)。光らない版と、交互に出す
	SpriteRender bandRender;       // 黄色と黒の帯(1枚を使い回して描く)
	float timer = 0.0f;            // 演出が始まってからの時間(秒)
};