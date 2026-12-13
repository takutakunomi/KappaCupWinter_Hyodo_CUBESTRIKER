#pragma once
#include "EnemyBullet.h"

// 敵の弾の使い回し
//   弾を1発作るたびに、絵の読み込みなどが入って、一瞬カクつく。
//   そこで、弾は消さずに取っておいて、使い回す。足りなくなったときだけ、新しく作る。
//   できること:弾を取り出す / ゲームの始めに先に作っておく / 全部(または指定した敵の分)を使い終わりにする / 飛んでいる弾があるか調べる
namespace BulletPool
{
	EnemyBullet* Acquire(EnBulletType bulletType);   // 使っていない弾を1つ取り出す(足りなければ、新しく作る)
	void PreloadStep();                               // 足りない分の弾を、少しずつ先に作っておく(毎フレーム呼ぶ)
	void DeactivateAll();                             // 飛んでいる弾を、全部使い終わりにする
	void DeactivateOwned(int owner);                  // 指定した敵が撃った弾を、使い終わりにする
	bool IsAnyActive();                               // 飛んでいる弾が、1つでもあるか
}