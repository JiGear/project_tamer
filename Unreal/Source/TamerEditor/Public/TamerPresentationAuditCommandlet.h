#pragma once

#include "Commandlets/Commandlet.h"
#include "TamerPresentationAuditCommandlet.generated.h"

/** Independently validates the Q01 presentation assets and additive Blueprint wiring. */
UCLASS()
class TAMEREDITOR_API UTamerPresentationAuditCommandlet final : public UCommandlet
{
    GENERATED_BODY()

public:
    UTamerPresentationAuditCommandlet();
    virtual int32 Main(const FString& Params) override;
};
