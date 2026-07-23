# 사용자 진행 런북 (한글 가이드)

> 당신(사람)이 직접 해야 하는 작업만 **순서대로** 모은 체크리스트입니다.
> 상세 설명(무엇/왜/키·클릭)은 각 항목의 스펙 문서를 참조하세요.
> `[C++]` 표시 작업은 **Codex가 담당** — 당신은 안 합니다.
>
> 실제 대화형 안내는 D-0012를 따릅니다. 에셋의 `/Game/...` 경로부터
> `출발 노드·핀 → 드래그 → 검색어 → 정확한 노드 타입 → 도착 핀`까지
> 설명하고, 한 번에 하나의 검증 가능한 작업만 진행합니다. 설명을 작업
> 사이에 끼우지 않고 `경로 → 작업 과정 → 방금 만든 내용 → 주의점 →
> 완료 화면` 순서로 제공합니다. 설명은 한국어로 쓰되 Unreal에서 검색하거나
> 확인할 Asset/Node/Pin/Details 명칭은 사용자 화면 그대로 영어를 사용합니다.

## 역할 요약
- **당신** = 언리얼 에디터 작업(프로젝트 생성, 에셋, BP/BT/BB, 튜닝) + 컴파일 확인.
- **Codex** = C++ 코드 작성 (제가 만든 주문서로 dispatch).
- **저(Claude)** = 기획/주문서/가이드 + 컴파일 게이트 실행.

---

## ⛳ Phase 0 — 지금 당장 (Codex 주문 전 필수)

이게 끝나야 첫 Codex 주문(order-M1)을 dispatch할 수 있습니다.
상세: [spec-M0-M1.md](spec-M0-M1.md) 의 M0 섹션.

- [ ] **0-1. UE C++ 프로젝트 생성** — 이름 `Tamer`, **위치 = 이 저장소 루트**
  (`C:\develop\project_Tamer\`) → 결과 `project_Tamer\Tamer\Tamer.uproject`.
  · **결정 필요**: 저는 프로젝트를 **repo 안 `Tamer/`** 에 두는 걸 전제로
    하네스를 맞췄습니다(Codex가 `Tamer/Source/`에 코드 작성). 다른 위치를
    원하면 지금 말씀하세요. (M0-H1)
- [ ] **0-2. 플러그인 켜기** — Gameplay Abilities, Motion Warping, Niagara 확인
  후 재시작. (M0-H2)
- [ ] **0-3. Paragon 더미 추가** — 트레이너용 휴먼 히어로 1 + `Paragon: Minions`
  + 대형 히어로(보스) 1 을 Fab에서 프로젝트에 Add. (M0-H3)
- [ ] **0-4. 테스트 아레나 맵** `L_Arena` + NavMeshBoundsVolume(`P`로 확인). (M0-H4)
- [ ] **0-5. GameMode 지정** — World Settings → GameMode Override. (Codex가
  GameMode C++를 만든 뒤 지정; 순서상 first-compile 이후) (M0-H5)
- [ ] **0-6. git 위생** — UE 표준 `.gitignore`(Binaries/Intermediate/Saved/
  DerivedDataCache 제외). **결정 필요**: Paragon 원본은 용량이 커서 git 제외
  권장(`Tamer/Content/Paragon*/`). 본인 에셋·BP/BT/BB만 커밋. (M0-H6)

> **Phase 0 완료 신호**: `project_Tamer\Tamer\Source\Tamer\` 폴더가 생기고
> 에디터가 컴파일 성공 → 저에게 "M0 완료"라고 알려주시면 **order-M1을
> Codex에 dispatch** 합니다.

---

## 🔧 Phase 1 — M1 (Codex가 C++ 낸 뒤 당신이 에디터에서 연결)

Codex가 order-M1 완료 → 제가 컴파일 게이트 통과 확인 → 그다음 당신:
상세: [spec-M0-M1.md](spec-M0-M1.md) 의 M1 섹션.

- [ ] **1-1. `BP_Trainer`** 생성 + Paragon 메시 장착. (M1-H1)
- [ ] **1-2. 입력 에셋** `IMC_Default` + `IA_Move/Look/Attack/LockOn` 생성·매핑. (M1-H2)
- [ ] **1-3. 입력 에셋을 BP에 연결** (InputConfig/DefaultIMC 슬롯). (M1-H3)
- [ ] **1-4. `ABP_Trainer`** 로코모션 BlendSpace AnimBP. (M1-H4)
- [ ] **1-5. 공격 몽타주** `AM_Attack_Light` + `MeleeHitWindow` 노티파이 배치. (M1-H5)
- [ ] **1-6. 카메라셰이크 `CS_Hit` + 히트 VFX/사운드** 슬롯 연결. (M1-H6)
- [ ] **1-7. 락온 마커 위젯 + 더미 타겟** 배치. (M1-H7)
- [ ] **★ 1-8. [사람·PIE] 게임필 튜닝** — 히트스톱/넉백/셰이크/락온 보간을 PIE에서
  "짧고 묵직·부드럽게" 반복 조정. **M1의 성패(전체 게임필 80%)**.

---

## 📋 이후 마일스톤 (요약 — 상세는 각 스펙)

각 마일스톤도 같은 리듬: **Codex가 C++ → 당신이 에디터 연결·튜닝**.

| MS | 당신의 핵심 에디터 작업 | 스펙 |
|---|---|---|
| M2 | `BB_Monster`/`BT_Monster` 조립(5노드), 인지 튜닝, `BP_Monster`, `` ` `` 디버거로 확인 | [spec-M2.md](spec-M2.md) |
| M3 | 명령 입력(Q/E/R)·UI, BT 지휘 분기, 파티/부활 설정, 패배 화면 | [spec-M3.md](spec-M3.md) |
| M4 | 근/원 적 BP·투사체·BT, 보스 BP·BT·보스바, 펫 3종 DataAsset, 웨이브 DataTable·승리화면 | [spec-M4.md](spec-M4.md) |
| M5 | 히트 VFX/사운드/디졸브 머티리얼, HUD 마감, 카메라·BGM, 재시작 흐름 | [spec-M5.md](spec-M5.md) |

---

## 🙋 지금 당신에게 필요한 결정 2가지
1. **UE 프로젝트 위치** — repo 안 `Tamer/` 로 OK? (권장)
2. **Paragon git 정책** — 원본 에셋은 git 제외(권장) vs 포함(Git LFS 필요)?

이 둘만 답 주시면 Phase 0 시작하시면 됩니다. Phase 0 끝나고 "M0 완료" 주시면
제가 order-M1을 Codex에 바로 dispatch 합니다.
