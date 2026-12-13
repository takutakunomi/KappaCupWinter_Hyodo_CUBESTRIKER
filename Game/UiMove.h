#pragma once

// 画面の演出(UI)で使う、動きの計算(ゆっくり始まる・ゆっくり止まる、など)
//   タイトル・ゲームクリア・ゲームオーバー・リザルトなど、どの画面からでも使える
namespace UiMove
{
	constexpr float PI = 3.14159265f;

	// 0 〜 1 の範囲に収める
	inline float Limit01(float value)
	{
		return max(0.0f, min(value, 1.0f));
	}

	// 最初は速く、終わりに近づくほどゆっくり止まる(t は 0 〜 1)
	inline float SlowStop(float t)
	{
		return 1.0f - powf(1.0f - t, 3.0f);
	}

	// 最初はゆっくり、だんだん速くなる(t は 0 〜 1)
	inline float SlowStart(float t)
	{
		return t * t;
	}

	// 「ポン」と弾んで出る大きさ:fromScale → maxScale(大きくなりすぎる) → 1.0(元の大きさ)
	//   t:出てからの時間(秒)  growTime:maxScale まで大きくなる時間  settleTime:1.0 に戻る時間
	inline float PopScale(float t, float fromScale, float maxScale, float growTime, float settleTime)
	{
		if (t <= 0.0f)
		{
			return fromScale;   // 出る前
		}
		if (t < growTime)
		{
			return fromScale + (maxScale - fromScale) * SlowStop(t / growTime);
		}
		if (t < growTime + settleTime)
		{
			return maxScale - (maxScale - 1.0f) * SlowStop((t - growTime) / settleTime);
		}
		return 1.0f;
	}

	// 上から落ちて、はずんで止まる動き(t は 0 〜 1。0 のとき 0、1 のとき 1)
	inline float FallAndJump(float t)
	{
		if (t < 1.0f / 2.75f)
		{
			return 7.5625f * t * t;
		}
		if (t < 2.0f / 2.75f)
		{
			t -= 1.5f / 2.75f;
			return 7.5625f * t * t + 0.75f;
		}
		if (t < 2.5f / 2.75f)
		{
			t -= 2.25f / 2.75f;
			return 7.5625f * t * t + 0.9375f;
		}
		t -= 2.625f / 2.75f;
		return 7.5625f * t * t + 0.984375f;
	}

	// 少し行きすぎてから、戻って止まる動き(t は 0 〜 1)
	inline float GoPastAndBack(float t)
	{
		const float PAST = 1.70158f;   // 行きすぎる大きさ
		float u = t - 1.0f;
		return 1.0f + (PAST + 1.0f) * u * u * u + PAST * u * u;
	}
}