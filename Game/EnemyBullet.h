#pragma once

// 弾の種類(形と色)。名前は、絵のファイル名に合わせてある
// 絵・大きさ・当たり判定は、EnemyBullet.cpp の表に書いてある(同じ順番で並べる)
// 弾を増やすときは、ここと表に1行ずつ足す
enum EnBulletType
{
	enBullet_OrbMedium,   // 中玉・赤         ダマトゲ
	enBullet_GrainRice,   // 米弾・オレンジ   コメトゲ
	enBullet_PelletSmall, // 小玉・紫       ツブトゲ
	enBullet_PurpleMedium, // 中玉・紫         ムラサキング
	enBullet_PurpleRice,   // 米弾・紫         ムラサキング
	enBullet_PurpleSmall,  // 小玉・紫         ムラサキング
	enBullet_FakeLarge,    // 大玉             ニセオニ
	enBullet_FakeMedium,   // 中玉             ニセオニ
	enBullet_FakeRice,     // 米弾             ニセオニ
	enBullet_FakeSmall,    // 小玉             ニセオニ
	enBullet_Count,       // 種類の数(表の大きさ)
};

// 敵の弾(1発ぶん)。まっすぐ飛んで、プレイヤーに当たるか、時間がたつと、使い終わりになる
//   弾の絵の読み込みは重いので、弾は消さずに、使い終わったものを取っておいて、使い回す
//   使い方: EnemyBullet* bullet = EnemyBullet::Acquire(種類);  bullet->Fire(位置, 向き, 速さ, 撃った敵の番号);
class EnemyBullet : public IGameObject
{
public:
	EnemyBullet() {}
	~EnemyBullet() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ---- 弾の使い回し(EnemyBulletPool.cpp) ----
	static EnemyBullet* Acquire(EnBulletType bulletType);   // 使っていない弾を1つ取り出す(足りなければ、新しく作る)
	static void PreloadStep();                               // 足りない分の弾を、少しずつ先に作っておく(毎フレーム呼ぶ)
	static void DeactivateAll();                             // 飛んでいる弾を、全部使い終わりにする
	static void DeactivateOwned(int owner);                  // 指定した敵が撃った弾を、使い終わりにする
	static bool IsAnyActive();                               // 飛んでいる弾が、1つでもあるか

	// 発射位置、向き、速さを決めて撃つ(Acquire で取り出した弾に使う)
	void Fire(const Vector3& startPos, const Vector3& direction, float speed, int owner);
	void Deactivate();   // 使い終わりにする(消さずに、取っておく)
	int GetOwnerId() const { return ownerId; }   // この弾を撃った敵の番号

private:
	static EnemyBullet* Create(EnBulletType bulletType);   // 弾を1つ作る(絵の読み込みが入るので、少し重い)

	bool IsExpired() const;     // 飛び続ける時間が終わったか
	bool IsBehindCamera() const;   // カメラより後ろに行ったか(もう見えないので、使い終わりにする)
	bool IsOutOfScreen() const;    // 画面の外へ出たか(もう見えないので、使い終わりにする)
	bool IsHitPlayer() const;   // プレイヤーに当たったか
	void UpdateSprite();        // 3D の位置を、画面の位置に直して絵を動かす

private:
	SpriteRender spriteRender;
	EnBulletType type = enBullet_OrbMedium;   // 弾の種類
	Vector3 position = Vector3::Zero;         // 3D 空間での位置
	Vector3 velocity = Vector3::Zero;         // 1秒あたりの移動量
	float lifeTimer = 0.0f;                   // 発射してからの時間(秒)
	bool isActive = false;                    // 飛んでいるか(false なら、使い終わりで、取ってある状態)
	bool isVisible = false;                   // 画面に描くか
	bool isStarted = false;                   // 絵の読み込み(Start)が終わったか
	int ownerId = 0;                          // この弾を撃った敵の番号(その敵が倒されたら、弾も消す)
};