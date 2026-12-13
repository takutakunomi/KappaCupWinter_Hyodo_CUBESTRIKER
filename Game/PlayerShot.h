#pragma once

class Enemy;

// 自機の射撃(照準と弾)
//   1. 右スティックで、画面の上のレティクル(照準)を動かす
//   2. RB2ボタンを押している間、自機の位置から、レティクルが指す点へ向かって、一定の間隔で弾を撃つ
//   3. 弾は、細かく進めながら敵との当たりを調べる。当たったら、敵にダメージを与えて消える
//   自機の位置は、Player から毎フレーム受け取る
class PlayerShot
{
public:
	void Init();
	void Update(const Vector3& playerPosition);   // レティクルを動かして、弾を撃って、飛んでいる弾を進める
	void Draw(RenderContext& rc);                 // 弾、レティクルの順に描く

private:
	// 弾1発ぶんのデータ
	struct Bullet
	{
		Vector3 position = Vector3::Zero;       // 現在位置
		Vector3 startPosition = Vector3::Zero;  // 発射した位置
		Vector3 direction = Vector3::Zero;      // 飛ぶ向き
		bool isActive = false;                  // 飛んでいるか
		bool isVisible = false;                 // 画面に表示するか
		SpriteRender render;                    // 弾の画像
	};

	void MoveReticle();                       // レティクルの移動
	Vector3 CalcAimTarget();                  // レティクルが指す3D空間の点を求める
	void UpdateShooting(const Vector3& playerPosition);   // 発射の判断
	void FireBullet(Bullet& bullet, const Vector3& playerPosition);   // 弾を1発撃つ
	void PlayShotSound();                     // 発射の効果音を鳴らす
	void UpdateBullets();                     // 飛んでいる弾の更新
	bool MoveBullet(Bullet& bullet, const std::vector<Enemy*>& enemies);   // 弾を1フレーム分、細かく進めながら敵との当たりを調べる(当たったら true)
	void UpdateBulletSprite(Bullet& bullet);  // 弾の3D位置を画面に反映

private:
	static const int MAX_BULLETS = 64;

	Bullet bullets[MAX_BULLETS];
	float shotTimer = 0.0f;

	SpriteRender reticleRender;
	Vector3 reticlePosition = Vector3::Zero;
};