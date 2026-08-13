#if WITH_DEV_AUTOMATION_TESTS

#include "Misc/AutomationTest.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FTamerModuleLoadSmokeTest,
    "Tamer.Smoke.ModuleLoad",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FTamerModuleLoadSmokeTest::RunTest(const FString& Parameters)
{
    FModuleManager& ModuleManager = FModuleManager::Get();

    IModuleInterface* RuntimeModule = ModuleManager.LoadModulePtr<IModuleInterface>(TEXT("TamerRuntime"));
    IModuleInterface* EditorModule = ModuleManager.LoadModulePtr<IModuleInterface>(TEXT("TamerEditor"));

    TestNotNull(TEXT("TamerRuntime module is loadable"), RuntimeModule);
    TestNotNull(TEXT("TamerEditor module is loadable"), EditorModule);
    TestTrue(TEXT("TamerRuntime module reports loaded"), ModuleManager.IsModuleLoaded(TEXT("TamerRuntime")));
    TestTrue(TEXT("TamerEditor module reports loaded"), ModuleManager.IsModuleLoaded(TEXT("TamerEditor")));

    return !HasAnyErrors();
}

#endif // WITH_DEV_AUTOMATION_TESTS

