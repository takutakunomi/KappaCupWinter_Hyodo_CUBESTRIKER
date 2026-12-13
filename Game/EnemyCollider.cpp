#include "stdafx.h"
#include "EnemyCollider.h"
#include "NumberHelper.h"

// 一辺の長さから、立方体の当たり判定を作る
EnemyCollider EnemyCollider::MakeBox(float sideLength)
{
	float half = sideLength * 0.5f;   // size は中心からの半分の長さ

	EnemyCollider box;
	box.shape = enShape_Box;
	box.size = Vector3(half, half, half);
	box.offset = Vector3::Zero;       // 原点が本体の中心なので、ずれなし
	return box;
}

// 判定の中心 = 敵の位置 + モデルに合わせたずれ
Vector3 EnemyCollider::CalcCenter(const Vector3& enemyPosition) const
{
	return enemyPosition + offset;
}

// 敵の当たり判定と、相手の球(位置と半径)が重なっているか
bool EnemyCollider::IsHit(const Vector3& enemyPosition, const Vector3& targetPos, float targetRadius) const
{
	Vector3 center = CalcCenter(enemyPosition);

	if (shape == enShape_Sphere)
	{
		return IsHitSphere(center, targetPos, targetRadius);
	}

	return IsHitBox(center, targetPos, targetRadius);
}

// 球どうし:中心の距離が、半径の合計より近ければ当たり
bool EnemyCollider::IsHitSphere(const Vector3& center, const Vector3& targetPos, float targetRadius) const
{
	float distance = (targetPos - center).Length();
	return distance < size.x + targetRadius;
}

// 箱と球:箱の上で球の中心にいちばん近い点を探し、その距離が半径より近ければ当たり
bool EnemyCollider::IsHitBox(const Vector3& center, const Vector3& targetPos, float targetRadius) const
{
	Vector3 local = targetPos - center;

	Vector3 closest;
	closest.x = NumberHelper::Limit(local.x, -size.x, size.x);
	closest.y = NumberHelper::Limit(local.y, -size.y, size.y);
	closest.z = NumberHelper::Limit(local.z, -size.z, size.z);

	float distance = (local - closest).Length();
	return distance < targetRadius;
}