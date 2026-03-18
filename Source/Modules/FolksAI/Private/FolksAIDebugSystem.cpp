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

FString UFolksAIDebugSystem::GetAllActiveBlackboardData(FFolksAIDebugFilter Filter)
{
	UE_LOG(LogFolksAI, Warning, TEXT("=== %hs called. this=%p LiveInstance=%p GameInstance=%p"), __FUNCTION__, this, liveInstance, GetGameInstance());

	// Remote Control calls the CDO — GetGameInstance() is null on CDO -> Redirect to the live instance which has a real world
	if (!GetGameInstance())
	{
		UE_LOG(LogFolksAI, Warning, TEXT("=== %hs: CDO path hit. LiveInstance=%p"), __FUNCTION__, liveInstance);
		if (liveInstance)
		{
			UE_LOG(LogFolksAI, Warning, TEXT("=== %hs: Redirecting to LiveInstance=%p"), __FUNCTION__, liveInstance);
			return liveInstance->GetAllActiveBlackboardData(Filter);
		}
		return TEXT("{\"error\": \"Live instance not ready\"}");
	}

	UWorld* world = GetWorld();
	UE_LOG(LogFolksAI, Warning, TEXT("=== Live instance path. World=%p"), world);
	if (!world)
	{
		return TEXT("{\"error\": \"No world\"}");
	}

	TSharedPtr<FJsonObject> RootObj = MakeShared<FJsonObject>();
	TArray<TSharedPtr<FJsonValue>> NPCArray;

	// Iterate pawns — more reliable than AIController iteration
	TArray<AActor*> Pawns;
	UGameplayStatics::GetAllActorsOfClass(world, APawn::StaticClass(), Pawns);

	for (AActor* Actor : Pawns)
	{
		APawn* Pawn = Cast<APawn>(Actor);
		if (!Pawn)
			continue;

		AAIController* AIC = Cast<AAIController>(Pawn->GetController());
		if (!AIC)
			continue;

		// --- NPC name filter (pawn name OR controller name) ---
		if (!Filter.NPCNameSubstring.IsEmpty())
		{
			const bool bPawnMatch = Pawn->GetName().Contains(
				Filter.NPCNameSubstring, ESearchCase::IgnoreCase);
			const bool bControllerMatch = AIC->GetName().Contains(
				Filter.NPCNameSubstring, ESearchCase::IgnoreCase);
			if (!bPawnMatch && !bControllerMatch)
				continue;
		}

		// --- NPC tag filter ---
		if (!Filter.NPCTag.IsEmpty())
		{
			const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(FName(*Filter.NPCTag), false);
			if (Tag.IsValid())
			{
				IGameplayTagAssetInterface* TagInterface = Cast<IGameplayTagAssetInterface>(Pawn);
				if (!TagInterface || !TagInterface->HasMatchingGameplayTag(Tag))
				{
					continue;
				}
			}
		}

		UBlackboardComponent* BB = AIC->GetBlackboardComponent();
		if (!BB)
			continue;

		const UBlackboardData* BBAsset = BB->GetBlackboardAsset();
		if (!BBAsset)
			continue;

		// --- Build per-NPC object ---
		TSharedPtr<FJsonObject> NPCObj = MakeShared<FJsonObject>();
		NPCObj->SetStringField(TEXT("NPC"), Pawn->GetName());
		NPCObj->SetStringField(TEXT("Controller"), AIC->GetName());
		NPCObj->SetStringField(TEXT("BBAsset"), BBAsset->GetName());

		TArray<TSharedPtr<FJsonValue>> KeyArray;

		// Walk the full key list including parent BB assets
		const UBlackboardData* CurrentBBAsset = BBAsset;
		while (CurrentBBAsset)
		{
			for (const FBlackboardEntry& Entry : CurrentBBAsset->Keys)
			{
				FString TypeStr, ValueStr, GroupStr;
				if (!ResolveKeyValue(BB, Entry, Filter, TypeStr, ValueStr, GroupStr))
					continue;

				TSharedPtr<FJsonObject> KeyObj = MakeShared<FJsonObject>();
				KeyObj->SetStringField(TEXT("key"), Entry.EntryName.ToString());
				KeyObj->SetStringField(TEXT("type"), TypeStr);
				KeyObj->SetStringField(TEXT("value"), ValueStr);
				if (!GroupStr.IsEmpty())
					KeyObj->SetStringField(TEXT("group"), GroupStr);

				KeyArray.Add(MakeShared<FJsonValueObject>(KeyObj));
			}
			// Walk up parent blackboard asset chain
			CurrentBBAsset = CurrentBBAsset->Parent;
		}

		NPCObj->SetArrayField(TEXT("Blackboard"), KeyArray);
		NPCArray.Add(MakeShared<FJsonValueObject>(NPCObj));
	}

	RootObj->SetArrayField(TEXT("NPCs"), NPCArray);

	// Echo back the active filters for traceability
	TSharedPtr<FJsonObject> FilterObj = MakeShared<FJsonObject>();
	FilterObj->SetStringField(TEXT("NPCNameSubstring"), Filter.NPCNameSubstring);
	FilterObj->SetStringField(TEXT("NPCTag"), Filter.NPCTag);
	FilterObj->SetStringField(TEXT("KeyNameSubstring"), Filter.KeyNameSubstring);
	FilterObj->SetStringField(TEXT("KeyDataType"), Filter.KeyDataType);
	FilterObj->SetStringField(TEXT("KeyGroup"), Filter.KeyGroup);
	RootObj->SetObjectField(TEXT("ActiveFilters"), FilterObj);

	FString Output;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
	FJsonSerializer::Serialize(RootObj.ToSharedRef(), Writer);
	return Output;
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
	// --- Group ---
	// FBlackboardEntry stores the category in EntryCategory (an FName)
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
		const UBlackboardKeyType_Enum* EnumKeyType = Cast<UBlackboardKeyType_Enum>(bbEntry.KeyType);

		const uint8 RawValue = bbCmp->GetValueAsEnum(keyName);

		if (EnumKeyType && EnumKeyType->EnumType)
		{
			// GetDisplayNameTextByValue gives the clean display name (respects UMETA DisplayName)
			outValueStr = FString::Printf(
				TEXT("%s (%d)"),
				*EnumKeyType->EnumType->GetDisplayNameTextByValue((int64)RawValue).ToString(),
				RawValue);
		}
		else
		{
			outValueStr = FString::FromInt(RawValue);
		}
	}
	else if (keyTypeClass == UBlackboardKeyType_NativeEnum::StaticClass())
	{
		// C++ native enum — UBlackboardKeyType_NativeEnum holds EnumType UEnum*
		const UBlackboardKeyType_NativeEnum* NativeEnumKeyType = Cast<UBlackboardKeyType_NativeEnum>(bbEntry.KeyType);
		const uint8 RawValue = bbCmp->GetValueAsEnum(keyName);

		if (NativeEnumKeyType && NativeEnumKeyType->EnumType)
		{
			outValueStr = FString::Printf(
				TEXT("%s (%d)"),
				*NativeEnumKeyType->EnumType->GetDisplayNameTextByValue((int64)RawValue).ToString(),
				RawValue);
		}
		else
		{
			outValueStr = FString::FromInt(RawValue);
		}
	}
	else
	{
		outValueStr = TEXT("(unsupported)");
	}

	return true;
}
