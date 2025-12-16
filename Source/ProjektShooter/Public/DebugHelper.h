// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

namespace Debug
{
	static void PrintDebugInfo(const FString& Msg, const FColor& Color=FColor::White,
		const float& Time=5.f, const int32& Key=-1)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(Key, Time, Color, Msg);
			UE_LOG(LogTemp, Warning, TEXT("%s"), *Msg);
		}
	}
}