#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerPresentationBootstrapCommandlet.generated.h"

/** Creates the project-owned Q01 presentation data and component adapters. */
UCLASS()
class TAMEREDITOR_API UTamerPresentationBootstrapCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerPresentationBootstrapCommandlet();
    virtual int32 Main(const FString& Params) override;
};
