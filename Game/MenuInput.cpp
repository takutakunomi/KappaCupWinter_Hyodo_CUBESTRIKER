#include "stdafx.h"
#include "MenuInput.h"

namespace
{
	const float STICK_THRESHOLD = 0.5f;   // スティックを、この長さ以上倒したら「動かした」とする
}

int MenuInput::ReadMove(bool isSideBySide)
{
	EnButton backButton = isSideBySide ? enButtonLeft : enButtonUp;
	EnButton nextButton = isSideBySide ? enButtonRight : enButtonDown;
	if (g_pad[0]->IsTrigger(backButton))
	{
		return -1;
	}
	if (g_pad[0]->IsTrigger(nextButton))
	{
		return 1;
	}

	// スティックは、倒した瞬間だけ「動かした」とする
	float stick = isSideBySide ? g_pad[0]->GetLStickXF() : -g_pad[0]->GetLStickYF();   // 縦のときは、上に倒すと前なので、向きを逆にする
	bool isTilted = fabsf(stick) > STICK_THRESHOLD;
	int move = 0;
	if (isTilted && !wasStickTilted)
	{
		move = (stick > 0.0f) ? 1 : -1;
	}

	wasStickTilted = isTilted;

	return move;
}