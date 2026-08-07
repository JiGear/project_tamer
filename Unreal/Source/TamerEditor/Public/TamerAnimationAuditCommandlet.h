#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerAnimationAuditCommandlet.generated.h"

UCLASS()
class TAMEREDITOR_API UTamerAnimationAuditCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerAnimationAuditCommandlet();
    virtual int32 Main(const FString& Params) override;
};
