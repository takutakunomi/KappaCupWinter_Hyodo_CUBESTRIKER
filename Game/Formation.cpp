// 【ファイルの役割】敵の隊列
//   できること:横一列・V字・ランダム・挟み撃ちの出現位置づくり
//   つながり:Seaofclouds だけが使う。敵の種類は知らず、位置だけを返す
#include "stdafx.h"
#include "Formation.h"

namespace
{
	const float LEFT_X = -450.0f;    // 出現できる範囲(左はし)
	const float RIGHT_X = 450.0f;    // 出現できる範囲(右はし)
	const float TOP_Y = 240.0f;      // 出現できる範囲(上)
	const float BOTTOM_Y = 60.0f;    // 出現できる範囲(下)
	const float MIDDLE_Y = (TOP_Y + BOTTOM_Y) * 0.5f;

	const float MIN_DISTANCE = 200.0f;   // ランダムのとき、敵どうしがこれより近くならないようにする
	const int RETRY_COUNT = 20;          // ランダムで、近すぎたときにやり直す回数

	// 0.0〜1.0 のランダムな値
	float RandomRate()
	{
		return (float)rand() / RAND_MAX;
	}

	// 横一列:左はしから右はしまで、同じ間隔で並べる
	void MakeLine(int count, Formation::Position out[])
	{
		for (int i = 0; i < count; i++)
		{
			float rate = (count > 1) ? (float)i / (count - 1) : 0.5f;
			out[i].x = LEFT_X + (RIGHT_X - LEFT_X) * rate;
			out[i].y = TOP_Y;
		}
	}

	// V字:横は一列と同じで、まん中ほど下にする
	void MakeV(int count, Formation::Position out[])
	{
		MakeLine(count, out);
		for (int i = 0; i < count; i++)
		{
			float rate = fabsf(out[i].x) / RIGHT_X;   // まん中が 0、はしが 1
			out[i].y = BOTTOM_Y + (TOP_Y - BOTTOM_Y) * rate;
		}
	}

	// ランダム:近すぎない位置を、ランダムに選ぶ
	void MakeRandom(int count, Formation::Position out[])
	{
		for (int i = 0; i < count; i++)
		{
			for (int retry = 0; retry < RETRY_COUNT; retry++)
			{
				out[i].x = LEFT_X + (RIGHT_X - LEFT_X) * RandomRate();
				out[i].y = BOTTOM_Y + (TOP_Y - BOTTOM_Y) * RandomRate();

				bool isNear = false;
				for (int j = 0; j < i; j++)
				{
					float dx = out[i].x - out[j].x;
					float dy = out[i].y - out[j].y;
					if (dx * dx + dy * dy < MIN_DISTANCE * MIN_DISTANCE)
					{
						isNear = true;
					}
				}
				if (!isNear)
				{
					break;
				}
			}
		}
	}

	// 挟み撃ち:左・右・左・右…の順に、左右のはしへ並べる(左は上から順に、右も上から順に)
	void MakePincer(int count, Formation::Position out[])
	{
		const float ROW_GAP = 90.0f;   // 段と段の間

		for (int i = 0; i < count; i++)
		{
			int row = i / 2;
			bool isLeft = (i % 2 == 0);

			out[i].x = isLeft ? LEFT_X : RIGHT_X;
			out[i].y = TOP_Y - ROW_GAP * row;
		}
	}
}

void Formation::MakePositions(EnFormation formation, int count, Position out[MAX_COUNT])
{
	if (count > MAX_COUNT)
	{
		count = MAX_COUNT;
	}

	switch (formation)
	{
	case enFormation_Line:
		MakeLine(count, out);
		break;
	case enFormation_V:
		MakeV(count, out);
		break;
	case enFormation_Random:
		MakeRandom(count, out);
		break;
	case enFormation_Pincer:
		MakePincer(count, out);
		break;
	}
}