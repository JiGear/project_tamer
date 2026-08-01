# 몬스터 프롬프트 v2 — 디테일·공격·포즈 (3D용)

> 각 몬스터 = **설명 + 디테일 1~3 + 공격(스킬 근거) + 포즈**. 공격을 가능케 하는
> 부위(발톱·뿔·대포입 등)를 넣어 3D→리깅→모션이 되게 함. 포즈는 3D용 중립
> (인간형 = 팔벌림 A-pose). 소스: 「몬스터 상세 — 전 30」. 원소색으로 정체성
> (팀색 림라이트는 인게임 런타임).
>
> **사용법**: 각 `프롬프트` 뒤에 아래 공통 접미사를 붙여 MJ에 붙여넣기.

**공통 접미사**
```
, orthographic, plain light grey background, even neutral lighting, semi-stylized game creature, soft cel shading with 2-3 tone bands, subtle dark outline, rim light, appealing readable silhouette, front view, full body --ar 1:1 --no dramatic backlight, black background, cropped, extra limbs, blurry, text, watermark, multiple characters
```

---

## 🐾 소동물

### 새싹 다람쥐 (풀·개시자/탱커)
- 설명: 막 싹 틔운 아기 다람쥐. 몸으로 앞줄을 막는 개시자.
- 디테일: ① 머리의 새싹 잎 ② 크고 튼튼한 앞니 ③ 방패처럼 부푼 볼주머니
- 공격: 몸통 박치기(돌진 태클) / 꼬리치기(큰 꼬리 광역 넉백) → **크고 굵은 꼬리**
- 프롬프트: `a small round baby sprout squirrel, a fresh green leaf sprouting from its head, big sturdy buck teeth, puffed shield-like cheek pouches, one large thick bushy tail, standing upright in a neutral symmetric pose`

### 이끼 달팽이 (풀·디버퍼)
- 설명: 이끼 낀 달팽이. 둔화 점액으로 적을 늦춘다. 진화 시 방깎(족쇄).
- 디테일: ① 이끼로 덮인 나선 껍질 ② 촉촉한 점액 광택 ③ 늘어난 눈자루 더듬이
- 공격: 껍질 박치기 / 점액(둔화 장판) → **점액 분비 입·발**
- 프롬프트: `a moss-covered snail, a mossy spiral shell, a glistening slimy body, long eye-stalk antennae, oozing green slime, resting in a neutral symmetric pose`

### 새싹 두더지 (무·근접딜)
- 설명: 땅속에서 기습하는 두더지. 빠른 근접 딜러.
- 디테일: ① 크고 삽 같은 앞발톱 ② 흙빛 벨벳 털 ③ 등에 세우는 가시 몇 개
- 공격: 땅파기 기습 / 가시 세우기(반사) → **큰 파는 앞발톱 + 등가시**
- 프롬프트: `a small earthy mole, oversized shovel-like digging front claws, grey-brown velvet fur, a few sharp quills raised along its back, standing upright in a neutral symmetric pose`

### 밤송이 고슴도치 🔒 (풀·근접딜)
- 설명: 밤송이처럼 뭉친 가시 고슴도치. 굴러서 돌격, 가시를 쏜다.
- 디테일: ① 밤송이형 초록갈색 가시뭉치 ② 작은 통통한 몸 ③ 발사 준비된 등가시
- 공격: 가시 굴리기 / 가시 발사(원거리) → **날릴 수 있는 뾰족 가시 다발**
- 프롬프트: `a spiky chestnut-burr hedgehog, a dense cluster of sharp green-brown quills like a chestnut husk, a small round body, quills ready to launch, curled into a neutral symmetric pose`

## 🐺 야수 (사족)

### 불씨 여우 (불·근접딜)
- 설명: 꼬리에 불씨를 단 여우. 화상 견제. 진화 분기(화염/재).
- 디테일: ① 이글거리는 꼬리 불꽃 ② 붉은주황 털끝 잉걸 ③ 날카로운 발톱
- 공격: 불꽃 할퀴기 / 불티 흩뿌리기(화상) → **불붙은 발톱·꼬리**
- 프롬프트: `a lean agile ember fox, orange-red fur with glowing ember tips, small flames flickering along its bushy tail, sharp claws, standing on all fours in a neutral symmetric stance`

### 가시 멧돼지 (풀·개시자)
- 설명: 등에 가시덤불을 인 멧돼지. 저돌 돌진 탱커. 진화 분노형.
- 디테일: ① 등의 덩굴·가시 갑옷 ② 큰 엄니 ③ 다부진 앞다리
- 공격: 저돌 돌진 / 가시 발사(견제) → **엄니 + 발사 가시**
- 프롬프트: `a bulky thorn boar, a back covered in vines and thorns like armor, large curved tusks, sturdy muscular forelegs, standing on all fours in a neutral symmetric stance`

### 얼음 사슴 (물·디버퍼, 종결=큰)
- 설명: 서리 안개로 둔화시키는 큰 사슴. 초반 캐리형 종결체.
- 디테일: ① 크리스탈 빙결 뿔 ② 서린 연푸른 털 ③ 발끝의 찬 안개
- 공격: 뿔 돌진 / 서리 안개(둔화) → **큰 얼음 뿔**
- 프롬프트: `a large elegant ice deer, crystalline pale-blue antlers, frosty pale-blue fur, cold mist around its hooves, standing on all fours in a neutral symmetric stance`

### 화산 늑대 🔒 (불·근접딜)
- 설명: 몸에 용암 균열이 흐르는 늑대. 출혈·화염 브레스. 진화 알파.
- 디테일: ① 빛나는 용암 균열 가죽 ② 피어오르는 연기 ③ 드러난 송곳니
- 공격: 물어뜯기(출혈) / 화염 브레스(전방) → **큰 턱·송곳니**
- 프롬프트: `a volcanic wolf, dark hide with glowing cracked-lava seams, smoke wisps rising from its back, bared fangs, standing on all fours in a neutral symmetric stance`

## 🐦 조류

### 씨앗 참새 (풀·원거리)
- 설명: 잎 회오리로 관통 사격하는 작은 참새. 진화 분기(저격/산탄).
- 디테일: ① 잎사귀형 꽁지깃 ② 씨앗 부리 ③ 통통한 몸
- 공격: 쪼기 / 잎 회오리(관통) → **뾰족 부리 + 잎깃**
- 프롬프트: `a small seed sparrow, leaf-shaped tail feathers, a pointed seed-like beak, a plump body, perched with wings slightly open in a neutral symmetric pose`

### 불꽃 매 🔒 (불·원거리)
- 설명: 불티를 흩뿌리며 급강하하는 매. 진화 창공 매.
- 디테일: ① 잉걸을 흘리는 불꽃 날개 ② 날카로운 발톱 ③ 매서운 눈매
- 공격: 급강하 / 불티 폭발(광역) → **불꽃 날개 + 발톱**
- 프롬프트: `a fierce flame hawk, fiery wings trailing embers, sharp talons, a keen predatory gaze, standing with wings partly spread in a neutral symmetric pose`

### 불티 나방 (불·디버퍼)
- 설명: 인분(가루)으로 둔화 장판을 까는 나방. 진화 독나방.
- 디테일: ① 은은히 빛나는 날개 가루 ② 흐릿한 붉은 발광 ③ 큰 겹눈
- 공격: 돌진 / 인분(둔화 장판) → **가루 흩뿌리는 날개**
- 프롬프트: `an ember moth, large wings shedding glowing dust, a dim red glow, big compound eyes, wings spread symmetrically in a neutral pose`

## 🐸 수생

### 물방울 개구리 (물·원거리)
- 설명: 등의 물주머니로 물대포를 쏘는 개구리. 진화 분기(급류/맹독).
- 디테일: ① 등의 큰 물방울 주머니 ② 매끈한 파란 피부 ③ 긴 혀
- 공격: 혀 채찍 / 물대포(둔화) → **물 뿜는 입 + 긴 혀**
- 프롬프트: `a water-drop frog, glossy blue skin, a large water bubble sac on its back, a long tongue, sitting upright in a neutral symmetric pose`

### 서리 게 (물·개시자)
- 설명: 거품 보호막을 치는 얼음 게. 진화 빙결 게.
- 디테일: ① 얼음빛 등딱지 ② 크고 굵은 집게 ③ 맺힌 거품
- 공격: 집게 후리기 / 거품 방어(보호막) → **큰 집게**
- 프롬프트: `a frost crab, an icy pale-blue shell, one large thick claw and one smaller claw, clinging frost bubbles, standing in a neutral symmetric pose`

### 잿불 도롱뇽 (불·근접딜)
- 설명: 꼬리에 불을 붙이는 도롱뇽. 진화 용암 도롱뇽.
- 디테일: ① 발광 용암 이음선 비늘 ② 불타는 꼬리 ③ 젖은 검은 피부
- 공격: 몸통 박치기 / 꼬리 화염(화상) → **불타는 꼬리**
- 프롬프트: `an ember salamander, dark wet scaled skin with glowing lava seams, a flaming tail, standing on all fours in a neutral symmetric stance`

### 심연 문어 🔒 (물·디버퍼)
- 설명: 먹물로 명중을 낮추는 심해 문어. 진화 심연 군주.
- 디테일: ① 발광 반점 촉수 ② 크고 둥근 머리 ③ 뿜을 먹물 주머니
- 공격: 촉수 후리기(광역) / 먹물(명중↓) → **긴 촉수들 + 먹물**
- 프롬프트: `a deep-blue abyss octopus, long tentacles dotted with glowing spots, a large round head, an ink sac, tentacles spread symmetrically in a neutral pose`

## 🟢 슬라임

### 초록 슬라임 (풀·개시자)
- 설명: 끈적 장판을 까는 젤리 슬라임. 진화 분기(큰/가시).
- 디테일: ① 반투명 초록 젤리 몸 ② 안에 비치는 핵 ③ 끈적한 표면
- 공격: 몸통 부딪기 / 끈적 장판(둔화) → **점성 몸체**
- 프롬프트: `a round translucent green slime blob, a glossy jelly body, a visible core inside, a sticky surface, resting in a neutral symmetric blob shape`

### 물 슬라임 🔒 (물·힐러)
- 설명: 점액 치유·보호막을 주는 파란 슬라임. 진화 심해 슬라임.
- 디테일: ① 맑은 파란 젤리 ② 부드러운 발광 물방울 ③ 온화한 눈
- 공격: 점액 치유(회복) / 보호 젤(보호막) → **치유 발광 젤**
- 프롬프트: `a translucent blue water slime, soft glowing droplets, a gentle soothing face, a healer aura, resting in a neutral symmetric blob shape`

### 용암 슬라임 (불·근접딜)
- 설명: 사망 시 자폭하는 용암 슬라임. 진화 巨(대형).
- 디테일: ① 녹은 발광 핵 ② 흘러내리는 마그마 ③ 갈라진 굳은 표면
- 공격: 화상 접촉 / 자폭(사망 시) → **불안정 마그마 핵**
- 프롬프트: `a lava slime, a molten glowing core, dripping magma, a cracked cooling crust, resting in a neutral symmetric blob shape`

## ⚙️ 무쇠 (기계·구조체)

### 강철 갑충 (풀·근접딜, 종결)
- 설명: 등껍질로 CC를 견디는 강철 갑충. 종결(큰) 유닛.
- 디테일: ① 리벳 박힌 금속 갑각(이끼 초록 악센트) ② 큰 집게 턱 ③ 두꺼운 등판
- 공격: 집게 강타 / 등껍질(방어·CC저항) → **강한 집게**
- 프롬프트: `a sturdy steel beetle construct, riveted metallic armor plates with subtle mossy green accents, large pincer jaws, a thick armored back, standing in a neutral symmetric stance`

### 파수 기병 (물·근접딜)
- 설명: 방패로 앞줄을 지키는 기병 구조체. 진화 철벽 기병.
- 디테일: ① 강철 판금(냉파랑 악센트) ② 큰 방패 ③ 투구 슬릿 눈빛
- 공격: 방패 돌격(기절) / 방벽(앞줄 보호) → **큰 방패 + 팔**
- 프롬프트: `a sentinel knight-construct, steel plating with cool blue accents, holding a large tower shield, glowing slit eyes in its helm, standing upright in a symmetric A-pose with arms slightly spread`

### 용광로 골렘 🔒 (불·개시자)
- 설명: 가슴에 용광로를 품은 거대 골렘. 화상 오라. 진화 작열 골렘.
- 디테일: ① 가슴의 이글대는 용광로 코어 ② 무거운 철 몸체 ③ 큰 주먹
- 공격: 대지 강타(광역) / 용광로(화상 오라) → **거대한 주먹 + 코어**
- 프롬프트: `a furnace golem, a massive heavy iron body, a glowing orange forge core in its chest, huge fists, standing upright in a symmetric A-pose with arms spread out`

## 🌿 정령

### 고목 정령 (풀·힐러, 종결)
- 설명: 재생 포자로 아군을 살리는 고목의 정령. 종결체.
- 디테일: ① 옹이진 나무껍질 몸 ② 빛나는 초록 수액 결 ③ 이끼·새싹 장식
- 공격: 뿌리 강타(속박) / 재생 포자(회복) → **뿌리 팔 + 포자**
- 프롬프트: `an ancient-tree spirit, a gnarled bark body, glowing green sap veins, moss and small sprouts on its shoulders, standing upright in a symmetric A-pose with root-like arms spread`

### 샘물 정령 (물·힐러)
- 설명: 광역 회복·정화의 샘물 정령. 종결체.
- 디테일: ① 흐르는 맑은 물의 몸 ② 은은한 파란 발광 ③ 물방울 관·손
- 공격: 치유의 샘(광역 회복) / 정화(해제) → **흐르는 물 손**
- 프롬프트: `a spring spirit, a body of flowing clear water, a gentle blue inner glow, water-drop crown and hands, standing upright in a symmetric A-pose with arms spread`

### 잿불 정령 (불·원거리)
- 설명: 불꽃을 투사하는 잿불 정령. 진화 화염 정령.
- 디테일: ① 재빛 위습(연무) 형체 ② 타오르는 코어 ③ 손끝 불씨
- 공격: 불꽃 투사 / 화염 폭발(화상) → **투사하는 불꽃 손**
- 프롬프트: `an ember spirit, a floating ashen wisp form, a burning inner core, embers at its fingertips, floating upright in a symmetric pose with arms spread`

---

## 👑 보스 (SS · 대형·위협적)

### 뼈 수집가 토토 (풀·Ep1) — 컨셉 확보됨
- 설명: 실험체가 된 광기의 토끼. 유인·기절 돌진과 2페이즈.
- 디테일: ① 뼈조각 갑옷 ② 긴 발톱·송곳니 ③ **금 간 왼팔(약점)**
- 공격: 돌진(유인·기절) / 연속 할퀴기 → **긴 발톱 + 뼈**
- 프롬프트: `the boss Toto, a tall feral bone-collector rabbit-beast, dark brown shaggy fur, long tattered ears, sharp fangs, jagged bone-shard armor, one forearm scarred with a cracked broken bone as a weak point, standing upright in a symmetric A-pose with arms spread, menacing`

### 해일 뱀 (물·Ep2)
- 설명: 물기둥·해일로 라인을 쓸어버리는 거대 바다뱀.
- 디테일: ① 물을 두른 몸통 ② 발광하는 눈 ③ 지느러미 갈기
- 공격: 물기둥 / 해일(라인·넉백) → **큰 아가리 + 물**
- 프롬프트: `the tidal serpent boss, a massive blue sea-serpent, water-cloaked coils, glowing eyes, a finned mane, reared up in an imposing symmetric pose`

### 화룡 이무기 (불·Ep3)
- 설명: 화염 브레스·화염폭풍의 긴 용. 원거리 압박.
- 디테일: ① 녹은 듯 발광 비늘 ② 긴 뱀형 몸 ③ 불꽃 갈기
- 공격: 화염 브레스 / 화염폭풍(광역) → **브레스 아가리**
- 프롬프트: `the fire-dragon imugi boss, a long serpentine dragon, molten glowing scales, wisps of flame along its mane, reared up in an imposing symmetric pose`

### 혼돈의 왕 = 호프 (무·Ep4·최종)
- 설명: 변이한 화학자 Mr.호프. 페이즈마다 속성을 바꾸고 소환·광역.
- 디테일: ① 다속성 혼돈 오라(초록·빨강·파랑 명멸) ② 왕관·갑주 ③ 인간형 실루엣
- 공격: 페이즈 속성 공격 / 소환+광역 → **오라 + 지휘용 팔**
- 프롬프트: `the KING OF CHAOS final boss, the transformed chemist Mr. Hope, a dark regal chaotic humanoid, a shifting multi-element aura flickering green red and blue, an ominous crown and armor, standing upright in a symmetric A-pose with arms spread, overwhelming presence`

### 세계수 골렘 (풀·elite)
- 설명: 덩굴 속박·대지 강타의 거대 나무 골렘.
- 디테일: ① 살아있는 거목 몸체 ② 빛나는 초록 심장코어 ③ 이끼 낀 돌 사지
- 공격: 대지 강타 / 덩굴 속박(CC) → **거대 팔 + 덩굴**
- 프롬프트: `the world-tree golem boss, a colossal living-tree body, mossy stone limbs, a glowing green heart-core, standing upright in a symmetric A-pose with massive arms spread, towering`

### 폭풍 괴조 (물·elite)
- 설명: 강하 급습·깃털 난무의 거대 폭풍새.
- 디테일: ① 짙은 파란 깃털 ② 감도는 바람 스파크 ③ 거대한 날개
- 공격: 강하 급습 / 깃털 난무(광역) → **거대 날개 + 발톱**
- 프롬프트: `the storm roc boss, a giant storm bird, dark blue plumage, crackling wind sparks around it, standing with huge wings spread wide in a symmetric imposing pose`
