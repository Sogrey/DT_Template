// Fill out your copyright notice in the Description page of Project Settings.


#include "CommonUtils.h"

#include <iostream>
#include <vector>

//获取自定义最大点的float曲线
UCurveFloat* UCommonUtils::GetCurveFloatFromKeyValues(TMap<float, float> KeyValues) {
	UCurveFloat* TimeLineCurve = NewObject<UCurveFloat>();

	for (auto It = KeyValues.CreateConstIterator(); It; ++It) {//注意自增方向
		float key = It.Key();//获得键值
		float value = It.Value();//获得值禁止修改

		TimeLineCurve->FloatCurve.AddKey(key, value);
	}

	return TimeLineCurve;
}
//漫游视点的旋转值修正	
//           180 -180
//      135            -135    
//
//    90        .          -90                       
//
//       45           -45
//             0
//顺时针旋转时: -135 -> 225; 
//              -45 -> 315  
//第二周：      45 -> 405
FVector UCommonUtils::CheckRotateValue(FVector rotate1, FVector rotate2)
{
	//正负修正 
	//罗盘 左半为正  右半为负
	if ((rotate1.X < 0 && rotate2.X>0) || (rotate1.X > 0 && rotate2.X < 0))
	{
		float _x = abs(rotate2.X - rotate1.X);
		if (_x > 360 - _x)
		{
			rotate2.X = rotate2.X > 0 ? (rotate2.X - 360) : (360 + rotate2.X);
		}
	}
	if ((rotate1.Y < 0 && rotate2.Y>0) || (rotate1.Y > 0 && rotate2.Y < 0))
	{
		float _y = abs(rotate2.Y - rotate1.Y);
		if (_y > 360 - _y)
		{
			rotate2.Y = rotate2.Y > 0 ? (rotate2.Y - 360) : (360 + rotate2.Y);
		}
	}

	if ((rotate1.Z < 0 && rotate2.Z>0) || (rotate1.Z > 0 && rotate2.Z < 0))
	{
		float _z = abs(rotate2.Z - rotate1.Z);
		if (_z > 360 - _z)
		{
			rotate2.Z = rotate2.Z > 0 ? (rotate2.Z - 360) : (360 + rotate2.Z);
		}
	}

	//圆周修正
	float _y = abs(rotate2.Y - rotate1.Y);
	if (_y > 360 - _y)
	{
		rotate2.Y += (round(rotate1.Y / 360) * 360);
	}

	float _z = abs(rotate2.Z - rotate1.Z);
	if (_z > 360 - _z)
	{
		rotate2.Z += (round(rotate1.Z / 360) * 360);
	}


	return rotate2;
}

std::wstring fromCharCode(std::initializer_list<char32_t> codes) {
	std::wstring result;
	for (char32_t code : codes) {
		if (code <= 0xFFFF) {
			// 单个16位单元可以表示字符
			result.push_back(static_cast<char16_t>(code));
		}
		else {
			// 需要使用代理对来表示字符
			char16_t highSurrogate = 0xD800 + (static_cast<uint16_t>((code - 0x10000) >> 10));
			char16_t lowSurrogate = 0xDC00 + (static_cast<uint16_t>((code - 0x10000) & 0x3FF));
			result.push_back(highSurrogate);
			result.push_back(lowSurrogate);
		}
	}
	return result;
}

// GetIconFontFromUnicode(0xE91D); // 假设这是你想要显示的IconFont字符的Unicode编码。
FText UCommonUtils::GetIconFontFromUnicode(const int64 UnicodeString) {
	//std::wstring wstr(L"");
	std::wstring wstr(fromCharCode({ static_cast<uint32_t>(UnicodeString) }));
	FString fromCstring(wstr.data());
	FText Text = FText::FromString(fromCstring);
	return Text;
}