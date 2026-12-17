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
	enBullet_Teruteru,          // しずく(札弾)  テルテル
	enBullet_Catfish,           // なまずひげ(米弾)  ナマズ
	enBullet_Frog,              // ベロ(針弾)  カエル
	enBullet_JellyBubble,       // 電気のあわ(大玉)  アラシクラゲ
	enBullet_JellyDrop,         // いなずまのしずく(米弾)  アラシクラゲ
	enBullet_JellyTentacle,     // 触手のかけら(苦無)  アラシクラゲ
	enBullet_ThunderBolt,       // いなずま(針弾)  ライゴウ
	enBullet_ThunderCloud,      // 雷雲のかけら(中玉)  ライゴウ
	enBullet_ThunderOrb,        // 雷の玉(大玉)  ライゴウ
	enBullet_ThunderRain,       // 大雨(米弾)  ライゴウ
	enBullet_CatClaw,           // ねこの爪(米弾)  ツキネコ
	enBullet_CatMoon,           // 小さな月(大玉)  ツキネコ
	enBullet_CatPaw,            // 肉球(中玉)  ツキネコ
	enBullet_Firefly,           // 星弾  ホタル
	enBullet_Nightshroom,       // 星弾  ヨルノコ
	enBullet_Owl,               // 針弾  フクロウ
	enBullet_GazerEye,          // 目の光(中玉)  ヨゾラオウ
	enBullet_GazerMeteor,       // 流れ星(針弾)  ヨゾラオウ
	enBullet_GazerMoon,         // 月のかけら(鱗弾)  ヨゾラオウ
	enBullet_GazerStar,         // 星のかけら(星弾)  ヨゾラオウ
	enBullet_Mossball,          // ナイフ  コケダマ
	enBullet_Pot,               // ナイフ  ツボ
	enBullet_Gecko,             // 星弾  ヤモリ
	enBullet_KnightBead,        // 銀のつぶ(小玉)  ギンキシ
	enBullet_KnightShield,      // 盾のかけら(鱗弾)  ギンキシ
	enBullet_KnightWave,        // 剣の波(針弾)  ギンキシ
	enBullet_RuinChunk,         // 石つぶて(中玉)  イセキモリ
	enBullet_RuinMoss,          // こけの粒(小玉)  イセキモリ
	enBullet_RuinPebble,        // 遺跡のかけら(鱗弾)  イセキモリ
	enBullet_RuinSlate,         // 石板の光(レーザー)  イセキモリ
	enBullet_Spiderlily,        // 赤い花びら(レーザー)  ヒガンバナ
	enBullet_Skull,             // ほね(ナイフ)  ドクロ
	enBullet_Scorpion,          // 毒針(札弾)  サソリ
	enBullet_BatFeather,        // 黒い羽(米弾)  ヤミコウモリ
	enBullet_BatFang,           // きば(ナイフ)  ヤミコウモリ・ミツメ大王
	enBullet_BatSonic,          // 超音波のわ(大玉)  ヤミコウモリ
	enBullet_TriEyeBeam,        // 目玉ビーム(レーザー)  ミツメ大王
	enBullet_TriEyeLid,         // まぶたのかけら(小玉)  ミツメ大王
	enBullet_TriEyeSpike,       // 黒いトゲ(小玉)  ミツメ大王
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