#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerRunPrototypeAuditCommandlet.generated.h"

UCLASS()
class TAMEREDITOR_API UTamerRunPrototypeAuditCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerRunPrototypeAuditCommandlet();
    virtual int32 Main(const FString& Params) override;
};
