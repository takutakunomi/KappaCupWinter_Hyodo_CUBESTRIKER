#include "stdafx.h"
#include "Player.h"
#include "Game.h"
#include "NumberHelper.h"

// このファイルだけで使う定数
namespace
{
	// 移動
	const float MOVE_SPEED = 230.0f;        // 1秒に進む距離
	const float STICK_FULL_TILT = 0.85f;    // スティックがこの長さ以上なら最高速
	const float MOVE_LIMIT_X = 650.0f;
	const float MOVE_LIMIT_Y = 300.0f;

	// 効果音
	const int DAMAGE_SE_NUMBER = 2;                                    // 音の登録番号(BGMが0、ショットが1なので、2)
	const char* DAMAGE_SE_PATH = "Assets/music/se/ingame/playerdamage.wav";
	const float DAMAGE_SE_VOLUME = 0.6f;                               // 音量(0.0〜1.0)

	// 被弾
	const float INVINCIBLE_TIME = 3.0f;   // 被弾したあとの無敵時間(秒)
	const float BLINK_SPEED = 10.0f;      // 無敵中の点滅の速さ
}

bool Player::Start()
{
	modelRender.Init("Assets/modelData/player/player.tkm");

	shot.Init();

	g_soundEngine->ResistWaveFileBank(DAMAGE_SE_NUMBER, DAMAGE_SE_PATH);

	return true;
}

void Player::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	// 無敵時間は、ライフが0でも進める(ゲームオーバーまでの点滅のため)
	UpdateInvincible();

	// ライフが0なら、操作できない
	if (life <= 0)
	{
		return;
	}

	Move();
	shot.Update(position);
	UpdateInvincible();

	modelRender.Update();
}


// ---------- 被弾 ----------

void Player::Damage()
{
	// 無敵中や、ライフが0のときは、ダメージを受けない
	if (IsInvincible() || life <= 0)
	{
		return;
	}

	life--;
	invincibleTimer = INVINCIBLE_TIME;
	PlayDamageSound();
}

// 被弾の効果音を1回鳴らす(鳴り終わると自動で消える)
void Player::PlayDamageSound()
{
	SoundSource* damageSound = NewGO<SoundSource>(0);
	damageSound->Init(DAMAGE_SE_NUMBER);
	damageSound->SetVolume(DAMAGE_SE_VOLUME);
	damageSound->Play(false);
}

void Player::UpdateInvincible()
{
	if (invincibleTimer > 0.0f)
	{
		invincibleTimer -= g_gameTime->GetFrameDeltaTime();
	}
}

// ---------- 移動 ----------

void Player::Move()
{
	// 左スティックの入力を読む
	Vector3 stick;
	stick.x = g_pad[0]->GetLStickXF();
	stick.y = g_pad[0]->GetLStickYF();
	stick.z = 0.0f;

	// 斜めに倒しても最高速になるように、スティックの長さを補正する
	float length = stick.Length();
	if (length > 0.0f)
	{
		float correctedLength = min(length / STICK_FULL_TILT, 1.0f);
		stick *= correctedLength / length;
	}

	// 速度 × 時間 だけ動かす
	position += stick * MOVE_SPEED * g_gameTime->GetFrameDeltaTime();

	// 移動できる範囲に収める
	position.x = NumberHelper::Limit(position.x, -MOVE_LIMIT_X, MOVE_LIMIT_X);
	position.y = NumberHelper::Limit(position.y, -MOVE_LIMIT_Y, MOVE_LIMIT_Y);

	modelRender.SetPosition(position);
}

// ---------- 当たり判定 ----------

// 球と重なっているか:箱の上で球の中心にいちばん近い点を探し、その距離が半径より近ければ当たり
bool Player::IsHitSphere(const Vector3& center, float sphereRadius) const
{
	Vector3 local = center - position;

	Vector3 closest;
	closest.x = NumberHelper::Limit(local.x, -halfSize, halfSize);
	closest.y = NumberHelper::Limit(local.y, -halfSize, halfSize);
	closest.z = NumberHelper::Limit(local.z, -halfSize, halfSize);

	float distance = (local - closest).Length();
	return distance < sphereRadius;
}

// 箱と重なっているか:x・y・z のすべてで、中心の距離が「半分の長さの合計」より近ければ当たり
bool Player::IsHitBox(const Vector3& center, const Vector3& half) const
{
	Vector3 distance = center - position;

	return fabsf(distance.x) < halfSize + half.x
		&& fabsf(distance.y) < halfSize + half.y
		&& fabsf(distance.z) < halfSize + half.z;
}

// ---------- 描画 ----------

void Player::Render(RenderContext& rc)
{
	// 無敵中は、モデルを点滅させる
	bool isBlinkHidden = IsInvincible() && (static_cast<int>(invincibleTimer * BLINK_SPEED) % 2 == 0);
	if (!isBlinkHidden)
	{
		modelRender.Draw(rc);
	}

	shot.Draw(rc);   // 弾、レティクルの順
}