#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerSlimePreviewBootstrapCommandlet.generated.h"

/** Imports the no-rig Tripo slime and creates a compiled Blueprint plus a playable verification map. */
UCLASS()
class TAMEREDITOR_API UTamerSlimePreviewBootstrapCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerSlimePreviewBootstrapCommandlet();
    virtual int32 Main(const FString& Params) override;
};