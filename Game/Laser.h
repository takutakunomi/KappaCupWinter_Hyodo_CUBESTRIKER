#pragma once
// 【ファイルの役割】レーザー(予告線 → 高速の弾)
//   できること:自機の方向に予告線を出す・少したつと、線の上を走る高速の弾を撃つ・撃った敵が倒されたら取りやめる
//   つながり:BulletPattern::ShootLaser が作る。弾は BulletPool から借りる。撃った敵は Enemy の番号で探す
#include "EnemyBullet.h"

// レーザー1本ぶん。作られてから WARN_TIME 秒は予告線だけを見せて、そのあと弾を1発撃って、自分を消す
class Laser : public IGameObject
{
public:
	Laser() {}
	~Laser() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// 撃つ位置・向き・弾の種類・速さ・撃った敵の番号を決める(NewGO の直後に呼ぶ)
	void Init(const Vector3& startPos, const Vector3& aimDirection, EnBulletType bulletType, float bulletSpeed, int owner);

private:
	bool IsOwnerAlive() const;   // 撃った敵が、まだ生きているか
	void UpdateLine();           // 予告線を、画面の上の位置に合わせる
	void ShootBullet();          // 高速の弾を1発撃つ

private:
	SpriteRender spriteRender;
	Vector3 from = Vector3::Zero;        // 撃つ位置
	Vector3 direction = Vector3::Zero;   // 撃つ向き(長さ1)
	EnBulletType type = enBullet_Rainbow;
	float speed = 0.0f;
	int ownerId = 0;
	float timer = 0.0f;       // 作られてからの時間(秒)
	bool isVisible = false;   // 予告線を描くか
};
