# 외출 중 자동 진행 현황과 업무 분류 — 2026-08-02

## 현재 커서

- Day 11, M5 진행 중.
- 자동 작성 완료: 9칸 HUD, 5줄 페이지, 1~9 개별 선택, 0 전체 선택,
  Middle Mouse Lock-On, 선택 대상 Q/E/R 필터.
- 사람 QA 대기: `docs/qa/away-qa-2026-08-02.md`.
- 데이터 CSV v2 정적 검증: 통과.

## 외출 중 Codex가 수행 가능한 업무

1. 오더/스키마/결정/로드맵 불일치 정리와 정적 검증.
2. 데이터 임포트 순서·행 수·참조 키·실패 방지 게이트 준비.
3. R1 RunState/Map/Zone 명세의 Start·Augment·Relic·Weapon 계약 통합.
4. M5 QA 결과를 받는 즉시 상태 문서와 회귀 목록 반영.
5. 새 Enum/Struct가 저장된 뒤 MCP로 DataTable import, 행 검증,
   Smoke Blueprint 갱신 및 컴파일/저장.

## 현재 자동으로 진행할 수 없는 업무

- Blueprint User Defined Enum의 enumerator 추가.
- Blueprint User Defined Struct의 필드 생성/교체.
- 사람 눈과 조작이 필요한 PIE/game-feel QA.
- Notion 원문 조사: 현재 세션에 Notion search/fetch 도구가 연결되지 않음.

## 오너 작업 — 결정이 아니라 에디터 선행조건

- `E_NodeType`에 `Start` 추가.
- `E_Tier`, `E_Origin`, `E_Function` 생성·저장.
- 개정 `S_MonsterRow`, `S_SynergyRow`와 신규 Evolution/Relic/Weapon Struct
  생성·저장.
- 복귀 후 외출 QA 체크리스트 실행.
- 데이터 스키마 수동 작업은
  `docs/qa/data-layer-schema-handoff-2026-08-02.md`의 `E_NodeType.Start`
  한 묶음부터 확인한다.

## 오너 결론이 필요한 항목

1. **Notion 연결:** Notion 앱의 검색/가져오기 권한을 연결해야 원문과 저장소
   명세를 직접 교차검증할 수 있다. 게임 설계 결정은 아니며 도구 연결
   작업이다.

시작 무기 가격과 유물 수치는 D-0024로 해결되었다. 단검은 비용 0의 고정
시작 무기이고 새총은 임시 비용 150의 후속 해금이다. 유물 수치와 단위는
`docs/data/BALANCE_TEMP.md`에 모아 두며 정식 밸런스 패스에서 교체한다.

## 확정되어 더 이상 질문하지 않는 항목

- `Start`는 매 런 최초 진입 **전투** 노드이며 `ZONE_01`은 몬스터셋을
  유지한다(D-0023).
- 가격과 수치가 미확정이어도 명시적인 임시값으로 구현을 진행한다. 값은
  데이터에 집중시키고 정식 밸런스 패스에서 교체한다(D-0024).
- 파티 비용 용량은 기본 3, 메타 성장 후 하드캡 9다(D-0021).
- 몬스터 직접 선택은 1~9, 전체 선택은 0, Tab은 5줄 페이지 전환이다
  (D-0022).
