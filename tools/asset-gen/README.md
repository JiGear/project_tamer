# Tripo 3D CLI

이 도구는 소유자가 Midjourney에서 고른 PNG를 Tripo GLB로 바꿉니다. 단일 이미지를
Tripo의 Image-to-Multiview로 정면·좌·후·우 이미지로 확장한 뒤 Multiview-to-Model로
넘길 수 있습니다. Midjourney는 이 프로젝트의 유일한 컨셉 이미지 생성 경로입니다.

## 사용 전 순서

1. Midjourney에서 컨셉 이미지를 생성하고 한 장을 고릅니다.
2. `gate1`의 팔레트 보고서와 실루엣을 확인합니다.
3. 파이프라인에서 `--approve-tripo`로 크레딧 사용을 승인합니다. 이 승인 전에는
   키를 읽거나 Tripo 요청을 보내지 않습니다.
4. `.env.example`을 `Tripo.env`로 복사해 `TRIPO_API_KEY`를 넣습니다. `Tripo.env`는 커밋하지 않습니다.
5. 직접 CLI 호출은 유료 task 생성 방지용 `--approve-paid`가 필수입니다. 통합 runner는
   기존 `--approve-tripo` 확인 뒤에만 이 flag를 전달합니다.

## 직접 실행

```powershell
node tools/asset-gen/gen.mjs model `
  --image tools/asset-pipeline/assets/PET-01/concept.png `
  --texture true `
  --out tools/asset-pipeline/assets/PET-01/model.glb `
  --approve-paid
```

`--model-version <id>`로 지원되는 Tripo 모델을 선택할 수 있습니다. 이 도구는
이미지를 업로드하고 최신 v3 이미지/다면 3D 작업을 생성·폴링한 뒤 GLB를 내려받습니다.
키는 출력하지 않습니다.

다운로드가 끝나면 `docs/assets/tripo-bridge.md` 절차로 manifest를 작성하고
`tools/tripo-bridge/tripo-bridge.mjs collect`를 실행해야 quarantine, provenance,
기술 검사와 Unreal staging handoff가 완성됩니다.
