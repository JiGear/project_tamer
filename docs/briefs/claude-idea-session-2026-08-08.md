# Claude Idea Session Brief — 2026-08-08

## 회의 목적

이 회의는 구현 회의가 아니라 Tamer의 다음 플레이 경험을 구체화하는 아이디어
회의다. 코드, Blueprint, Unreal asset, schema, roadmap 상태를 수정하지 않는다.
회의 결과는 확정 결정이 아니라 `제안 후보`로만 가져오며, 본 컴퓨터의 main에서
검토한 뒤 채택 여부를 결정한다.

## 현재 프로젝트 위치

- 기준 커서: Day 13, 2026-08-06 기록.
- M0–M4: 완료.
- M5: 핵심 플레이 흐름과 파티 명령 기준선은 PIE 통과. 일부 표현·튜닝 잔여.
- C05: 현재 본선. canonical command Enums와 `S_TamerCommandEvent`가 다음 단계.
- A02: Trainer 애니메이션 통합이 별도 작업으로 이미 진행 중이다.
- R1: run loop/capture 설계 문서는 준비됐지만, Unreal Enum/Struct 사람 작업 전에는
  제품 구현을 시작하지 않는다.
- TD-007은 2026-08-07 18:00 KST에 만료되므로, 내일 회의에서는 R1을 C05보다 먼저
  구현할 수 있다고 가정하지 않는다.

## 이번 회의에서 다루지 않을 것

- A02 retarget, AnimBlueprint, C++ animation driver의 구현 방법
- C05 canonical event의 확정 필드 변경
- 기존 Q/E/R, party selection, Blackboard 계약 재설계
- Unreal asset 제작, 코드 작성, 수치 밸런스 확정
- 이미 폐기된 soothe gauge 또는 별도 정화 미니게임의 부활
- 원격 push, branch 정리, 일정 확정

## 고정된 설계 경계

1. 주인공은 비비이며, 세계관의 중심 정서는 욕망으로 변이한 마물을 단순히
   처벌하기보다 이해하고 회복시키는 연민의 톤이다.
2. 포획은 `전투 중 mark → 처치 후 후보 roll → 후보 선택` 구조다. soothe gauge는
   사용하지 않는다.
3. 맵의 node element는 항상 보인다. 정찰/reveal 시스템은 없다.
4. Episode 1은 Grass/Toto이며, 3-depth playable branch 뒤 Toto boss로 간다.
5. run state는 명시적으로 저장하며, 파티 순서·MonsterId·Level·XP·HP·Down 상태가
   zone 사이에 유지된다.
6. 파티 cost capacity는 기본 3에서 meta upgrade로 최대 9까지 증가한다.
7. 첫 R1 구현 cycle의 capture는 TD-008에 따라 fixed candidate 1개, 100% 성공
   stub이다. 아래 회의는 그 이후의 최종 경험을 다룬다.

## 추천 회의 파트 — 우선순위 순

### 1. Episode 1의 한 판 감정 곡선

가장 먼저 정할 부분이다. Base 출발부터 Toto 결말까지 플레이어가 어떤 감정을
순서대로 느껴야 하는지 6–8개의 beat로 만든다.

Claude에게 요청할 것:

- `준비 → 첫 전투 → 첫 포획 → 위험한 분기 → 회복/강화 → Toto 예고 → Boss →
  처치/정화 결과`의 감정 곡선 3안
- 각 안에서 플레이어가 처음으로 “이 게임만의 재미”를 느끼는 정확한 순간
- 3-depth demo에서도 선택이 얕아 보이지 않게 만드는 최소 장치
- 실패 또는 후퇴가 시간 낭비가 아니라 다음 run의 기대가 되는 이유

### 2. 포획의 선택 재미와 실패 감정

확률표를 다시 계산하는 회의가 아니라, 후보가 떴을 때 무엇을 고민하게 만들지
정한다.

Claude에게 요청할 것:

- 후보 최대 3개일 때의 카드 정보 우선순위
- `희귀도`, `현재 조합`, `cost`, `Toto 공략용 element`, `미래 진화` 사이의
  선택 갈등을 만드는 방법
- 빈 roll이 Essence로 바뀔 때의 납득 가능한 표현
- over-capacity 상황에서 `포기`, `즉시 swap`, `보류` 중 demo에 가장 좋은 UX
- mark 사용이 단순 확률 증가가 아니라 전투 중 의사결정으로 느껴지는 연출

### 3. 경로 선택의 성격 구분

초기 구현에서는 Event를 생성하지 않고 Rest/Augment가 stub이어도, 최종 목표에서
각 node가 서로 다른 질문을 던지게 해야 한다.

Claude에게 요청할 것:

- Battle, Elite, Rest, Augment가 각각 플레이어에게 던지는 한 문장짜리 질문
- Fire/Water off-element route가 Toto counter 공급처로 자연스럽게 읽히는 방법
- 안전한 길과 위험한 길의 보상이 단순 수치 차이로 끝나지 않는 구조 3안
- Event를 나중에 추가할 경우 기존 3-depth 구조를 흐리지 않는 역할
- node 선택 전 보여줄 정보와 일부러 숨길 정보의 최소 구분

### 4. Base와 meta progression의 동기

기능 목록보다 “다음 원정을 왜 다시 시작하는가”를 정한다.

Claude에게 요청할 것:

- Essence 사용처 중 demo에서 가장 강한 두 가지 목표
- cost capacity 3→9가 단순 슬롯 증가가 아니라 team-building 변화로 느껴지는 단계
- starter roster 확장이 플레이 스타일 선택으로 이어지는 방식
- retreat와 clear가 각각 만족스러운 보상을 갖는 구조
- Gold(run)와 Essence(meta)를 플레이어가 혼동하지 않는 명칭·표현 제안

### 5. Toto와 Episode 1의 짧은 서사

긴 대본보다 구현 가능한 최소 문장과 상황을 만든다.

Claude에게 요청할 것:

- 프롤로그 3 beat, Mountain 진입 1 beat, Toto 전투 전 1 beat
- Toto를 “잡아야 할 보스”가 아니라 “이해할 수 있는 존재”로 보이게 하는 단서 3개
- 처치와 정화 결과가 선악 버튼처럼 보이지 않도록 만드는 결과 문구
- 다음 Episode를 기대하게 만드는 실험 로그 hook 3안
- placeholder portrait와 text panel만으로 전달 가능한 분량 제한

## 시간이 남으면 다룰 보조 주제

- `Desire Augment` 6종이 단순 perk가 아니라 욕망의 대가처럼 느껴지는 문구
- evolution 분기에서 능력치보다 역할/시너지 정체성이 바뀌는 선택
- portfolio 영상 30–45초 안에 반드시 보여줘야 할 5개 장면
- M5의 남은 polish 중 R1 demo 인상을 가장 크게 올릴 한 가지

## Claude가 반환할 형식

각 주제마다 아래 형식을 지킨다.

1. 현재 문제를 한 문장으로 요약
2. 서로 실제로 다른 선택지 3개
3. 각 선택지의 장점, 위험, 구현 부담
4. 추천안 1개와 추천 이유
5. 기존 D-0022/D-0023/D-0026 또는 R1–R3 spec과 충돌하는 부분
6. owner가 나중에 확정해야 할 질문만 별도 목록

마지막에는 다음 세 묶음으로 압축한다.

- `지금 채택해도 구현 계약을 흔들지 않는 아이디어`
- `R1 이후까지 보류할 아이디어`
- `기존 결정과 충돌하여 채택하면 안 되는 아이디어`

## Claude에게 그대로 전달할 시작 프롬프트

> 이 문서를 프로젝트 메모리로 사용해 Tamer의 다음 아이디어 회의를 진행해줘.
> 구현하거나 파일을 수정하지 말고, 확정된 schema와 현재 C05/A02 작업을
> 재설계하지 마. 먼저 Episode 1의 한 판 감정 곡선부터 시작하고, 내 답을 들은 뒤
> 포획 선택, 경로 선택, Base meta, Toto 서사 순서로 진행해줘. 한 번에 질문은
> 최대 3개만 하고, 매 파트 끝에 합의안·보류안·충돌안을 짧게 정리해줘. 마지막에는
> main에서 검토할 수 있는 제안서 형태로 반환해줘.

## 본 컴퓨터로 가져올 결과물

- 회의 요약 1페이지
- 추천안과 대안의 비교표
- 새로 제안된 결정 후보 목록
- 기존 spec과 충돌하는 항목 목록
- 구현 순서를 바꾸지 않고 추가 가능한 문구/UI/연출 아이디어 목록

회의 결과를 곧바로 `DECISIONS.md`에 확정 기록하지 않는다. main에서 현재 asset,
plan, directive 상태와 다시 대조한 뒤 owner가 채택한 항목만 기록한다.
