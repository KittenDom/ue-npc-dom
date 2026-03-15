// Copyright @subajat1 2026.


#include "TC_KingdomAdminSystem.h"

#include "TC_KingdomPeopleInterface.h"

void UTC_KingdomAdminSystem::RegisterPeople(APawn* people)
{
	peopleList.Add(people);
}

void UTC_KingdomAdminSystem::DeregisterPeople(APawn* people)
{
	if (!people)
	{
		return;
	}
	peopleList.Remove(people);
}

APawn* UTC_KingdomAdminSystem::GetRandomIdlePeople()
{
	if (peopleList.Num() == 0)
	{
		return nullptr;
	}

	for (const TWeakObjectPtr<APawn> people : peopleList)
	{
		if (people->HasAnyFlags(RF_BeginDestroyed))
		{
			continue;
		}
		if (!people.Get()->Implements<UTC_KingdomPeopleInterface>())
		{
			continue;
		}

		const ITC_KingdomPeopleInterface* peopleInt = Cast<ITC_KingdomPeopleInterface>(people.Get());
		if (peopleInt->IsIdle())
		{
			return people.Get();
		}
	}

	return nullptr;
}
