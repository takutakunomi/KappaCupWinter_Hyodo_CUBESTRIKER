#pragma once
// 【ファイルの役割】敵の弾の撃ち方
//   できること:自機狙い・扇状・ばらまき・全方位・レーザー(予告線のあと、高速の弾)の撃ち方
//   つながり:BulletPool から弾を借りて撃つ。Enemy・BossBase・各雑魚から呼ばれる
#include "EnemyBullet.h"

// 敵の弾の撃ち方。どの敵からでも使える
//   from  : 撃つ位置(敵の位置)
//   type  : 弾の種類
//   speed : 弾の速さ(1秒に進む距離)
//   ownerId : 撃った敵の番号(Enemy::GetId)。その敵が倒されたら、弾も消える
namespace BulletPattern
{
	// 自機に向けて、1発撃つ
	void ShootAimed(const Vector3& from, EnBulletType type, float speed, int ownerId);

	// 自機の方向を真ん中にして、横に扇状に広げて撃つ
	//   count     : 撃つ数(3なら「扇状3way」)
	//   angleStep : 弾と弾の間の角度(度)
	void ShootFan(const Vector3& from, EnBulletType type, float speed, int count, float angleStep, int ownerId);

	// 自機の方向を中心に、ランダムな向きへ count 発ばらまく
	//   spreadAngle : ばらける範囲の角度(度)。40なら、左右・上下に±20度
	void ShootSpread(const Vector3& from, EnBulletType type, float speed, int count, float spreadAngle, int ownerId);

	// 自機の方向を中心に、ぐるっと一周、輪になるように撃つ(全方位)
	//   count     : 撃つ数(8なら「全方位8way」)
	//   coneAngle : 輪の広がり(度)。真ん中の向きから、何度ななめに撃つか
	void ShootRing(const Vector3& from, EnBulletType type, float speed, int count, float coneAngle, int ownerId);

	// レーザー:自機の方向に「予告線」を出して、少したってから、その線の上を高速の弾が走る
	//   線を出した時点の自機の方向で決まる(そのあと自機が動いても、線は動かない)
	void ShootLaser(const Vector3& from, EnBulletType type, float speed, int ownerId);
}