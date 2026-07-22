# Spec — M5 폴리시 (프로토 발표 가능 수준) (DRAFT / 검토용)

> 목표 품질: **프로토 발표 가능** — placeholder 티가 좀 나도 OK, 핵심 피드백만
> 확실히. 포트폴리오 연출은 슬라이스 완성 후 별도.
>
> 진행 원칙: 폴리시는 **개발 중 각 시스템에 placeholder 를 심어두고(M1~M4),
> 여기서 한 번 통합 마감**. 코드 훅은 Codex, 실제 에셋·튜닝은 사람.

**DoD**: 히트 피드백(VFX+사운드+히트스톱)·체력바·패배/승리 화면·기본 BGM 이
붙어 "돌아가는 게임"으로 보인다. 컴파일 0 에러.

---

## Feature 1 — 전투 피드백 (최우선)

### [C++] M5-C1 · Gameplay Cue / 데미지 넘버 훅
```
- A lightweight "combat cue" path: on hit, fire an event the presentation layer
  hooks (spawn hit VFX at impact, play hit sound, material hit-flash on target).
  If GAS is in by now, use GameplayCues (course §4); else a UCombatFeedback
  static/BFL that BP/editor assets plug into.
- Damage number: broadcast OnDamaged(float, FVector loc); a widget component
  spawns floating numbers. C++ broadcasts; the widget itself is editor.
- Material hit-flash: set a scalar/param on the mesh's dynamic material instance
  for ~0.1s on hit (C++ toggles; the material is authored in editor).
```
### [EDITOR] M5-H1 · 히트 VFX/사운드/플래시 에셋
- **무엇**: 실제 임팩트 Niagara·타격음·히트 플래시 머티리얼 연결.
- **방법**:
  1. Paragon/Starter 임팩트 Niagara → 각 유닛 HitVFX 슬롯.
  2. 타격/피격 사운드 → HitSound 슬롯.
  3. 메시 머티리얼에 **히트 플래시 파라미터**(예 Emissive Boost) 추가 →
     C++가 0.1s 켜게. (머티리얼 그래프는 에디터.)
- **[사람·PIE] ★** M1에서 잡은 히트스톱/넉백/셰이크를 **VFX·사운드와 합쳐 최종
  튜닝**. "짧고 묵직"이 목표.

## Feature 2 — 죽음/부활/보스 등장 연출

### [C++] M5-C2 · 상태 연출 훅
```
- Death: on OnDeath, trigger a dissolve timeline param on the material + spawn a
  death Niagara (course §4 dissolve/Niagara). C++ starts it; assets editor-side.
- Revive (pets, M3): spawn a revive VFX at respawn; brief material fade-in.
- Boss appear: on boss spawn, play an appear montage + camera focus (optional).
```
### [EDITOR] M5-H2 · 디졸브 머티리얼 + Niagara
- **방법**: 유닛 머티리얼에 **Dissolve**(노이즈 마스크 + Opacity/월드포지션) 노드
  추가, 죽음 시 C++가 0→1 구동. 디졸브 Niagara(강의 §4)·부활 이펙트 배치.
- **[사람·PIE]** 죽음/부활/보스 등장이 눈에 확 들어오는지(프로토 수준이면 충분).

## Feature 3 — 사운드

### [EDITOR] M5-H3 · SFX + 보스 BGM
- **무엇**: 공격/피격/사망 SFX, 보스전 BGM.
- **방법**: 임시 사운드 에셋을 각 몽타주 노티파이/이벤트에 연결. 보스 등장 시
  BGM 전환(GameMode/보스 이벤트에서 재생). (대부분 에디터 작업.)
- **비고**: 비침습 실행 규칙 — 개발 중 QA 실행은 음소거/off-screen(AGENTS.md).

## Feature 4 — UI 통합 마감

### [C++] M5-C3 · UI 값 브로드캐스트
```
- Ensure HealthComponent/WaveManager/CommandComponent broadcast change events
  (OnHealthChanged, OnWaveChanged, OnCommandChanged); UI binds to them (course
  §4 "value change broadcast").
```
### [EDITOR] M5-H4 · 위젯 레이아웃 정리
- **무엇**: 이미 만든 위젯들(체력바·명령바·보스바·웨이브·패배/승리)을 배치·마감.
- **방법**: 트레이너 오버레이(HP·명령 상태), 유닛 머리 위 체력바(적/보스),
  화면 상단 웨이브/보스바. 색·앵커 정리. 패배/승리 화면 페이드.
- **[사람·PIE]** HUD가 정보 전달되고 안 겹치는지.

## Feature 5 — 카메라 마감

### [EDITOR] M5-H5 · 히트 셰이크 / 락온 카메라
- **방법**: `CS_Hit` 강도·지속 최종값, 락온 시 카메라 보간·거리 미세조정
  (M1 변수 재튜닝). 보스 등장 시 살짝 줌아웃(선택).
- **[사람·PIE]** 셰이크가 과하지 않고 타격감을 살리는지.

## Feature 6 — 게임 플로우 (최소)

### [C++] M5-C4 · 스테이지 흐름 마감
```
- EndRun(win/lose) → show victory/defeat → restart button reloads L_Arena
  (course §11 open level / input mode). Minimal; no main menu required for the
  prototype-presentable bar.
```
### [EDITOR] M5-H6 · 재시작/최소 흐름
- **방법**: 패배/승리 화면의 **재시작 버튼** → 레벨 리로드. 마우스 커서/Input Mode
  전환(강의 §11). 메인메뉴·옵션·세이브는 **연기(프로토 범위 밖)**.

---

## M5 완료 체크리스트 (프로토 발표 게이트)
- [ ] 컴파일 0 에러.
- [ ] [사람·PIE] 히트 시 VFX+사운드+히트스톱이 함께 터짐.
- [ ] [사람·PIE] 죽음/부활/보스 등장 연출 보임.
- [ ] [사람·PIE] HUD(체력·명령·보스·웨이브) + 패배/승리 + 재시작 동작.
- [ ] [사람·PIE] 한 판을 처음~끝(승/패)까지 발표 가능한 모양새로 완주.

## 프로토 범위에서 연기(포폴 패스로)
정교한 디졸브·전용 이펙트·전용 BGM·메인메뉴/옵션/세이브·정밀 밸런싱·추가
몬스터 다양화. → 슬라이스 완성 후 별도 기간.

## Codex 주문 순서(M5)
C1(전투 큐/데미지넘버) → C3(UI 브로드캐스트) → C2(상태 연출 훅) → C4(흐름).
나머지는 대부분 사람 에셋·튜닝. codex-on-Windows 쓰기버그 대응 클로즈 포함.
