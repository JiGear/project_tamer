#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerCommandSchemaAuditCommandlet.generated.h"

UCLASS()
class TAMEREDITOR_API UTamerCommandSchemaAuditCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerCommandSchemaAuditCommandlet();
    virtual int32 Main(const FString& Params) override;
};
