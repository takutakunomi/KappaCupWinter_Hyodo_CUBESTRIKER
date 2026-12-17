// 【ファイルの役割】レーザー(予告線 → 高速の弾)
//   できること:自機の方向に予告線を出す・少したつと、線の上を走る高速の弾を撃つ・撃った敵が倒されたら取りやめる
//   つながり:BulletPattern::ShootLaser が作る。弾は BulletPool から借りる。撃った敵は Enemy の番号で探す
#include "stdafx.h"
#include "Laser.h"
#include "Game.h"
#include "Enemy.h"
#include "ScreenView.h"

namespace
{
	const char* LINE_PATH = "Assets/sprite/ingame/ui/warning/Warning_Band.DDS";   // 予告線に使う絵(WARNING の帯)
	const float LINE_IMAGE_WIDTH = 1920.0f;    // 絵の大きさ(横)
	const float LINE_IMAGE_HEIGHT = 120.0f;    // 絵の大きさ(縦)
	const float LINE_THICKNESS = 14.0f;        // 予告線の太さ(ピクセル)
	const float LINE_LENGTH = 1600.0f;         // 予告線の長さ(3D の距離)
	const float CAMERA_MARGIN = 100.0f;        // 線の先が、カメラのこれより手前には行かないようにする
	const float WARN_TIME = 0.9f;              // 予告線を見せる時間(秒)
	const float BLINK_SPEED = 20.0f;           // 予告線の点滅の速さ
}

bool Laser::Start()
{
	spriteRender.Init(LINE_PATH, LINE_IMAGE_WIDTH, LINE_IMAGE_HEIGHT);
	UpdateLine();
	return true;
}

void Laser::Init(const Vector3& startPos, const Vector3& aimDirection, EnBulletType bulletType, float bulletSpeed, int owner)
{
	from = startPos;
	direction = aimDirection;
	direction.Normalize();
	type = bulletType;
	speed = bulletSpeed;
	ownerId = owner;
}

void Laser::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	// 撃った敵が倒されたら、レーザーも取りやめる
	if (!IsOwnerAlive())
	{
		DeleteGO(this);
		return;
	}

	timer += g_gameTime->GetFrameDeltaTime();
	if (timer >= WARN_TIME)
	{
		ShootBullet();
		DeleteGO(this);
		return;
	}

	UpdateLine();
}

bool Laser::IsOwnerAlive() const
{
	for (Enemy* enemy : FindGOs<Enemy>("enemy"))
	{
		if (enemy->GetId() == ownerId)
		{
			return enemy->IsAlive();
		}
	}
	return false;
}

// 予告線の両はし(撃つ位置と、その先)を画面の位置に直して、そのあいだに絵を引きのばす
void Laser::UpdateLine()
{
	// 線の先が、カメラの後ろに行かないように、長さを短くする
	float length = LINE_LENGTH;
	if (direction.z < -0.01f)
	{
		float limit = (from.z - g_camera3D->GetPosition().z - CAMERA_MARGIN) / -direction.z;
		length = min(length, max(limit, 0.0f));
	}

	ScreenView::Point startPoint;
	ScreenView::Point endPoint;
	isVisible = ScreenView::WorldToScreen(from, startPoint) && ScreenView::WorldToScreen(from + direction * length, endPoint);
	if (!isVisible)
	{
		return;
	}

	float dx = endPoint.x - startPoint.x;
	float dy = endPoint.y - startPoint.y;
	float screenLength = sqrtf(dx * dx + dy * dy);
	if (screenLength < 1.0f)
	{
		isVisible = false;   // カメラに向かってまっすぐ来るので、線は点になる
		return;
	}

	// 点滅(見える・見えないを、短い間隔で切りかえる)
	isVisible = sinf(timer * BLINK_SPEED) > -0.3f;

	Quaternion rotation;
	rotation.SetRotation(Vector3::AxisZ, atan2f(dy, dx));

	spriteRender.SetPosition(Vector3((startPoint.x + endPoint.x) * 0.5f, (startPoint.y + endPoint.y) * 0.5f, 0.0f));
	spriteRender.SetScale(Vector3(screenLength / LINE_IMAGE_WIDTH, LINE_THICKNESS / LINE_IMAGE_HEIGHT, 1.0f));
	spriteRender.SetRotation(rotation);
	spriteRender.Update();
}

void Laser::ShootBullet()
{
	EnemyBullet* bullet = BulletPool::Acquire(type);
	bullet->Fire(from, direction, speed, ownerId);
}

void Laser::Render(RenderContext& rc)
{
	if (isVisible)
	{
		spriteRender.Draw(rc);
	}
}
