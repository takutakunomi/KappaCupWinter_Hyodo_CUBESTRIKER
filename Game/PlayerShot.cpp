#include "stdafx.h"
#include "PlayerShot.h"
#include "Enemy.h"
#include "NumberHelper.h"

namespace
{
	// レティクル
	const float RETICLE_SPEED = 600.0f;     // 1秒に進むピクセル数
	const float RETICLE_DEAD_ZONE = 0.15f;  // これより小さい入力は無視
	const float RETICLE_LIMIT_X = 910.0f;
	const float RETICLE_LIMIT_Y = 490.0f;
	const float RETICLE_SIZE = 100.0f;
	const float AIM_DEPTH = 1500.0f;        // 狙う点の奥行き(敵のいる奥行きに合わせる)

	// 弾
	const float BULLET_SPEED = 6000.0f;      // 1秒に進む距離
	const float BULLET_RANGE = 3000.0f;     // ここまで飛んだら消える
	const float BULLET_RADIUS = 20.0f;      // 当たり判定の半径
	const float SHOT_INTERVAL = 0.08f;      // 発射の間隔(秒)
	const float MUZZLE_HEIGHT = 50.0f;      // 発射位置の高さ(プレイヤーの中心から)
	const float BULLET_SIZE = 64.0f;
	const float HIT_STEP = 10.0f;           // 弾が進むとき、この距離ごとに当たりを調べる(小さいほど、すり抜けにくい)

	// 効果音
	const int SHOT_SE_NUMBER = 1;                                  // 音の登録番号(BGMが0なので、1)
	const char* SHOT_SE_PATH = "Assets/music/se/ingame/playershot.wav";
	const float SHOT_SE_VOLUME = 0.4f;                             // 音量(0.0〜1.0)

	const float BULLET_SCALE_BASE = 600.0f; // 大きいほど弾が大きく見える
	const float BULLET_SCALE_MIN = 0.1f;
	const float BULLET_SCALE_MAX = 2.0f;
}

void PlayerShot::Init()
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		bullets[i].render.Init("Assets/sprite/ingame/bullet/player/playerbullet.DDS", BULLET_SIZE, BULLET_SIZE);
	}

	reticleRender.Init("Assets/sprite/ingame/ui/reticle/reticle.DDS", RETICLE_SIZE, RETICLE_SIZE);

	g_soundEngine->ResistWaveFileBank(SHOT_SE_NUMBER, SHOT_SE_PATH);
}

void PlayerShot::Update(const Vector3& playerPosition)
{
	MoveReticle();
	UpdateShooting(playerPosition);
	UpdateBullets();
}

// ---------- レティクル ----------

void PlayerShot::MoveReticle()
{
	// 右スティックの入力を読む
	float stickX = g_pad[0]->GetRStickXF();
	float stickY = g_pad[0]->GetRStickYF();

	// 小さな入力は無視する(スティックの勝手な揺れ対策)
	if (fabsf(stickX) < RETICLE_DEAD_ZONE)
	{
		stickX = 0.0f;
	}
	if (fabsf(stickY) < RETICLE_DEAD_ZONE)
	{
		stickY = 0.0f;
	}

	float distance = RETICLE_SPEED * g_gameTime->GetFrameDeltaTime();
	reticlePosition.x += stickX * distance;
	reticlePosition.y += stickY * distance;

	// 画面の外に出ないようにする
	reticlePosition.x = NumberHelper::Limit(reticlePosition.x, -RETICLE_LIMIT_X, RETICLE_LIMIT_X);
	reticlePosition.y = NumberHelper::Limit(reticlePosition.y, -RETICLE_LIMIT_Y, RETICLE_LIMIT_Y);

	reticleRender.SetPosition(reticlePosition);
	reticleRender.Update();
}

// レティクルが指す3D空間の点を求める
Vector3 PlayerShot::CalcAimTarget()
{
	// 画面座標を -1〜1 の範囲(NDC)に変換する
	float halfWidth = g_graphicsEngine->GetFrameBufferWidth() * 0.5f;
	float halfHeight = g_graphicsEngine->GetFrameBufferHeight() * 0.5f;
	float ndcX = reticlePosition.x / halfWidth;
	float ndcY = reticlePosition.y / halfHeight;

	// 画面の手前(z=0)と奥(z=1)の2点を、3D空間の座標に戻す
	Vector4 nearPoint(ndcX, ndcY, 0.0f, 1.0f);
	Vector4 farPoint(ndcX, ndcY, 1.0f, 1.0f);

	g_camera3D->GetViewProjectionMatrixInv().Apply(nearPoint);
	g_camera3D->GetViewProjectionMatrixInv().Apply(farPoint);

	Vector3 nearPos(nearPoint.x / nearPoint.w, nearPoint.y / nearPoint.w, nearPoint.z / nearPoint.w);
	Vector3 farPos(farPoint.x / farPoint.w, farPoint.y / farPoint.w, farPoint.z / farPoint.w);

	// 手前の点から奥の点へ向かう向きが、カメラからレティクルを通る線
	Vector3 rayDirection = farPos - nearPos;

	// その線が、敵のいる奥行き(z = AIM_DEPTH)と交わる点を狙う
	// (「距離」で決めると、レティクルが画面の端のとき、狙う点が手前になり、敵のところでは弾がそれてしまう)
	float rate = (AIM_DEPTH - nearPos.z) / rayDirection.z;
	return nearPos + rayDirection * rate;
}

// ---------- 射撃 ----------

void PlayerShot::UpdateShooting(const Vector3& playerPosition)
{
	shotTimer -= g_gameTime->GetFrameDeltaTime();

	// RB2ボタンを押していて、発射の間隔が空いていれば撃つ
	if (!g_pad[0]->IsPress(enButtonRB2) || shotTimer > 0.0f)
	{
		return;
	}

	// 使っていない弾を探して撃つ
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (!bullets[i].isActive)
		{
			FireBullet(bullets[i], playerPosition);
			shotTimer = SHOT_INTERVAL;
			return;
		}
	}
}

void PlayerShot::FireBullet(Bullet& bullet, const Vector3& playerPosition)
{
	// 発射位置
	bullet.position = playerPosition;
	bullet.position.y += MUZZLE_HEIGHT;
	bullet.startPosition = bullet.position;

	// 発射位置から、レティクルが指す点へ向かう向き
	bullet.direction = CalcAimTarget() - bullet.position;
	bullet.direction.Normalize();

	bullet.isActive = true;
	UpdateBulletSprite(bullet);   // 撃った瞬間から正しい位置に表示する
	PlayShotSound();
}

// 発射の効果音を1回鳴らす(鳴り終わると自動で消える)
void PlayerShot::PlayShotSound()
{
	SoundSource* shotSound = NewGO<SoundSource>(0);
	shotSound->Init(SHOT_SE_NUMBER);
	shotSound->SetVolume(SHOT_SE_VOLUME);
	shotSound->Play(false);
}

void PlayerShot::UpdateBullets()
{
	// 敵の一覧は、弾ごとに探さず、1フレームに1回だけ取る
	const std::vector<Enemy*>& enemies = FindGOs<Enemy>("enemy");

	for (int i = 0; i < MAX_BULLETS; i++)
	{
		Bullet& bullet = bullets[i];

		if (!bullet.isActive)
		{
			continue;
		}

		// 進めながら敵に当たったか調べる。当たった弾は消す
		if (MoveBullet(bullet, enemies))
		{
			bullet.isActive = false;
			continue;
		}

		// 発射位置から遠くまで飛んだら消す
		Vector3 travelled = bullet.position - bullet.startPosition;
		if (travelled.Length() >= BULLET_RANGE)
		{
			bullet.isActive = false;
			continue;
		}

		UpdateBulletSprite(bullet);
	}
}

// 弾を1フレーム分進める。1フレームで進む距離は大きいので、HIT_STEP ずつ小分けにして、
// 1歩ごとに敵との当たりを調べる(まとめて進めると、敵の角や端をかすめたときに、すり抜けてしまう)
bool PlayerShot::MoveBullet(Bullet& bullet, const std::vector<Enemy*>& enemies)
{
	float distance = BULLET_SPEED * g_gameTime->GetFrameDeltaTime();
	int stepCount = static_cast<int>(ceilf(distance / HIT_STEP));
	if (stepCount < 1)
	{
		stepCount = 1;
	}
	Vector3 step = bullet.direction * (distance / stepCount);

	for (int i = 0; i < stepCount; i++)
	{
		bullet.position += step;

		for (Enemy* enemy : enemies)
		{
			if (enemy->IsAlive() && enemy->IsHit(bullet.position, BULLET_RADIUS))
			{
				enemy->Damage(1);
				return true;
			}
		}
	}

	return false;
}

// 弾の3D空間での位置を、画面上の位置に変換して画像に反映する
void PlayerShot::UpdateBulletSprite(Bullet& bullet)
{
	Vector4 clipPos(bullet.position.x, bullet.position.y, bullet.position.z, 1.0f);
	g_camera3D->GetViewProjectionMatrix().Apply(clipPos);

	// カメラの後ろにある弾は表示しない
	if (clipPos.w <= 0.0f)
	{
		bullet.isVisible = false;
		return;
	}
	bullet.isVisible = true;

	// 画面上の位置(画面の中心が原点)
	float halfWidth = g_graphicsEngine->GetFrameBufferWidth() * 0.5f;
	float halfHeight = g_graphicsEngine->GetFrameBufferHeight() * 0.5f;
	float screenX = (clipPos.x / clipPos.w) * halfWidth;
	float screenY = (clipPos.y / clipPos.w) * halfHeight;

	// カメラから遠いほど小さく表示する(clipPos.w がカメラからの距離)
	float scale = NumberHelper::Limit(BULLET_SCALE_BASE / clipPos.w, BULLET_SCALE_MIN, BULLET_SCALE_MAX);

	bullet.render.SetPosition(Vector3(screenX, screenY, 0.0f));
	bullet.render.SetScale(Vector3(scale, scale, 1.0f));
	bullet.render.Update();
}

// ---------- 描画 ----------

void PlayerShot::Draw(RenderContext& rc)
{
	for (int i = 0; i < MAX_BULLETS; i++)
	{
		if (bullets[i].isActive && bullets[i].isVisible)
		{
			bullets[i].render.Draw(rc);
		}
	}

	reticleRender.Draw(rc);
}