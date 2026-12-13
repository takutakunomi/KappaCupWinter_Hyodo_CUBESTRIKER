#pragma once

// 数の計算で、いろいろな所から使うもの
namespace NumberHelper
{
	// 値を minValue 〜 maxValue の範囲に収める
	inline float Limit(float value, float minValue, float maxValue)
	{
		return max(minValue, min(maxValue, value));
	}
}