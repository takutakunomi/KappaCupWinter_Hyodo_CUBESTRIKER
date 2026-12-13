#include "stdafx.h"
#include "ScreenView.h"

bool ScreenView::WorldToScreen(const Vector3& world, Point& result)
{
	Matrix viewProj = g_camera3D->GetViewProjectionMatrix();
	Vector4 clip(world.x, world.y, world.z, 1.0f);
	viewProj.Apply(clip);

	// カメラの後ろにあるものは、画面に出ない
	if (clip.w <= 0.0f)
	{
		return false;
	}

	result.x = clip.x / clip.w * g_graphicsEngine->GetFrameBufferWidth() * 0.5f;
	result.y = clip.y / clip.w * g_graphicsEngine->GetFrameBufferHeight() * 0.5f;
	result.distance = clip.w;
	return true;
}