// 【ファイルの役割】敵の弾(1発ぶん)
//   できること:弾の種類ごとの絵・大きさ・当たり判定の管理、画面での表示、進む向きに合わせた回転(先が上・先が下・回さない)
//   つながり:BulletPool が使い回す。BulletPattern が撃ち方を決める。Player との当たりを判定する
#include "stdafx.h"
#include "EnemyBullet.h"
#include "Game.h"
#include "Player.h"
#include "ScreenView.h"

namespace
{
	// 絵の先(とがっている側)が、どちらを向いているか
	enum EnSpriteTip
	{
		enTip_None,   // 向きなし(丸い弾。回さない)
		enTip_Up,     // 先が上(進む向きに合わせて回す)
		enTip_Down,   // 先が下(進む向きに合わせて回す)
		enTip_Right,       // 先が右(進む向きに合わせて回す)
		enTip_DownRight,   // 先が右下(進む向きに合わせて回す)
	};

	// 弾の種類ごとの情報
	struct BulletInfo
	{
		const char* path;   // 絵のパス
		float spriteSize;   // 絵の大きさ(ピクセル)
		float hitRadius;    // 当たり判定の半径
		EnSpriteTip tip;    // 絵の先の向き(先がとがった弾だけ、進む向きに合わせて回す)
	};

	// enum EnBulletType と同じ順番で書く
	const BulletInfo BULLET_INFO[enBullet_Count] =
	{
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/rainbow/rainbow.DDS", 48.0f, 20.0f, enTip_None },   // 虹の玉
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/balloon/balloon.DDS", 40.0f, 14.0f, enTip_Up },   // 風船
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/dandelion/dandelion.DDS", 32.0f, 10.0f, enTip_Up },   // タンポポの綿毛
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/windbird/windbird_chick.DDS", 64.0f, 20.0f, enTip_None },   // ひよこ
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/windbird/windbird_feather.DDS", 44.0f, 14.0f, enTip_Up },   // 羽
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/windbird/windbird_wind.DDS", 32.0f, 10.0f, enTip_None },   // 渦巻きの風
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/cumulus/cumulus_cheek.DDS", 64.0f, 20.0f, enTip_None },   // ほっぺの玉
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/cumulus/cumulus_bolt.DDS", 40.0f, 12.0f, enTip_Down },   // いなずま
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/cumulus/cumulus_drop.DDS", 48.0f, 10.0f, enTip_Up },   // しずく
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/cumulus/cumulus_cloud.DDS", 72.0f, 30.0f, enTip_None },   // 雲
		{ "Assets/sprite/ingame/bullet/enemy/seaofclouds/cumulus/cumulus_storm.DDS", 56.0f, 18.0f, enTip_None },   // あらしの雲
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/lantern/lantern.DDS", 64.0f, 20.0f, enTip_Down },   // 火の玉
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/dragonfly/dragonfly.DDS", 44.0f, 14.0f, enTip_Up },   // 透きとおる羽
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/scarecrow/scarecrow.DDS", 40.0f, 12.0f, enTip_Up },   // わら束
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/sunset/sunset_ember.DDS", 32.0f, 10.0f, enTip_None },   // 火のかけら
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/sunset/sunset_feather.DDS", 44.0f, 14.0f, enTip_Up },   // 夕焼けの羽
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/sunset/sunset_fire.DDS", 72.0f, 30.0f, enTip_None },   // 夕日の火の玉
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/sunset/sunset_ray.DDS", 40.0f, 12.0f, enTip_Up },   // 日光の線
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/whale/whale_fin.DDS", 44.0f, 14.0f, enTip_Up },   // 小さなヒレ
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/whale/whale_scale.DDS", 48.0f, 16.0f, enTip_None },   // 夕焼けのうろこ
		{ "Assets/sprite/ingame/bullet/enemy/sunsetsky/whale/whale_spout.DDS", 32.0f, 10.0f, enTip_None },   // しおふき
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/teruteru/teruteru.DDS", 48.0f, 16.0f, enTip_Down },   // しずく(札弾)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/catfish/catfish.DDS", 44.0f, 14.0f, enTip_Down },   // なまずひげ(米弾)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/frog/frog.DDS", 40.0f, 12.0f, enTip_Down },   // ベロ(針弾)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/jelly/jelly_bubble.DDS", 72.0f, 30.0f, enTip_None },   // 電気のあわ(大玉)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/jelly/jelly_drop.DDS", 44.0f, 14.0f, enTip_Down },   // いなずまのしずく(米弾)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/jelly/jelly_tentacle.DDS", 44.0f, 14.0f, enTip_Down },   // 触手のかけら(苦無)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/thunder/thunder_bolt.DDS", 40.0f, 12.0f, enTip_Down },   // いなずま(針弾)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/thunder/thunder_cloud.DDS", 64.0f, 20.0f, enTip_None },   // 雷雲のかけら(中玉)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/thunder/thunder_orb.DDS", 72.0f, 30.0f, enTip_None },   // 雷の玉(大玉)
		{ "Assets/sprite/ingame/bullet/enemy/stormclouds/thunder/thunder_rain.DDS", 44.0f, 14.0f, enTip_Down },   // 大雨(米弾)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/cat/cat_claw.DDS", 44.0f, 14.0f, enTip_Down },   // ねこの爪(米弾)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/cat/cat_moon.DDS", 72.0f, 30.0f, enTip_None },   // 小さな月(大玉)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/cat/cat_paw.DDS", 64.0f, 20.0f, enTip_None },   // 肉球(中玉)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/firefly/firefly.DDS", 40.0f, 12.0f, enTip_None },   // 星弾
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/nightshroom/nightshroom.DDS", 40.0f, 12.0f, enTip_None },   // 星弾
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/owl/owl.DDS", 40.0f, 12.0f, enTip_Up },   // 針弾
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/gazer/gazer_eye.DDS", 64.0f, 20.0f, enTip_None },   // 目の光(中玉)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/gazer/gazer_meteor.DDS", 40.0f, 12.0f, enTip_DownRight },   // 流れ星(針弾)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/gazer/gazer_moon.DDS", 48.0f, 16.0f, enTip_Right },   // 月のかけら(鱗弾)
		{ "Assets/sprite/ingame/bullet/enemy/moonlitsky/gazer/gazer_star.DDS", 40.0f, 12.0f, enTip_None },   // 星のかけら(星弾)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/mossball/mossball.DDS", 44.0f, 14.0f, enTip_None },   // ナイフ
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/pot/pot.DDS", 44.0f, 14.0f, enTip_None },   // ナイフ
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/gecko/gecko.DDS", 40.0f, 12.0f, enTip_Up },   // 星弾
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/knight/knight_bead.DDS", 32.0f, 10.0f, enTip_None },   // 銀のつぶ(小玉)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/knight/knight_shield.DDS", 48.0f, 16.0f, enTip_None },   // 盾のかけら(鱗弾)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/knight/knight_wave.DDS", 40.0f, 12.0f, enTip_Up },   // 剣の波(針弾)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/ruin/ruin_chunk.DDS", 64.0f, 20.0f, enTip_None },   // 石つぶて(中玉)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/ruin/ruin_moss.DDS", 32.0f, 10.0f, enTip_None },   // こけの粒(小玉)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/ruin/ruin_pebble.DDS", 48.0f, 16.0f, enTip_None },   // 遺跡のかけら(鱗弾)
		{ "Assets/sprite/ingame/bullet/enemy/floatingruins/ruin/ruin_slate.DDS", 40.0f, 12.0f, enTip_Up },   // 石板の光(レーザー)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/spiderlily/spiderlily.DDS", 40.0f, 12.0f, enTip_Up },   // 赤い花びら(レーザー)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/skull/skull.DDS", 44.0f, 14.0f, enTip_Up },   // ほね(ナイフ)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/scorpion/scorpion.DDS", 48.0f, 16.0f, enTip_Up },   // 毒針(札弾)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/bat/bat_feather.DDS", 44.0f, 14.0f, enTip_None },   // 黒い羽(米弾)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/bat/bat_fang.DDS", 44.0f, 14.0f, enTip_Down },   // きば(ナイフ)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/bat/bat_sonic.DDS", 72.0f, 30.0f, enTip_Right },   // 超音波のわ(大玉)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/trieye/trieye_beam.DDS", 40.0f, 12.0f, enTip_Up },   // 目玉ビーム(レーザー)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/trieye/trieye_lid.DDS", 32.0f, 10.0f, enTip_None },   // まぶたのかけら(小玉)
		{ "Assets/sprite/ingame/bullet/enemy/crimsonsky/trieye/trieye_spike.DDS", 40.0f, 12.0f, enTip_None },   // 黒いトゲ(小玉)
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
		ScreenView::Point point;
		if (!ScreenView::WorldToScreen(world, point))
		{
			return false;
		}

		result.x = point.x;
		result.y = point.y;
		result.scale = SCALE_DISTANCE / point.distance;
		return true;
	}

	// 絵の先が、何も回していないときに向いている角度(ラジアン。右が0、上が90度)
	float CalcTipAngle(EnSpriteTip tip)
	{
		switch (tip)
		{
		case enTip_Up:        return PI * 0.5f;
		case enTip_Down:      return -PI * 0.5f;
		case enTip_Right:     return 0.0f;
		case enTip_DownRight: return -PI * 0.25f;
		}
		return 0.0f;
	}

	// 弾が画面上で進む向きに合わせた、絵の回転(ラジアン)を求める
	// 絵の先が向いている角度から、進む向きの角度まで回す
	float CalcSpriteAngle(const Vector3& position, const Vector3& velocity, const ScreenPoint& current, EnSpriteTip tip)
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

		return atan2f(dy, dx) - CalcTipAngle(tip);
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

	// 先がとがった弾(風船・針・ナイフなど)は、画面上で進む向きに先端を向ける
	if (BULLET_INFO[type].tip != enTip_None)
	{
		Quaternion rotation;
		rotation.SetRotation(Vector3::AxisZ, CalcSpriteAngle(position, velocity, point, BULLET_INFO[type].tip));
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