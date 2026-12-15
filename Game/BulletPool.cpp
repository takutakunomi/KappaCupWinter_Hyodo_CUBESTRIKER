// 【ファイルの役割】敵の弾の使い回し
//   できること:弾の事前作成・使っていない弾の貸し出し・弾の使い終わりの管理
//   つながり:EnemyBullet を管理する。BulletPattern・Enemy・StageBase から使われる
#include "stdafx.h"
#include "BulletPool.h"

namespace
{
	// 弾の種類ごとに、先に作っておく数(EnBulletType と同じ順番で書く)
	// 少ないと、足りなくなったときに、新しく作るのでカクつく。多いと、ゲームの始めの準備が長くなる
	const int POOL_SIZE[enBullet_Count] =
	{
		4,    // 中玉・赤         ダマトゲ
		12,   // 米弾・オレンジ   コメトゲ
		30,   // 小玉・紫         ツブトゲ
		4,    // 中玉・紫         ムラサキング
		12,   // 米弾・紫         ムラサキング
		30,   // 小玉・紫         ムラサキング
		4,    // 大玉             ニセオニ
		4,    // 中玉             ニセオニ
		12,   // 米弾             ニセオニ
		30,   // 小玉             ニセオニ
		0,    // あらしの雲       (使わない)
		4,    // 火の玉           ランタン
		8,    // 透きとおる羽     トンボ
		6,    // わら束           カカシ
		30,   // 火のかけら       ユウヒオウ
		12,   // 夕焼けの羽       ユウヒオウ
		4,    // 夕日の火の玉     ユウヒオウ
		6,    // 日光の線         ユウヒオウ
		12,   // 小さなヒレ       ユウクジラ
		16,   // 夕焼けのうろこ   ユウクジラ
		30,   // しおふき         ユウクジラ
	};

	const int PRELOAD_PER_FRAME = 2;   // 先に作るとき、1フレームに作る数(多いと、一度に重くなる)
	bool isPreloaded = false;          // 先に作り終わったか

	// 弾を1つ作る。絵の読み込みは、次のフレームの Start で行われる
	EnemyBullet* Create(EnBulletType bulletType)
	{
		EnemyBullet* bullet = NewGO<EnemyBullet>(0, "enemybullet");
		bullet->SetType(bulletType);
		return bullet;
	}
}

// 使っていない弾を探して返す。なければ、新しく作る
EnemyBullet* BulletPool::Acquire(EnBulletType bulletType)
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (!bullet->IsActive() && bullet->GetType() == bulletType)
		{
			return bullet;
		}
	}

	return Create(bulletType);
}

// 足りない分の弾を、少しずつ先に作っておく(ゲームの始めに、毎フレーム呼ぶ)
void BulletPool::PreloadStep()
{
	if (isPreloaded)
	{
		return;
	}

	// 種類ごとに、いま何個あるかを数える
	int counts[enBullet_Count] = {};
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		counts[bullet->GetType()]++;
	}

	int createdCount = 0;
	for (int type = 0; type < enBullet_Count; type++)
	{
		while (counts[type] < POOL_SIZE[type])
		{
			if (createdCount >= PRELOAD_PER_FRAME)
			{
				return;   // 続きは、次のフレームで
			}

			Create(static_cast<EnBulletType>(type));
			counts[type]++;
			createdCount++;
		}
	}

	isPreloaded = true;
}

// 飛んでいる弾を、全部使い終わりにする
void BulletPool::DeactivateAll()
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		bullet->Deactivate();
	}
}

// 指定した敵が撃った弾を、使い終わりにする
void BulletPool::DeactivateOwned(int owner)
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (bullet->IsActive() && bullet->GetOwnerId() == owner)
		{
			bullet->Deactivate();
		}
	}
}

// 飛んでいる弾が、1つでもあるか
bool BulletPool::IsAnyActive()
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (bullet->IsActive())
		{
			return true;
		}
	}
	return false;
}