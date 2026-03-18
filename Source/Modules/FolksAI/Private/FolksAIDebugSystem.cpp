// Copyright @subajat1 2026.


#include "FolksAIDebugSystem.h"

#include "AIController.h"
#include "FolksAI.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTagContainer.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Bool.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Class.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Enum.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Float.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Int.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Name.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_NativeEnum.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Rotator.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_String.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "Kismet/GameplayStatics.h"
#include "Structs/FolksAIDebugFilter.h"

UFolksAIDebugSystem* UFolksAIDebugSystem::liveInstance = nullptr;

void UFolksAIDebugSystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	liveInstance = this;
	UE_LOG(LogFolksAI, Warning, TEXT("=== %hs called. this=%p LiveInstance=%p"), __FUNCTION__, this, liveInstance);
}

void UFolksAIDebugSystem::Deinitialize()
{
	UE_LOG(LogFolksAI, Warning, TEXT("=== %hs called. LiveInstance=%p"), __FUNCTION__, liveInstance);
	liveInstance = nullptr;

	Super::Deinitialize();
}

bool UFolksAIDebugSystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return true; // change this if not required.
}

FString UFolksAIDebugSystem::GetPulseAIDebugSystem()
{
	return TEXT("Pulse");
}

FString UFolksAIDebugSystem::GetAllActiveBlackboardData(FFolksAIDebugFilter params)
{
	UE_LOG(LogFolksAI, Warning, TEXT("=== %hs called. this=%p LiveInstance=%p GameInstance=%p"), __FUNCTION__, this, liveInstance, GetGameInstance());

	// CDO redirect
	if (!GetGameInstance())
	{
		if (liveInstance)
		{
			return liveInstance->GetAllActiveBlackboardData(params);
		}
		return TEXT("{\"error\": \"Live instance not ready\"}");
	}

	UWorld* world = GetWorld();
	if (!world)
	{
		return TEXT("{\"error\": \"No world\"}");
	}

	TSharedPtr<FJsonObject> rootObj = MakeShared<FJsonObject>();
	TArray<TSharedPtr<FJsonValue>> npcArray;

	// Iterate pawns — more reliable than AIController iteration
	TArray<AActor*> pawns;
	UGameplayStatics::GetAllActorsOfClass(world, APawn::StaticClass(), pawns);

	for (AActor* pawnActor : pawns)
	{
		APawn* pawn = Cast<APawn>(pawnActor);
		if (!pawn)
		{
			continue;
		}

		AAIController* aic = Cast<AAIController>(pawn->GetController());
		if (!aic)
		{
			continue;
		}

		// --- NPC name filter (pawn name OR controller name) ---
		if (!params.NPCNameSubstring.IsEmpty())
		{
			const bool bPawnMatch = pawn->GetName().Contains(params.NPCNameSubstring, ESearchCase::IgnoreCase);
			const bool bControllerMatch = aic->GetName().Contains(params.NPCNameSubstring, ESearchCase::IgnoreCase);
			if (!bPawnMatch && !bControllerMatch)
			{
				continue;
			}
		}

		// --- NPC tag filter ---
		if (!params.NPCTag.IsEmpty())
		{
			const FGameplayTag tag = FGameplayTag::RequestGameplayTag(FName(*params.NPCTag), false);
			if (tag.IsValid())
			{
				const IGameplayTagAssetInterface* tagInterface = Cast<IGameplayTagAssetInterface>(pawn);
				if (!tagInterface || !tagInterface->HasMatchingGameplayTag(tag))
				{
					continue;
				}
			}
		}

		UBlackboardComponent* bb = aic->GetBlackboardComponent();
		if (!bb)
		{
			continue;
		}

		const UBlackboardData* bbAsset = bb->GetBlackboardAsset();
		if (!bbAsset)
		{
			continue;
		}

		// --- Build per-NPC object ---
		TSharedPtr<FJsonObject> npcObj = MakeShared<FJsonObject>();
		npcObj->SetStringField(TEXT("NPC"), pawn->GetName());
		npcObj->SetStringField(TEXT("Controller"), aic->GetName());
		npcObj->SetStringField(TEXT("BBAsset"), bbAsset->GetName());

		TArray<TSharedPtr<FJsonValue>> keyArray;

		// Walk the full key list including parent BB assets
		const UBlackboardData* currentBBAsset = bbAsset;
		while (currentBBAsset)
		{
			for (const FBlackboardEntry& entry : currentBBAsset->Keys)
			{
				FString typeStr, valueStr, groupStr;
				if (!ResolveKeyValue(bb, entry, params, typeStr, valueStr, groupStr))
				{
					continue;
				}

				TSharedPtr<FJsonObject> keyObj = MakeShared<FJsonObject>();
				keyObj->SetStringField(TEXT("key"), entry.EntryName.ToString());
				keyObj->SetStringField(TEXT("type"), typeStr);
				keyObj->SetStringField(TEXT("value"), valueStr);

				if (!groupStr.IsEmpty())
				{
					keyObj->SetStringField(TEXT("group"), groupStr);
				}

				keyArray.Add(MakeShared<FJsonValueObject>(keyObj));
			}

			currentBBAsset = currentBBAsset->Parent; // Walk up parent blackboard asset chain
		}

		npcObj->SetArrayField(TEXT("Blackboard"), keyArray);
		npcArray.Add(MakeShared<FJsonValueObject>(npcObj));
	}

	rootObj->SetArrayField(TEXT("NPCs"), npcArray);

	// Echo back the active filters for traceability
	TSharedPtr<FJsonObject> filterObj = MakeShared<FJsonObject>();
	filterObj->SetStringField(TEXT("NPCNameSubstring"), params.NPCNameSubstring);
	filterObj->SetStringField(TEXT("NPCTag"), params.NPCTag);
	filterObj->SetStringField(TEXT("KeyNameSubstring"), params.KeyNameSubstring);
	filterObj->SetStringField(TEXT("KeyDataType"), params.KeyDataType);
	filterObj->SetStringField(TEXT("KeyGroup"), params.KeyGroup);
	rootObj->SetObjectField(TEXT("ActiveFilters"), filterObj);

	FString output;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&output);
	FJsonSerializer::Serialize(rootObj.ToSharedRef(), Writer);
	return output;
}

FString UFolksAIDebugSystem::SetBlackboardValue(const FFolksAIBlackboardSetter params)
{
	UE_LOG(LogFolksAI, Warning, TEXT("=== %hs called. this=%p LiveInstance=%p GameInstance=%p"), __FUNCTION__, this, liveInstance, GetGameInstance());

	// CDO redirect
	if (!GetGameInstance())
	{
		if (liveInstance)
		{
			return liveInstance->SetBlackboardValue(params);
		}
		return TEXT("{\"error\": \"Live instance not ready\"}");
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return TEXT("{\"error\": \"No world\"}");
	}

	if (params.NPCName.IsEmpty() || params.KeyName.IsEmpty())
	{
		return TEXT("{\"error\": \"NPCName and KeyName are required\"}");
	}

	// Find the target pawn
	UBlackboardComponent* bbCmp = nullptr;
	FString FoundAs = TEXT("");

	TArray<AActor*> Pawns;
	UGameplayStatics::GetAllActorsOfClass(World, APawn::StaticClass(), Pawns);

	for (AActor* Actor : Pawns)
	{
		APawn* Pawn = Cast<APawn>(Actor);
		if (!Pawn)
		{
			continue;
		}

		AAIController* AIC = Cast<AAIController>(Pawn->GetController());
		if (!AIC)
		{
			continue;
		}

		const bool bMatchPawn = Pawn->GetName().Equals(params.NPCName, ESearchCase::IgnoreCase);
		const bool bMatchAIC = AIC->GetName().Equals(params.NPCName, ESearchCase::IgnoreCase);
		if (!bMatchPawn && !bMatchAIC)
		{
			continue;
		}

		bbCmp = AIC->GetBlackboardComponent();
		FoundAs = Pawn->GetName();
		break;
	}

	if (!bbCmp)
	{
		return FString::Printf(TEXT("{\"error\": \"NPC '%s' not found or has no blackboard\"}"), *params.NPCName);
	}

	const UBlackboardData* bbAsset = bbCmp->GetBlackboardAsset();
	if (!bbAsset)
	{
		return TEXT("{\"error\": \"Blackboard has no asset\"}");
	}

	const FName keyName(*params.KeyName);
	const FBlackboardEntry* entry = nullptr;

	// Walk parent chain
	const UBlackboardData* currentBBData = bbAsset;
	while (currentBBData && !entry)
	{
		for (const FBlackboardEntry& e : currentBBData->Keys)
		{
			if (e.EntryName == keyName)
			{
				entry = &e;
				break;
			}
		}
		currentBBData = currentBBData->Parent;
	}

	if (!entry)
	{
		return FString::Printf(TEXT("{\"error\": \"Key '%s' not found in blackboard\"}"), *params.KeyName);
	}

	if (!entry->KeyType)
	{
		return TEXT("{\"error\": \"Key has no type\"}");
	}

	const UClass* keyTypeClass = entry->KeyType->GetClass();

	// [--- Apply value by type ---] Only primitives supported — no object/class/enum (those need asset references)

	if (keyTypeClass == UBlackboardKeyType_Bool::StaticClass())
	{
		const bool bVal = params.Value.TrimStartAndEnd().ToLower() == TEXT("true");
		bbCmp->SetValueAsBool(keyName, bVal);
	}
	else if (keyTypeClass == UBlackboardKeyType_Int::StaticClass())
	{
		if (!params.Value.IsNumeric())
			return TEXT("{\"error\": \"Value is not a valid integer\"}");
		bbCmp->SetValueAsInt(keyName, FCString::Atoi(*params.Value));
	}
	else if (keyTypeClass == UBlackboardKeyType_Float::StaticClass())
	{
		if (!params.Value.IsNumeric())
			return TEXT("{\"error\": \"Value is not a valid float\"}");
		bbCmp->SetValueAsFloat(keyName, FCString::Atof(*params.Value));
	}
	else if (keyTypeClass == UBlackboardKeyType_String::StaticClass())
	{
		bbCmp->SetValueAsString(keyName, params.Value);
	}
	else if (keyTypeClass == UBlackboardKeyType_Name::StaticClass())
	{
		bbCmp->SetValueAsName(keyName, FName(*params.Value));
	}
	else if (keyTypeClass == UBlackboardKeyType_Vector::StaticClass())
	{
		FVector vec = FVector::ZeroVector;
		if (params.Value.Contains(TEXT("X=")))
		{
			FVector::FReal X = 0, Y = 0, Z = 0;
			FParse::Value(*params.Value, TEXT("X="), X);
			FParse::Value(*params.Value, TEXT("Y="), Y);
			FParse::Value(*params.Value, TEXT("Z="), Z);
			vec = FVector(X, Y, Z);
		}
		else
		{
			TArray<FString> vecParts;
			params.Value.ParseIntoArray(vecParts, TEXT(","));
			if (vecParts.Num() >= 3)
			{
				vec = FVector(FCString::Atof(*vecParts[0]),
				              FCString::Atof(*vecParts[1]),
				              FCString::Atof(*vecParts[2]));
			}
		}
		bbCmp->SetValueAsVector(keyName, vec);
	}
	else
	{
		return FString::Printf(TEXT("{\"error\": \"Type '%s' is not supported for remote set\"}"), *entry->KeyType->GetClass()->GetName());
	}

	return FString::Printf(TEXT("{\"ok\": true, \"NPC\": \"%s\", \"key\": \"%s\", \"value\": \"%s\"}"), *FoundAs, *params.KeyName, *params.Value);
}

bool UFolksAIDebugSystem::ResolveKeyValue(const UBlackboardComponent* bbCmp, const FBlackboardEntry& bbEntry, const FFolksAIDebugFilter& filter, FString& outTypeStr, FString& outValueStr, FString& outGroupStr)
{
	if (!bbEntry.KeyType)
	{
		return false;
	}

	const FName keyName = bbEntry.EntryName;
	const FString keyNameStr = keyName.ToString();
	const UClass* keyTypeClass = bbEntry.KeyType->GetClass();

	// --- Resolve type string ---
	if (keyTypeClass == UBlackboardKeyType_Bool::StaticClass())
	{
		outTypeStr = TEXT("bool");
	}
	else if (keyTypeClass == UBlackboardKeyType_Int::StaticClass())
	{
		outTypeStr = TEXT("int");
	}
	else if (keyTypeClass == UBlackboardKeyType_Float::StaticClass())
	{
		outTypeStr = TEXT("float");
	}
	else if (keyTypeClass == UBlackboardKeyType_String::StaticClass())
	{
		outTypeStr = TEXT("string");
	}
	else if (keyTypeClass == UBlackboardKeyType_Name::StaticClass())
	{
		outTypeStr = TEXT("name");
	}
	else if (keyTypeClass == UBlackboardKeyType_Vector::StaticClass())
	{
		outTypeStr = TEXT("vector");
	}
	else if (keyTypeClass == UBlackboardKeyType_Rotator::StaticClass())
	{
		outTypeStr = TEXT("rotator");
	}
	else if (keyTypeClass == UBlackboardKeyType_Object::StaticClass())
	{
		outTypeStr = TEXT("object");
	}
	else if (keyTypeClass == UBlackboardKeyType_Class::StaticClass())
	{
		outTypeStr = TEXT("class");
	}
	else if (keyTypeClass == UBlackboardKeyType_Enum::StaticClass())
	{
		outTypeStr = TEXT("enum");
	}
	else if (keyTypeClass == UBlackboardKeyType_NativeEnum::StaticClass())
	{
		outTypeStr = TEXT("enum");
	}
	else
	{
		outTypeStr = TEXT("unknown");
	}

#if WITH_EDITORONLY_DATA
	// [--- Group ---] FBlackboardEntry stores the category in EntryCategory (an FName)
	outGroupStr = bbEntry.EntryCategory.IsNone()
		? TEXT("")
		: bbEntry.EntryCategory.ToString();
#endif

	if (!filter.KeyNameSubstring.IsEmpty())
	{
		if (!keyNameStr.Contains(filter.KeyNameSubstring, ESearchCase::IgnoreCase))
		{
			return false;
		}
	}

	if (!filter.KeyDataType.IsEmpty())
	{
		if (!outTypeStr.Equals(filter.KeyDataType, ESearchCase::IgnoreCase))
		{
			return false;
		}
	}

	if (!filter.KeyGroup.IsEmpty())
	{
		if (!outGroupStr.Contains(filter.KeyGroup, ESearchCase::IgnoreCase))
		{
			return false;
		}
	}

	// --- Resolve value string ---
	if (keyTypeClass == UBlackboardKeyType_Bool::StaticClass())
	{
		outValueStr = bbCmp->GetValueAsBool(keyName) ? TEXT("true") : TEXT("false");
	}
	else if (keyTypeClass == UBlackboardKeyType_Int::StaticClass())
	{
		outValueStr = FString::FromInt(bbCmp->GetValueAsInt(keyName));
	}
	else if (keyTypeClass == UBlackboardKeyType_Float::StaticClass())
	{
		outValueStr = FString::SanitizeFloat(bbCmp->GetValueAsFloat(keyName));
	}
	else if (keyTypeClass == UBlackboardKeyType_String::StaticClass())
	{
		outValueStr = bbCmp->GetValueAsString(keyName);
	}
	else if (keyTypeClass == UBlackboardKeyType_Name::StaticClass())
	{
		outValueStr = bbCmp->GetValueAsName(keyName).ToString();
	}
	else if (keyTypeClass == UBlackboardKeyType_Vector::StaticClass())
	{
		const FVector V = bbCmp->GetValueAsVector(keyName);
		outValueStr = FString::Printf(TEXT("X=%.2f Y=%.2f Z=%.2f"), V.X, V.Y, V.Z);
	}
	else if (keyTypeClass == UBlackboardKeyType_Rotator::StaticClass())
	{
		const FRotator R = bbCmp->GetValueAsRotator(keyName);
		outValueStr = FString::Printf(TEXT("P=%.2f Y=%.2f R=%.2f"), R.Pitch, R.Yaw, R.Roll);
	}
	else if (keyTypeClass == UBlackboardKeyType_Object::StaticClass())
	{
		const UObject* Obj = bbCmp->GetValueAsObject(keyName);
		outValueStr = Obj ? Obj->GetName() : TEXT("null");
	}
	else if (keyTypeClass == UBlackboardKeyType_Class::StaticClass())
	{
		const UClass* Cls = bbCmp->GetValueAsClass(keyName);
		outValueStr = Cls ? Cls->GetName() : TEXT("null");
	}
	else if (keyTypeClass == UBlackboardKeyType_Enum::StaticClass())
	{
		// Blueprint enum — UBlackboardKeyType_Enum holds a UEnum* we can reflect on
		const UBlackboardKeyType_Enum* enumKeyType = Cast<UBlackboardKeyType_Enum>(bbEntry.KeyType);

		const uint8 rawValue = bbCmp->GetValueAsEnum(keyName);

		if (enumKeyType && enumKeyType->EnumType)
		{
			// GetDisplayNameTextByValue gives the clean display name (respects UMETA DisplayName)
			outValueStr = FString::Printf(
				TEXT("%s (%d)"),
				*enumKeyType->EnumType->GetDisplayNameTextByValue((int64)rawValue).ToString(),
				rawValue);
		}
		else
		{
			outValueStr = FString::FromInt(rawValue);
		}
	}
	else if (keyTypeClass == UBlackboardKeyType_NativeEnum::StaticClass())
	{
		// C++ native enum — UBlackboardKeyType_NativeEnum holds EnumType UEnum*
		const UBlackboardKeyType_NativeEnum* nativeEnumKeyType = Cast<UBlackboardKeyType_NativeEnum>(bbEntry.KeyType);
		const uint8 rawValue = bbCmp->GetValueAsEnum(keyName);

		if (nativeEnumKeyType && nativeEnumKeyType->EnumType)
		{
			outValueStr = FString::Printf(
				TEXT("%s (%d)"),
				*nativeEnumKeyType->EnumType->GetDisplayNameTextByValue((int64)rawValue).ToString(),
				rawValue);
		}
		else
		{
			outValueStr = FString::FromInt(rawValue);
		}
	}
	else
	{
		outValueStr = TEXT("(unsupported)");
	}

	return true;
}
