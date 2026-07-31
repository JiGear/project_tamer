# SPEC-R3-4 — Story Beats (minimal)

Source of truth: Notion **"스토리 & 세계관 대본"** → §개정(에피소드 구조 & 스토리 스코프).
Scope (2주 축소): **오프닝 기본 스토리 + 에피소드/맵 첫 진입 분위기**만. Text-driven,
no cinematics. Art excluded (placeholder portraits).

> **범위 밖(오너 수작업, 나중)** — 특수 상황 컷신·연출은 데모에서 제외. 데모는 최소 기본만.

## Tasks
1. **`WBP_Story`** — a scripted text panel (speaker + line + next).
2. **Beats (기본만)**
   - **오프닝** — 프롤로그 3 beats (습격 → 첫 진정 → 거점).
   - **에피소드/맵 첫 진입 분위기** — Episode 1(Mountain/토토) 진입 시 로어 텍스트·분위기 1컷.
   - **엔딩 훅** — 토토 처치/정화 결과 한 줄 + 실험 로그 훅(다음 에피소드 암시).
3. **Triggers** — prologue on new game; episode-entry mood on Mountain start;
   ending line on boss resolve (branch by 처치/정화); log hook after.
4. **Data** — a `DT_Story` string table (Speaker, Line, BeatId) or inline text.

## DoD (PIE)
Prologue shows on new game; the Mountain entry shows its mood beat; the correct
ending line shows by 처치/정화; the log hook shows after.

## Notes
Text/placeholder portraits; special-situation cutscenes are the owner's later
manual pass (out of demo). unreal-mcp per D-0016.
