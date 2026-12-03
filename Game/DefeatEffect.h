#pragma once

// 倒されたときの爆発の演出の種類(絵、枚数、大きさ、速さは、DefeatEffect.cpp の表に書いてある)
// 順番は、DefeatEffect.cpp の表と同じにする。種類を増やすときは、ここと表に1行ずつ足す
enum EnDefeatEffect
{
	enEffect_Zako,      // 雑魚
	enEffect_MidBoss,   // 中ボス
	enEffect_Count,     // 種類の数(表の大きさ)
};

// 敵を倒したときの爆発の演出
//   何枚かの絵を順番に切りかえて見せて、最後まで流れたら自分を消す
//   使い方: DefeatEffect::Play(敵の位置);   種類を決めるとき: DefeatEffect::Play(敵の位置, enEffect_MidBoss);
class DefeatEffect : public IGameObject
{
public:
	static const int MAX_FRAME_COUNT = 12;   // 絵の枚数の、最大(種類ごとの枚数は、表に書いてある)

	DefeatEffect() {}
	~DefeatEffect() {}

	// 指定した位置に、演出を出す(種類を決めなければ、雑魚の演出)
	static void Play(const Vector3& position, EnDefeatEffect effectType = enEffect_Zako);

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// 演出を出す位置と種類を決める(NewGO の直後に呼ぶ)
	void SetPosition(const Vector3& pos) { position = pos; }
	void SetType(EnDefeatEffect newType) { type = newType; }

private:
	void ReadyFrame(int index);   // 指定した番号の絵を、まだ読み込んでいなければ読み込む
	void UpdateSprite();          // いまの絵を、3D の位置に合わせて画面に置く

private:
	SpriteRender frameRender[MAX_FRAME_COUNT];   // 1枚ずつの絵
	bool isFrameReady[MAX_FRAME_COUNT] = {};     // その絵を、読み込み済みか
	EnDefeatEffect type = enEffect_Zako;     // 演出の種類
	Vector3 position = Vector3::Zero;        // 演出を出す3D空間での位置
	float timer = 0.0f;                      // 出てからの時間(秒)
	int currentFrame = 0;                    // いま見せている絵の番号
	bool isVisible = true;                   // 画面に描くか
};