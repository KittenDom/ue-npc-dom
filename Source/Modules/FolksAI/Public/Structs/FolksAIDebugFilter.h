#pragma once

#include "FolksAIDebugFilter.generated.h"

USTRUCT(BlueprintType)
struct FFolksAIDebugFilter
{
	GENERATED_BODY()

public:
	// Substring match against pawn name OR AIController name (case-insensitive)
	UPROPERTY(BlueprintReadWrite, Category="Filter")
	FString NPCNameSubstring;

	// Only include NPCs whose pawn has this gameplay tag (exact match)
	// e.g. "NPC.Folk" — leave empty to skip tag filtering
	UPROPERTY(BlueprintReadWrite, Category="Filter")
	FString NPCTag;

	// Substring match against blackboard key name (case-insensitive)
	UPROPERTY(BlueprintReadWrite, Category="Filter")
	FString KeyNameSubstring;

	// Filter by type: "bool","int","float","string","vector","rotator",
	//                 "object","class","enum","name" — empty = all types
	UPROPERTY(BlueprintReadWrite, Category="Filter")
	FString KeyDataType;

	// Filter by key group name (the category group set on the BB asset key), turned out this is WITH_EDITORONLY_DATA
	UPROPERTY(BlueprintReadWrite, Category="Filter")
	FString KeyGroup;
};

USTRUCT(BlueprintType)
struct FFolksAIBlackboardSetter
{
	GENERATED_BODY()

public:
	// Exact pawn name or AIController name to target
	UPROPERTY(BlueprintReadWrite, Category="Debug")
	FString NPCName;

	// Exact blackboard key name
	UPROPERTY(BlueprintReadWrite, Category="Debug")
	FString KeyName;

	// The value as a string — interpreted based on the actual key type
	// bool:   "true" / "false"
	// int:    "42"
	// float:  "3.14"
	// string: any string
	// name:   any name string
	UPROPERTY(BlueprintReadWrite, Category="Debug")
	FString Value;
};
