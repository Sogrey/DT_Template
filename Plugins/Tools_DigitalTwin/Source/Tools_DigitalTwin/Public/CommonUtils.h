// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "CommonUtils.generated.h"

/**
 *
 */
UCLASS()
class TOOLS_DIGITALTWIN_API UCommonUtils : public UObject
{
	GENERATED_BODY()


public:

	//自定义浮点曲线，蓝图中不能动态指定
	UFUNCTION(BlueprintCallable, Category = "DigitalTwin")
	static  UCurveFloat* GetCurveFloatFromKeyValues(TMap<float, float> KeyValues);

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
	UFUNCTION(BlueprintCallable, Category = "DigitalTwin")
	static  FVector CheckRotateValue(FVector rotate1, FVector rotate2);


	UFUNCTION(BlueprintCallable, Category = "DigitalTwin|IconFont")
	static FText GetIconFontFromUnicode(const int64 UnicodeString);

};
