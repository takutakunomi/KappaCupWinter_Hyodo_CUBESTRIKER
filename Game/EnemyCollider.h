#pragma once

// 当たり判定の形
enum EnColliderShape
{
	enShape_Sphere,   // 球
	enShape_Box,      // 箱
};

// 敵の当たり判定(形・大きさ・位置のずれを持って、相手の球と重なっているかを調べる)
//   敵ごとに、子クラスが形と大きさを決める
struct EnemyCollider
{
	EnColliderShape shape = enShape_Sphere;
	Vector3 size = Vector3(60.0f, 60.0f, 60.0f);   // 球: x が半径 / 箱: x,y,z が中心からの半分の長さ
	Vector3 offset = Vector3::Zero;                // モデルの原点からのずれ(判定の中心位置)

	// 一辺の長さから、立方体の当たり判定を作る(原点が本体の中心の場合)
	static EnemyCollider MakeBox(float sideLength);

	// 判定の中心 = 敵の位置 + モデルに合わせたずれ
	Vector3 CalcCenter(const Vector3& enemyPosition) const;

	// 相手の球(位置と半径)と重なっているか
	bool IsHit(const Vector3& enemyPosition, const Vector3& targetPos, float targetRadius) const;

private:
	bool IsHitSphere(const Vector3& center, const Vector3& targetPos, float targetRadius) const;   // 球どうし
	bool IsHitBox(const Vector3& center, const Vector3& targetPos, float targetRadius) const;      // 箱と球
};