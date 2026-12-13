#pragma once

// 3D空間の位置を、画面の位置に直す(カメラから見た位置を求める)
//   弾・爆発の演出・自機の弾など、3Dの位置に絵を重ねるものが使う
namespace ScreenView
{
	// 画面上の1点(画面の中央が原点、上がプラス。単位はピクセル)
	struct Point
	{
		float x = 0.0f;
		float y = 0.0f;
		float distance = 1.0f;   // カメラからの距離に比例する値(大きいほど奥。絵の大きさを決めるのに使う)
	};

	// 3D の位置を画面の位置に直す。カメラの後ろにあるときは false
	bool WorldToScreen(const Vector3& world, Point& result);
}