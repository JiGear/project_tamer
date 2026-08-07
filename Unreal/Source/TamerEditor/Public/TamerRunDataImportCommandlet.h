#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerRunDataImportCommandlet.generated.h"

UCLASS()
class TAMEREDITOR_API UTamerRunDataImportCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerRunDataImportCommandlet();
    virtual int32 Main(const FString& Params) override;
};
