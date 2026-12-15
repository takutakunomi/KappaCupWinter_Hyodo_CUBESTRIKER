#pragma once
// 【ファイルの役割】敵の弾(1発ぶん)
//   できること:弾の種類ごとの絵・大きさ・当たり判定の管理、画面での表示、進む向きに合わせた回転(先が上・先が下・回さない)
//   つながり:BulletPool が使い回す。BulletPattern が撃ち方を決める。Player との当たりを判定する

// 弾の種類(形と色)。名前は、絵のファイル名に合わせてある
// 絵・大きさ・当たり判定は、EnemyBullet.cpp の表に書いてある(同じ順番で並べる)
// 弾を増やすときは、ここと表に1行ずつ足す
enum EnBulletType
{
	enBullet_Rainbow,     // 虹の玉           ダマトゲ(中玉)
	enBullet_Balloon,     // 風船             コメトゲ(縦長)
	enBullet_Dandelion,   // タンポポの綿毛   ツブトゲ(小玉)
	enBullet_Chick,       // ひよこ           カゼトリ(中玉)
	enBullet_Feather,     // 羽               カゼトリ(縦長)
	enBullet_Wind,        // 渦巻きの風       カゼトリ(小玉)
	enBullet_Cheek,       // ほっぺの玉       クモ(中玉)
	enBullet_Bolt,        // いなずま         クモ(縦長)
	enBullet_Drop,        // しずく           クモ(小玉)
	enBullet_Cloud,       // 雲               クモ(大玉)
	enBullet_Storm,       // あらしの雲       クモ(中玉)
	enBullet_Lantern,     // 火の玉           ランタン(中玉)
	enBullet_Dragonfly,   // 透きとおる羽     トンボ(縦長)
	enBullet_Scarecrow,   // わら束           カカシ(縦長)
	enBullet_Ember,       // 火のかけら       ユウヒオウ(小玉)
	enBullet_SunFeather,  // 夕焼けの羽       ユウヒオウ(縦長)
	enBullet_SunFire,     // 夕日の火の玉     ユウヒオウ(大玉)
	enBullet_SunRay,      // 日光の線         ユウヒオウ(縦長)
	enBullet_WhaleFin,    // 小さなヒレ       ユウクジラ(縦長)
	enBullet_WhaleScale,  // 夕焼けのうろこ   ユウクジラ(中玉)
	enBullet_WhaleSpout,  // しおふき         ユウクジラ(小玉)
	enBullet_Count,       // 種類の数(表の大きさ)
};

// 敵の弾(1発ぶん)。まっすぐ飛んで、プレイヤーに当たるか、時間がたつと、使い終わりになる
//   弾の絵の読み込みは重いので、弾は消さずに、使い終わったものを取っておいて、使い回す(使い回しは BulletPool が受け持つ)
//   使い方: EnemyBullet* bullet = BulletPool::Acquire(種類);  bullet->Fire(位置, 向き, 速さ, 撃った敵の番号);
class EnemyBullet : public IGameObject
{
public:
	EnemyBullet() {}
	~EnemyBullet() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// 発射位置、向き、速さを決めて撃つ(Acquire で取り出した弾に使う)
	void Fire(const Vector3& startPos, const Vector3& direction, float speed, int owner);
	void Deactivate();   // 使い終わりにする(消さずに、取っておく)
	int GetOwnerId() const { return ownerId; }   // この弾を撃った敵の番号
	bool IsActive() const { return isActive; }   // 飛んでいるか(false なら、使い終わりで、取ってある状態)
	EnBulletType GetType() const { return type; }
	void SetType(EnBulletType bulletType) { type = bulletType; }   // 作った直後に、種類を決める(絵は、Start で読み込まれる)

private:
	bool IsExpired() const;     // 飛び続ける時間が終わったか
	bool IsBehindCamera() const;   // カメラより後ろに行ったか(もう見えないので、使い終わりにする)
	bool IsOutOfScreen() const;    // 画面の外へ出たか(もう見えないので、使い終わりにする)
	bool IsHitPlayer() const;   // プレイヤーに当たったか
	void UpdateSprite();        // 3D の位置を、画面の位置に直して絵を動かす

private:
	SpriteRender spriteRender;
	EnBulletType type = enBullet_Rainbow;   // 弾の種類
	Vector3 position = Vector3::Zero;         // 3D 空間での位置
	Vector3 velocity = Vector3::Zero;         // 1秒あたりの移動量
	float lifeTimer = 0.0f;                   // 発射してからの時間(秒)
	bool isActive = false;                    // 飛んでいるか(false なら、使い終わりで、取ってある状態)
	bool isVisible = false;                   // 画面に描くか
	bool isStarted = false;                   // 絵の読み込み(Start)が終わったか
	int ownerId = 0;                          // この弾を撃った敵の番号(その敵が倒されたら、弾も消す)
};

#include "BulletPool.h"   // 使う側が、EnemyBullet.h だけで済むようにしてある