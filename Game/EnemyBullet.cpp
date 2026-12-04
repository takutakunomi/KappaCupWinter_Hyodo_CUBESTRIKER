#include "stdafx.h"
#include "EnemyBullet.h"
#include "Game.h"
#include "Player.h"

namespace
{
	// 弾の種類ごとの情報
	struct BulletInfo
	{
		const char* path;   // 絵のパス
		float spriteSize;   // 絵の大きさ(ピクセル)
		float hitRadius;    // 当たり判定の半径
		bool rotatesToMove; // 進む向きに合わせて絵を回すか(縦長の米弾だけ true)
	};

	// enum EnBulletType と同じ順番で書く
	const BulletInfo BULLET_INFO[enBullet_Count] =
	{
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/orbspike/orb_medium.DDS",       64.0f, 20.0f, false },   // 中玉・赤
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/grainspike/grain_rice.DDS",     48.0f, 14.0f, true },   // 米弾・オレンジ
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/pelletspike/pellet_small.DDS",  32.0f, 10.0f, false },   // 小玉・紫
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/purplebaron/purple_medium.DDS", 64.0f, 20.0f, false },   // 中玉・紫
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/purplebaron/purple_rice.DDS",   48.0f, 14.0f, true },   // 米弾・紫
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/purplebaron/purple_small.DDS",  32.0f, 10.0f, false },   // 小玉・紫
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/fauxoni/fake_large.DDS",        96.0f, 30.0f, false },   // 大玉
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/fauxoni/fake_medium.DDS",       64.0f, 20.0f, false },   // 中玉
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/fauxoni/fake_rice.DDS",         48.0f, 14.0f, true },   // 米弾
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/fauxoni/fake_small.DDS",        32.0f, 10.0f, false },   // 小玉
	};

	const float LIFE_TIME = 8.0f;          // 弾が消えるまでの時間(秒)
	const float SCALE_DISTANCE = 1000.0f;  // この距離のとき、絵が等倍
	const float MIN_SCALE = 0.5f;          // 遠くでも、絵の大きさの半分は残す
	const float MAX_SCALE = 2.0f;          // 近づいても、絵の2倍までにする
	const int BOX_CORNER_COUNT = 8;        // 立方体の角の数
	const float SCREEN_LEAVE_MARGIN = 200.0f;   // 画面の端より、これだけ(ピクセル)外へ出たら消える(絵が完全に隠れる分の余裕)

	const float PI = 3.14159265f;
	const float DIRECTION_PROBE_TIME = 0.05f;   // 進む向きを調べるために、この秒数だけ先の位置を見る
	const float MIN_SCREEN_MOVE = 0.001f;       // 画面上の移動がこれより小さいときは、向きを求めない

	// 画面上の1点(画面の中央が原点)
	struct ScreenPoint
	{
		float x = 0.0f;
		float y = 0.0f;
		float scale = 1.0f;   // 遠近の拡大率(カメラに近いほど大きい)
	};

	// 画面上の四角形
	struct ScreenBounds
	{
		float minX = FLT_MAX;
		float maxX = -FLT_MAX;
		float minY = FLT_MAX;
		float maxY = -FLT_MAX;
	};

	// 絵の拡大率を、見やすい範囲に収める
	float ClampScale(float scale)
	{
		return max(MIN_SCALE, min(MAX_SCALE, scale));
	}

	// 3D の位置を画面の位置に直す。カメラの後ろにあるときは false
	bool WorldToScreen(const Vector3& world, ScreenPoint& result)
	{
		Matrix viewProj = g_camera3D->GetViewProjectionMatrix();
		Vector4 clip(world.x, world.y, world.z, 1.0f);
		viewProj.Apply(clip);

		if (clip.w <= 0.0f)
		{
			return false;
		}

		result.x = clip.x / clip.w * g_graphicsEngine->GetFrameBufferWidth() * 0.5f;
		result.y = clip.y / clip.w * g_graphicsEngine->GetFrameBufferHeight() * 0.5f;
		result.scale = SCALE_DISTANCE / clip.w;
		return true;
	}

	// 弾が画面上で進む向きに合わせた、絵の回転(ラジアン)を求める
	// 絵は縦長(先が上)なので、上向きを基準にして回す
	float CalcSpriteAngle(const Vector3& position, const Vector3& velocity, const ScreenPoint& current)
	{
		ScreenPoint ahead;
		if (!WorldToScreen(position + velocity * DIRECTION_PROBE_TIME, ahead))
		{
			return 0.0f;
		}

		float dx = ahead.x - current.x;
		float dy = ahead.y - current.y;

		// 画面上でほとんど動かない(カメラに向かってまっすぐ来る)ときは、回さない
		if (fabsf(dx) < MIN_SCREEN_MOVE && fabsf(dy) < MIN_SCREEN_MOVE)
		{
			return 0.0f;
		}

		return atan2f(dy, dx) - PI * 0.5f;
	}

	// 立方体の角を1つ求める(番号の各ビットが、x・y・z で + 側か - 側かを決める)
	Vector3 CalcBoxCorner(const Vector3& center, float halfSize, int index)
	{
		Vector3 corner = center;
		corner.x += (index & 1) ? halfSize : -halfSize;
		corner.y += (index & 2) ? halfSize : -halfSize;
		corner.z += (index & 4) ? halfSize : -halfSize;
		return corner;
	}

	// 立方体が画面で占める四角形を求める。求められないときは false
	bool CalcBoxScreenBounds(const Vector3& center, float halfSize, ScreenBounds& bounds)
	{
		for (int i = 0; i < BOX_CORNER_COUNT; i++)
		{
			ScreenPoint corner;
			if (!WorldToScreen(CalcBoxCorner(center, halfSize, i), corner))
			{
				return false;
			}

			bounds.minX = min(bounds.minX, corner.x);
			bounds.maxX = max(bounds.maxX, corner.x);
			bounds.minY = min(bounds.minY, corner.y);
			bounds.maxY = max(bounds.maxY, corner.y);
		}
		return true;
	}

	// 点が、四角形を margin ずつ広げた範囲の中にあるか
	bool IsInsideBounds(const ScreenBounds& bounds, const ScreenPoint& point, float margin)
	{
		return point.x > bounds.minX - margin && point.x < bounds.maxX + margin
			&& point.y > bounds.minY - margin && point.y < bounds.maxY + margin;
	}

	// プレイヤーより奥にいて、画面上でプレイヤーの箱と少しでも重なっているか
	// (絵は3Dモデルの手前に描かれるので、そのままだと「当たった」ように見えてしまう)
	//   margin : 弾の絵の半分の大きさ。絵の端が箱にかかるだけでも、隠す
	bool IsHiddenByPlayer(const ScreenPoint& bulletPoint, float margin)
	{
		Player* player = FindGO<Player>("player");
		if (player == nullptr)
		{
			return false;
		}

		ScreenPoint playerPoint;
		if (!WorldToScreen(player->GetPosition(), playerPoint))
		{
			return false;
		}

		// 拡大率が大きいほど、カメラに近い。弾のほうが近ければ、隠れない
		bool isInFrontOfPlayer = bulletPoint.scale >= playerPoint.scale;
		if (isInFrontOfPlayer)
		{
			return false;
		}

		ScreenBounds playerBounds;
		if (!CalcBoxScreenBounds(player->GetPosition(), player->GetHalfSize(), playerBounds))
		{
			return false;
		}

		return IsInsideBounds(playerBounds, bulletPoint, margin);
	}
}

bool EnemyBullet::Start()
{
	// 絵の読み込みは、ここで1回だけ(弾の種類ごとに、絵が決まっている)
	const BulletInfo& info = BULLET_INFO[type];
	spriteRender.Init(info.path, info.spriteSize, info.spriteSize);
	isStarted = true;

	if (isActive)
	{
		UpdateSprite();   // 作ってすぐ撃たれた弾は、ここで位置を合わせる
	}
	return true;
}

// 向きは長さ1にそろえて、速さをかけて、撃つ
void EnemyBullet::Fire(const Vector3& startPos, const Vector3& direction, float speed, int owner)
{
	position = startPos;
	ownerId = owner;
	lifeTimer = 0.0f;

	Vector3 dir = direction;
	dir.Normalize();
	velocity = dir * speed;

	isActive = true;
	isVisible = false;
	if (isStarted)
	{
		UpdateSprite();   // 撃ったそのフレームから、撃った位置に絵を合わせる(動く敵の弾が、遅れて見えないように)
	}
}

// 使い終わりにする。弾そのものは消さずに、次に撃つときまで取っておく
void EnemyBullet::Deactivate()
{
	isActive = false;
	isVisible = false;
	ownerId = 0;
}

void EnemyBullet::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	// 使い終わりの弾は、何もしない
	if (!isActive)
	{
		return;
	}

	position += velocity * g_gameTime->GetFrameDeltaTime();
	lifeTimer += g_gameTime->GetFrameDeltaTime();

	if (IsExpired() || IsBehindCamera() || IsOutOfScreen())
	{
		Deactivate();
		return;
	}

	// プレイヤーに当たったら、ダメージを与えて、使い終わりになる
	if (IsHitPlayer())
	{
		FindGO<Player>("player")->Damage();
		Deactivate();
		return;
	}

	UpdateSprite();
}

bool EnemyBullet::IsExpired() const
{
	return lifeTimer >= LIFE_TIME;
}

// カメラより後ろに行った弾は、もう見えないし、当たることもない
bool EnemyBullet::IsBehindCamera() const
{
	return position.z < g_camera3D->GetPosition().z;
}

// 画面の外へ出た弾は、もう見えない(まっすぐ飛ぶので、戻ってもこない)
bool EnemyBullet::IsOutOfScreen() const
{
	ScreenPoint point;
	if (!WorldToScreen(position, point))
	{
		return true;
	}

	float limitX = g_graphicsEngine->GetFrameBufferWidth() * 0.5f + SCREEN_LEAVE_MARGIN;
	float limitY = g_graphicsEngine->GetFrameBufferHeight() * 0.5f + SCREEN_LEAVE_MARGIN;
	return fabsf(point.x) > limitX || fabsf(point.y) > limitY;
}

bool EnemyBullet::IsHitPlayer() const
{
	Player* player = FindGO<Player>("player");
	if (player == nullptr)
	{
		return false;
	}

	return player->IsHitSphere(position, BULLET_INFO[type].hitRadius);
}

void EnemyBullet::UpdateSprite()
{
	ScreenPoint point;
	isVisible = WorldToScreen(position, point);
	if (!isVisible)
	{
		return;
	}

	float scale = ClampScale(point.scale);
	float spriteHalfSize = BULLET_INFO[type].spriteSize * 0.5f * scale;

	isVisible = !IsHiddenByPlayer(point, spriteHalfSize);
	if (!isVisible)
	{
		return;
	}

	spriteRender.SetPosition(Vector3(point.x, point.y, 0.0f));
	spriteRender.SetScale(Vector3(scale, scale, 1.0f));

	// 米弾は、画面上で進む向きに先端を向ける
	if (BULLET_INFO[type].rotatesToMove)
	{
		Quaternion rotation;
		rotation.SetRotation(Vector3::AxisZ, CalcSpriteAngle(position, velocity, point));
		spriteRender.SetRotation(rotation);
	}
	spriteRender.Update();
}

void EnemyBullet::Render(RenderContext& rc)
{
	if (isActive && isVisible)
	{
		spriteRender.Draw(rc);
	}
}


// ================= 弾の使い回し =================
// EnemyBullet の、弾の使い回しのぶん(EnemyBullet.cpp が長くなりすぎないように、分けてある)
//   弾を1発作るたびに、絵の読み込みなどが入って、一瞬カクつく。
//   そこで、弾は消さずに取っておいて、使い回す。足りなくなったときだけ、新しく作る。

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
	};

	const int PRELOAD_PER_FRAME = 2;   // 先に作るとき、1フレームに作る数(多いと、一度に重くなる)
	bool isPreloaded = false;          // 先に作り終わったか
}

// 弾を1つ作る。絵の読み込みは、次のフレームの Start で行われる
EnemyBullet* EnemyBullet::Create(EnBulletType bulletType)
{
	EnemyBullet* bullet = NewGO<EnemyBullet>(0, "enemybullet");
	bullet->type = bulletType;
	return bullet;
}

// 使っていない弾を探して返す。なければ、新しく作る
EnemyBullet* EnemyBullet::Acquire(EnBulletType bulletType)
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (!bullet->isActive && bullet->type == bulletType)
		{
			return bullet;
		}
	}

	return Create(bulletType);
}

// 足りない分の弾を、少しずつ先に作っておく(ゲームの始めに、毎フレーム呼ぶ)
void EnemyBullet::PreloadStep()
{
	if (isPreloaded)
	{
		return;
	}

	// 種類ごとに、いま何個あるかを数える
	int counts[enBullet_Count] = {};
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		counts[bullet->type]++;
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
void EnemyBullet::DeactivateAll()
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		bullet->Deactivate();
	}
}

// 指定した敵が撃った弾を、使い終わりにする
void EnemyBullet::DeactivateOwned(int owner)
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (bullet->isActive && bullet->ownerId == owner)
		{
			bullet->Deactivate();
		}
	}
}

// 飛んでいる弾が、1つでもあるか
bool EnemyBullet::IsAnyActive()
{
	for (EnemyBullet* bullet : FindGOs<EnemyBullet>("enemybullet"))
	{
		if (bullet->isActive)
		{
			return true;
		}
	}
	return false;
}