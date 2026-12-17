#pragma once
#include "PlayerShot.h"
#include "Life.h"

// 自機(移動・ライフ・被弾・当たり判定を受け持つ。照準と弾は、部品の PlayerShot に任せる)
//   できること:移動 / 被弾と無敵(点滅) / 箱の当たり判定 / 描画
//   つながり:Enemy・EnemyBullet が位置と当たり判定を使う。Game・GameUI がライフを見る
class Player : public IGameObject
{
public:
	Player() {}
	~Player() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	// ---- 敵などが使う情報 ----
	const Vector3& GetPosition() const { return position; }
	float GetHalfSize() const { return halfSize; }   // 当たり判定の箱の、中心からの半分の長さ
	int GetLife() const { return life; }
	bool IsInvincible() const { return invincibleTimer > 0.0f; }
	void Damage();   // 被弾する(無敵中は何も起きない)

	// 当たり判定(プレイヤーは、一辺100の箱)
	bool IsHitSphere(const Vector3& center, float sphereRadius) const;   // 球と重なっているか(弾など)
	bool IsHitBox(const Vector3& center, const Vector3& half) const;     // 箱と重なっているか(敵の本体など)

private:
	void Move();                              // プレイヤーの移動
	void PlayDamageSound();                   // 被弾の効果音を鳴らす
	void UpdateInvincible();                  // 無敵時間を進める

private:
	// プレイヤー
	ModelRender modelRender;
	Vector3 position = Vector3::Zero;
	float halfSize = 50.0f;   // 当たり判定の箱の、中心からの半分の長さ(一辺100)
	int life = Life::MAX_LIFE;      // ライフ(最大の数は Life.h で決める)
	float invincibleTimer = 0.0f;   // 無敵の残り時間(秒)

	PlayerShot shot;   // 照準と弾
};