# Asset-Gen CLI

`npm install` 없이 Node.js 18+의 내장 `fetch`, `fs`만 사용하는 에셋 생성 CLI입니다.

## 시작하기

1. `tools/asset-gen/.env.example`을 같은 폴더의 `.env`로 복사합니다.
2. 사용할 서비스의 키를 `.env`에 입력합니다. `.env`는 Git에서 무시되며 CLI는 키를 출력하지 않습니다.
3. Node.js 18 이상에서 아래 명령을 PowerShell 또는 cmd로 실행합니다.

```powershell
node tools/asset-gen/gen.mjs image --prompt "a friendly blue fox creature game icon, semi-stylized" --out tools/asset-gen/out/blue-fox.png
```

Gemini가 기본 provider입니다. 다른 Gemini 이미지 모델을 쓰려면 `.env`의 `GEMINI_IMAGE_MODEL` 또는 `--model`을 설정합니다. OpenAI 이미지 API는 선택 사항입니다.

```powershell
node tools/asset-gen/gen.mjs image --provider openai --prompt "a simple potion icon" --n 2 --out tools/asset-gen/out/potion.png
```

생성한 이미지를 Tripo 이미지→3D 작업에 전달하려면 다음처럼 실행합니다.

```powershell
node tools/asset-gen/gen.mjs model --image tools/asset-gen/out/blue-fox.png --texture true --out tools/asset-gen/out/blue-fox.glb
```

자동 처리에 쓸 수 있도록 `--json`을 붙이면, 일반 출력 경로 다음 줄에 결과 JSON 한 줄을 출력합니다.

```powershell
node tools/asset-gen/gen.mjs image --prompt "a leaf icon" --out tools/asset-gen/out/leaf.png --json
```

## 앵커 이미지(style-lock) 워크플로우

처음에 마음에 드는 대표 이미지를 하나 고르고, 이후 같은 계열의 프롬프트마다 **동일한** `--ref` 파일을 넘깁니다. 이렇게 하면 색감, 선, 캐릭터 비율을 반복 생성에서 더 안정적으로 유지할 수 있습니다.

```powershell
node tools/asset-gen/gen.mjs image --ref tools/asset-gen/out/style-anchor.png --prompt "same creature family: a small fire fox companion, full body, game concept art" --out tools/asset-gen/out/fire-fox.png
node tools/asset-gen/gen.mjs image --ref tools/asset-gen/out/style-anchor.png --prompt "same creature family: a small water otter companion, full body, game concept art" --out tools/asset-gen/out/water-otter.png
```

`--ref`는 Gemini provider에서만 지원합니다. Tripo API의 업로드/작업 필드는 서비스 버전에 따라 바뀔 수 있으므로, 문제가 생기면 `gen.mjs` 상단의 `TRIPO_*` 상수와 README의 오류 메시지를 현재 Tripo OpenAPI 문서와 비교해 조정하세요.
