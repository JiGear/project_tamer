#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "TamerPresentationStyle.h"
#include "TamerRunSubsystem.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FTamerPresentationAssetWiringTest,
    "Tamer.Presentation.AssetWiring",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTamerPresentationAssetWiringTest::RunTest(const FString& Parameters)
{
    const FSoftObjectPath& StylePath = UTamerRunSubsystem::GetDefaultPresentationStylePath();
    TestTrue(TEXT("Default presentation style reference is configured"), StylePath.IsValid());

    const UTamerPresentationStyle* Style = Cast<UTamerPresentationStyle>(StylePath.TryLoad());
    TestNotNull(TEXT("Configured presentation style loads under NullRHI"), Style);
    if (Style)
    {
        TestNotNull(TEXT("Panel brush resource is wired"), Style->PanelBrush.GetResourceObject());
        TestNotNull(TEXT("Reachable-node brush resource is wired"), Style->ReachableNodeBrush.GetResourceObject());
        TestNotNull(TEXT("Confirm sound resource is wired"), Style->ConfirmSound.GetResourceObject());
    }

    return !HasAnyErrors();
}

#endif // WITH_DEV_AUTOMATION_TESTS

