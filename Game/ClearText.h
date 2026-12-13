#pragma once

// ゲームクリアの文字(「GAME CLEAR」の絵)
//   「パッ」と弾んで出て、そのあと、ゆっくり上下に揺れ続ける
class ClearText
{
public:
	void Init();
	void Update(float time);   // time:画面が出てからの時間(秒)
	void Draw(RenderContext& rc);

private:
	SpriteRender textRender;   // 「GAME CLEAR」の絵
};