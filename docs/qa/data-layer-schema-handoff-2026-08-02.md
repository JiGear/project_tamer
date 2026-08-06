# 데이터 레이어 복귀 후 첫 작업 — `E_NodeType.Start`

## 경로

- Unreal Content Browser: `/Game/Tamer/Data/Enums/E_NodeType`
- Repository: `C:/Users/user/orca/workspaces/project_tamer/bannerfish/Unreal/Content/Tamer/Data/Enums/E_NodeType.uasset`

## 작업 과정

1. Content Browser에서 `E_NodeType`을 더블클릭해 엽니다.
2. 상단의 `Add Enumerator`를 한 번 누릅니다.
3. 새 항목의 `Display Name`에 정확히 `Start`를 입력합니다.
4. 기존 `Battle`, `Elite`, `Event`, `Rest`, `Augment`, `Boss` 항목은
   이름을 바꾸거나 삭제하지 않습니다.
5. `Save`를 누르고 창을 닫습니다.
6. 다시 `E_NodeType`을 열어 `Start`가 저장되어 있는지 확인합니다.

## 방금 만든 내용

`Start`는 안전한 로비가 아니라 매 런에서 처음 진입하는 전투 노드입니다.
`DT_Zone`의 `ZONE_01`이 이 값을 사용하며 MonsterSet을 유지합니다.

## 주의점

- `Start`를 `Battle`로 대체하지 않습니다.
- 이 확인 전에는 최신 `DT_Zone.csv`를 Unreal에 import하지 않습니다.
- 다음 Enum/Struct 묶음은 이 화면 확인 후 별도 작업 과정으로 진행합니다.

## 완료 화면

`E_NodeType` 열거형 목록에 아래 7개 값이 모두 보이는 화면을 캡처합니다.

`Start / Battle / Elite / Event / Rest / Augment / Boss`
