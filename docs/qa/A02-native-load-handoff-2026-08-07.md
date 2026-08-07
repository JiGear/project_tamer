# A02 — `TamerRuntime` 모듈 로드 확인 (Owner 검증 크기 1개)

D-0012 형식. 이 문서는 module load/native node 노출 확인 한 단계만 다룬다.
Blueprint 배선과 PIE는 이 확인이 끝난 뒤 별도 문서로 안내한다.

## 경로

- Unreal 프로젝트: `C:\develop\project_tamer\Unreal\Unreal.uproject`
- 확인 대상: `TamerRuntime` 모듈, 그 안의 함수 7개 — `BlueprintCallable`
  6개(`Play Command`, `Play Skill 1`, `Play Skill 2`, `Play Hit`,
  `Play Death`, `Ensure Animation Driver`)와 `BlueprintPure` 1개
  (`Is Defeated`)
- 검사에 사용할 Blueprint: `/Game/Tamer/AI/Characters/BP_Trainer`
  (repo 경로 `Unreal/Content/Tamer/AI/Characters/BP_Trainer.uasset`)
- 로그: `Unreal/Saved/Logs/Unreal.log`

## 작업 과정

1. `C:\develop\project_tamer\Unreal\Unreal.uproject`를 더블클릭해 Unreal
   Editor를 엽니다.
2. 만약 "Missing TamerRuntime Modules" 또는 모듈을 다시 빌드하겠냐는 팝업이
   뜨면, `Yes`/`No`를 누르지 말고 팝업 문구를 그대로 캡처한 뒤 다음 단계로
   진행하지 않습니다.
3. 에디터가 완전히 로드된 뒤 상단 메뉴에서 `Window → Developer Tools →
   Output Log`를 엽니다. 이미 열려 있으면 이 단계는 건너뜁니다.
4. Output Log 상단의 Search Log 입력란에 `TamerRuntime`을 입력합니다.
5. 필터링된 결과에서 `TamerRuntime` 모듈이 에러 없이 로드됐다는 라인이
   있는지 확인합니다.
6. Content Browser에서 `/Game/Tamer/AI/Characters/BP_Trainer`를 더블클릭해
   엽니다.
7. Blueprint 그래프의 빈 공간에서 마우스 오른쪽 버튼을 눌러 컨텍스트 메뉴를
   엽니다.
8. 컨텍스트 메뉴의 검색창에 `Play Command`를 입력합니다.
9. `Tamer|Animation` 카테고리 아래 `Play Command` 노드가 검색 결과에
   보이는지 확인합니다.
10. 같은 방식으로 검색창 내용을 지우고 `Play Skill 1`, `Play Skill 2`,
    `Play Hit`, `Play Death`, `Is Defeated`, `Ensure Animation Driver`를
    각각 입력해 모두 검색 결과에 나타나는지 하나씩 확인합니다.
11. 마지막 검색 뒤 `Esc`를 눌러 컨텍스트 메뉴를 닫습니다. 어떤 노드도 그래프에
    배치하지 않습니다.
12. `BP_Trainer` 창을 `Compile`이나 `Save`를 누르지 않고 닫습니다.

## 방금 만든 내용

`TamerRuntime` C++ 모듈이 Unreal Editor 세션 안에서 실제로 로드되고, 그 안의
함수 7개(`BlueprintCallable` 6개와 `BlueprintPure` 1개인 `Is Defeated`)가
Blueprint 그래프의 노드 검색 결과에 노출되는지만 확인했습니다. `BP_Trainer`를
포함해 어떤 Blueprint도 편집·컴파일·저장하지 않았고, 어떤 노드도 그래프에
배치하지 않았습니다.

## 주의점

- 2단계에서 모듈 리빌드 팝업이 뜨면 module load가 실패한 것입니다. 팝업
  문구를 그대로 캡처해 알려주시고, 그 이후 단계는 진행하지 않습니다.
- 10단계의 7개 노드 중 하나라도 검색 결과에 없으면, 있는 노드와 없는 노드
  이름을 그대로 알려주세요. 7개가 모두 확인되어야 다음 단계(Blueprint
  배선)로 넘어갑니다.
- 이 확인 단계에서는 `BP_Trainer`나 다른 Blueprint를 저장하지 않습니다.
  실수로 `Compile`이나 `Save`를 눌렀다면 문제는 아니지만 알려주세요 — 기록이
  필요합니다.
- 이 문서는 module load 확인까지만 다룬다. 이어지는 Blueprint 배선, Editor
  preview, PIE는 이 확인이 통과한 뒤 별도 검증 크기로 안내한다.

## 완료 화면

다음 두 화면을 캡처해 주세요.

1. Output Log에서 `TamerRuntime` 검색 결과 화면 (에러 문구 없이 모듈이
   로드된 상태가 보이는 화면).
2. `BP_Trainer` 그래프의 컨텍스트 메뉴에서 `Tamer|Animation` 카테고리와
   `Play Command` 노드가 보이는 화면.
