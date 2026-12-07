#include "stdafx.h"
#include "Enemy.h"
#include "Game.h"
#include "Player.h"
#include "Score.h"
#include "EnemyBullet.h"

namespace
{
	const float MODEL_ROTATION_Y = 180.0f;   // モデルを回す角度(度)
	const float SCREEN_LEAVE_MARGIN = 1.05f; // 画面の端(1.0)より、これだけ外へ出たら消える(モデルが半分見えているうちは残す)
	int nextEnemyId = 1;   // 次に出る敵に付ける番号
	// 値を min〜max の範囲に収める
	float Clamp(float value, float minValue, float maxValue)
	{
		return max(minValue, min(maxValue, value));
	}
}

// ---------- 初期化 ----------

bool Enemy::Start()
{
	hp = maxHp;
	id = nextEnemyId++;   // 番号を付ける(敵ごとに、違う番号になる)
	state = enState_Alive;
	elapsedTime = 0.0f;
	startPosition = position;   // NewGO の直後に SetPosition されているので、ここで出現位置を覚える

	// 当たり判定とモデルは、子クラスから受け取る
	collider = GetCollider();
	modelRender.Init(GetModelPath());

	// モデルが反対側を向いているので、Y軸まわりに回して向きを直す
	modelRotation.SetRotationDegY(MODEL_ROTATION_Y);

	UpdateModel();

	return true;
}

// ---------- 更新 ----------

void Enemy::Update()
{
	if (Game::IsPaused())
	{
		return;   // 一時停止中は止める
	}

	// 撃破済みなら、ここで消える
	if (state == enState_Defeated)
	{
		DeleteGO(this);
		return;
	}

	// 決まった時間がたったら、去る
	elapsedTime += g_gameTime->GetFrameDeltaTime();
	if (lifeTime > 0.0f && elapsedTime >= lifeTime)
	{
		DeleteGO(this);
		return;
	}

	// 動いて画面の外へ出たら、去る(出現位置から動いていない敵は調べない)
	// 動いたり撃ったりする前に調べるので、画面の外から弾を撃つことはない
	bool hasMoved = (position - startPosition).LengthSq() > 0.0f;
	if (hasMoved && IsOutOfScreen())
	{
		DeleteGO(this);
		return;
	}

	OnUpdate();   // 子クラスの追加処理(動く・弾を撃つなど)

	if (IsHitPlayer())
	{
		OnHitPlayer();
	}

	UpdateModel();
}

void Enemy::UpdateModel()
{
	UpdateRotation();

	// position は本体の中心。モデルの原点は中心からずれているので、向きに合わせてずらして置く
	Vector3 offset = centerOffset;
	modelRotation.Apply(offset);

	modelRender.SetRotation(modelRotation);
	modelRender.SetPosition(position - offset);
	modelRender.Update();
}

// 敵の位置を画面上の位置に直して、画面の外かどうかを調べる(画面の端が ±1.0)
bool Enemy::IsOutOfScreen() const
{
	Vector4 clipPos(position.x, position.y, position.z, 1.0f);
	g_camera3D->GetViewProjectionMatrix().Apply(clipPos);

	// カメラの後ろにいるなら、画面の外
	if (clipPos.w <= 0.0f)
	{
		return true;
	}

	float screenX = clipPos.x / clipPos.w;
	float screenY = clipPos.y / clipPos.w;
	return fabsf(screenX) > SCREEN_LEAVE_MARGIN || fabsf(screenY) > SCREEN_LEAVE_MARGIN;
}

// プレイヤーの方を向く(横と上下)。向かない設定の敵は、Start で決めた向きのまま
void Enemy::UpdateRotation()
{
	if (!isFacingPlayer)
	{
		return;
	}

	Player* player = FindPlayer();
	if (player == nullptr)
	{
		return;
	}

	Vector3 toPlayer = player->GetPosition() - position;
	float distance = toPlayer.Length();
	if (distance <= 0.0f)
	{
		return;
	}

	// 正面が +Z のモデルを、プレイヤーへ向ける角度(ラジアン)
	float yaw = atan2f(toPlayer.x, toPlayer.z);      // 横の向き(Y軸まわり)
	float pitch = -asinf(toPlayer.y / distance);     // 上下の向き(X軸まわり。プレイヤーが下なら、下を向く)

	// 先に上下に傾けて、そのあと横に回す(順番を逆にすると、斜めにねじれる)
	Quaternion pitchRotation;
	pitchRotation.SetRotationX(pitch);
	Quaternion yawRotation;
	yawRotation.SetRotationY(yaw);

	modelRotation.Multiply(pitchRotation, yawRotation);   // 前に書いた回転が、先に行われる
}

// ---------- ダメージと撃破(共通) ----------

void Enemy::Damage(int damage)
{
	// 撃破済みの敵には、ダメージを与えない
	if (state != enState_Alive)
	{
		return;
	}

	hp -= damage;
	if (hp > 0)
	{
		Game::PlaySe(enSe_EnemyHit);   // 倒れなかったときだけ。倒したときは、撃破の音を鳴らす
	}
	CheckDefeat();
}

// HP が 0 以下なら撃破にする
void Enemy::CheckDefeat()
{
	if (hp > 0)
	{
		return;
	}

	hp = 0;
	Defeat();
}

void Enemy::Defeat()
{
	state = enState_Defeated;
	DeleteOwnBullets();   // この敵が撃った弾は、敵と一緒に消える

	// 得点を加える
	Score* scoreObject = FindGO<Score>("score");
	if (scoreObject != nullptr)
	{
		scoreObject->AddScore(score);
	}

	OnDefeated();   // 子クラスの追加処理(スコア加算など、後で使う)
}

// この敵が撃った弾を、全部使い終わりにする(弾は使い回すので、消さずに取っておく)
void Enemy::DeleteOwnBullets()
{
	EnemyBullet::DeactivateOwned(id);
}

// ---------- 当たり判定(共通) ----------

// 敵の当たり判定と、相手の球(位置と半径)が重なっているか
bool Enemy::IsHit(const Vector3& targetPos, float targetRadius) const
{
	if (collider.shape == enShape_Sphere)
	{
		return IsHitSphere(targetPos, targetRadius);
	}

	return IsHitBox(targetPos, targetRadius);
}

// 判定の中心 = 敵の位置 + モデルに合わせたずれ
Vector3 Enemy::CalcColliderCenter() const
{
	return position + collider.offset;
}

// 球どうし:中心の距離が、半径の合計より近ければ当たり
bool Enemy::IsHitSphere(const Vector3& targetPos, float targetRadius) const
{
	float distance = (targetPos - CalcColliderCenter()).Length();
	return distance < collider.size.x + targetRadius;
}

// 箱と球:箱の上で球の中心にいちばん近い点を探し、その距離が半径より近ければ当たり
bool Enemy::IsHitBox(const Vector3& targetPos, float targetRadius) const
{
	Vector3 local = targetPos - CalcColliderCenter();

	Vector3 closest;
	closest.x = Clamp(local.x, -collider.size.x, collider.size.x);
	closest.y = Clamp(local.y, -collider.size.y, collider.size.y);
	closest.z = Clamp(local.z, -collider.size.z, collider.size.z);

	float distance = (local - closest).Length();
	return distance < targetRadius;
}

bool Enemy::IsHitPlayer() const
{
	Player* player = FindPlayer();
	if (player == nullptr)
	{
		return false;
	}

	// 敵の判定の形に合わせて、プレイヤー(箱)と重なっているかを聞く
	if (collider.shape == enShape_Sphere)
	{
		return player->IsHitSphere(CalcColliderCenter(), collider.size.x);
	}

	return player->IsHitBox(CalcColliderCenter(), collider.size);
}

Player* Enemy::FindPlayer() const
{
	return FindGO<Player>("player");
}

// 一辺の長さから、立方体の当たり判定を作る
EnemyCollider Enemy::MakeBoxCollider(float sideLength) const
{
	float half = sideLength * 0.5f;   // size は中心からの半分の長さ

	EnemyCollider box;
	box.shape = enShape_Box;
	box.size = Vector3(half, half, half);
	box.offset = Vector3::Zero;       // 原点が本体の中心なので、ずれなし
	return box;
}

// 時間を進めて、interval 秒たったら true を返す(そのとき timer は 0 に戻る)
bool Enemy::CountUpTimer(float& timer, float interval) const
{
	timer += g_gameTime->GetFrameDeltaTime();
	if (timer < interval)
	{
		return false;
	}

	timer = 0.0f;
	return true;
}

// 出現した位置から見て、画面の内側へ向かう向き
Vector3 Enemy::CalcInwardDirection() const
{
	const float EDGE_X = 1.0f;   // これより左右にいたら「端」とみなす

	if (startPosition.x < -EDGE_X)
	{
		return Vector3(1.0f, 0.0f, 0.0f);    // 左端 → 右へ
	}
	if (startPosition.x > EDGE_X)
	{
		return Vector3(-1.0f, 0.0f, 0.0f);   // 右端 → 左へ
	}
	return Vector3(0.0f, -1.0f, 0.0f);       // 中央 → 下へ
}

// 弾を撃ち出す位置。本体の中心だと、遠近法のせいで、見た目の面より内側に見える
Vector3 Enemy::CalcMuzzlePosition() const
{
	Player* player = FindPlayer();
	if (player == nullptr)
	{
		return position;
	}

	Vector3 toPlayer = player->GetPosition() - position;
	if (toPlayer.Length() <= 0.0f)
	{
		return position;
	}
	toPlayer.Normalize();

	return position + toPlayer * collider.size.x;   // size.x は、箱なら中心から面までの長さ、球なら半径
}

// ---------- 描画 ----------

void Enemy::Render(RenderContext& rc)
{
	// 撃破済みの敵は描かない
	if (state == enState_Alive)
	{
		modelRender.Draw(rc);
	}
}