#include "TamerMonsterIdentityWorldSubsystem.h"

#include "EngineUtils.h"
#include "TamerMonsterIdentityComponent.h"

bool UTamerMonsterIdentityWorldSubsystem::DoesSupportWorldType(EWorldType::Type WorldType) const
{
    return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UTamerMonsterIdentityWorldSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    if (UWorld* World = GetWorld())
    {
        ActorSpawnedHandle = World->AddOnActorSpawnedHandler(
            FOnActorSpawned::FDelegate::CreateUObject(
                this,
                &UTamerMonsterIdentityWorldSubsystem::HandleActorSpawned));
    }
}

void UTamerMonsterIdentityWorldSubsystem::Deinitialize()
{
    if (UWorld* World = GetWorld(); World && ActorSpawnedHandle.IsValid())
    {
        World->RemoveOnActorSpawnedHandler(ActorSpawnedHandle);
    }
    ActorSpawnedHandle.Reset();
    Super::Deinitialize();
}

void UTamerMonsterIdentityWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
    Super::OnWorldBeginPlay(InWorld);
    for (TActorIterator<AActor> It(&InWorld); It; ++It)
    {
        AttachIdentityIfEnemy(*It);
    }
}

void UTamerMonsterIdentityWorldSubsystem::HandleActorSpawned(AActor* Actor)
{
    AttachIdentityIfEnemy(Actor);
}

void UTamerMonsterIdentityWorldSubsystem::AttachIdentityIfEnemy(AActor* Actor) const
{
    if (!IsValid(Actor)
        || Actor->FindComponentByClass<UTamerMonsterIdentityComponent>())
    {
        return;
    }

    const FString ClassPath = Actor->GetClass()->GetPathName();
    if (!ClassPath.Contains(TEXT("/Game/Tamer/Enemies/Characters/BP_Enemy")))
    {
        return;
    }

    UTamerMonsterIdentityComponent* Identity = NewObject<UTamerMonsterIdentityComponent>(
        Actor,
        UTamerMonsterIdentityComponent::StaticClass(),
        TEXT("TamerMonsterIdentity"));
    Actor->AddInstanceComponent(Identity);
    Identity->RegisterComponent();
}
