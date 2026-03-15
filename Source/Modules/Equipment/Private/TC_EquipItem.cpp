// Copyright @subajat1 2026.


#include "TC_EquipItem.h"


ATC_EquipItem::ATC_EquipItem()
{
	PrimaryActorTick.bCanEverTick = false;

	itemMesh = CreateDefaultSubobject<UStaticMeshComponent>("ItemMesh");
	SetRootComponent(itemMesh);
}

void ATC_EquipItem::BeginPlay()
{
	Super::BeginPlay();
}
