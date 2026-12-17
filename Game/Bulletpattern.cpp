// 【ファイルの役割】敵の弾の撃ち方
//   できること:自機狙い・扇状・ばらまき・全方位・レーザー(予告線のあと、高速の弾)の撃ち方
//   つながり:BulletPool から弾を借りて撃つ。Enemy・BossBase・各雑魚から呼ばれる
#include "stdafx.h"
#include "BulletPattern.h"
#include "Player.h"
#include "Laser.h"

namespace
{
	// 向きを、横方向(Y軸まわり)に degree 度回す
	Vector3 RotateYaw(const Vector3& direction, float degree)
	{
		Quaternion rotation;
		rotation.SetRotationDegY(degree);
		Vector3 result = direction;
		rotation.Apply(result);
		return result;
	}

	// 撃つ位置から、自機へ向かう向き(自機がいなければ、まっすぐ手前)
	Vector3 CalcAimDirection(const Vector3& from)
	{
		Player* player = FindGO<Player>("player");
		if (player == nullptr)
		{
			return Vector3(0.0f, 0.0f, -1.0f);
		}

		Vector3 direction = player->GetPosition() - from;
		direction.Normalize();
		return direction;
	}

	const float PI = 3.14159265f;

	// 弾を1発撃つ(ownerId は、撃った敵の番号)
	void Fire(const Vector3& from, const Vector3& direction, EnBulletType type, float speed, int ownerId)
	{
		EnemyBullet* bullet = BulletPool::Acquire(type);   // 使い終わった弾を使い回す
		bullet->Fire(from, direction, speed, ownerId);
	}
}

namespace BulletPattern
{
	void ShootAimed(const Vector3& from, EnBulletType type, float speed, int ownerId)
	{
		Fire(from, CalcAimDirection(from), type, speed, ownerId);
	}

	void ShootFan(const Vector3& from, EnBulletType type, float speed, int count, float angleStep, int ownerId)
	{
		Vector3 center = CalcAimDirection(from);
		float firstAngle = -angleStep * (count - 1) * 0.5f;   // 3発なら -15, 0, +15

		for (int i = 0; i < count; i++)
		{
			Fire(from, RotateYaw(center, firstAngle + angleStep * i), type, speed, ownerId);
		}
	}

	void ShootSpread(const Vector3& from, EnBulletType type, float speed, int count, float spreadAngle, int ownerId)
	{
		Vector3 center = CalcAimDirection(from);
		float half = spreadAngle * 0.5f;

		for (int i = 0; i < count; i++)
		{
			// -half 〜 +half のランダムな角度
			float yaw = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * half;
			float pitch = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * half;

			Quaternion pitchRotation;
			pitchRotation.SetRotationDegX(pitch);
			Vector3 direction = RotateYaw(center, yaw);
			pitchRotation.Apply(direction);

			Fire(from, direction, type, speed, ownerId);
		}
	}

	void ShootRing(const Vector3& from, EnBulletType type, float speed, int count, float coneAngle, int ownerId)
	{
		Vector3 center = CalcAimDirection(from);

		// 真ん中の向きと直角な、2本の軸(輪を描くのに使う)
		Vector3 base = (fabsf(center.y) < 0.99f) ? Vector3(0.0f, 1.0f, 0.0f) : Vector3(1.0f, 0.0f, 0.0f);
		Vector3 axisA(base.y * center.z - base.z * center.y, base.z * center.x - base.x * center.z, base.x * center.y - base.y * center.x);   // base と center の外積
		axisA.Normalize();
		Vector3 axisB(center.y * axisA.z - center.z * axisA.y, center.z * axisA.x - center.x * axisA.z, center.x * axisA.y - center.y * axisA.x);   // center と axisA の外積

		float tilt = coneAngle * PI / 180.0f;   // 真ん中の向きから、ななめに外す角度

		for (int i = 0; i < count; i++)
		{
			float around = 2.0f * PI * i / count;   // 輪のどの位置か
			Vector3 side = axisA * cosf(around) + axisB * sinf(around);
			Vector3 direction = center * cosf(tilt) + side * sinf(tilt);
			Fire(from, direction, type, speed, ownerId);
		}
	}

	void ShootLaser(const Vector3& from, EnBulletType type, float speed, int ownerId)
	{
		Laser* laser = NewGO<Laser>(5, "laser");
		laser->Init(from, CalcAimDirection(from), type, speed, ownerId);
	}
}
