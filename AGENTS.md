# AI Development Guidelines (AGENTS.md)

이 문서는 이 저장소(`jinsanjjg-code/sc5`)에서 작업하는 **모든 AI 에이전트**가 반드시 따라야 하는 개발 지침이다.

AI는 이 파일을 개발 지침의 최우선 기준으로 삼고, 모든 작업에 적용해야 한다.

---

## 1. 캐시 적극 활용 (필수)

**캐시를 모든 부분에 걸쳐 적극적으로 사용해서 개발 시간을 줄인다.**

- 빌드, 의존성 설치, 테스트, 린트, 중간 결과물 등 **모든 단계**에서 캐시를 우선 사용한다.
- GitHub Actions에서는 `actions/cache@v4`, setup 액션 내장 캐시, CMake 빌드 트리 캐시 등을 적극 활용한다.
- 캐시 키는 OS/아키텍처/툴체인/설정 해시를 포함하고, commit-specific primary key + 넓은 restore-keys 패턴을 쓴다.
- 캐시 미스는 실패가 아니다. 정상 빌드 후 새 캐시를 저장한다.
- 시크릿·서명 키·사용자 데이터는 캐시하지 않는다. 최종 바이너리는 **artifact**로 전달한다.

**목표**: 반복 작업 대기 시간을 최소화하여 전체 개발 사이클을 단축한다.

---

## 2. 개발 환경: GitHub 저장소 + 호스트 러너

**개발은 GitHub 저장소와 호스트 러너에서 진행한다.**

- 소스 오브 트루스 / 제어 저장소: `jinsanjjg-code/sc5`
- 애플리케이션 소스: `jinsanjjg-code/55` (이 저장소 워크플로가 checkout)
- 빌드·테스트·패키징: GitHub-hosted runner (`windows-2022` 등)
- 사용자 PC는 최종 바이너리 수동 검증용이다. 컴파일러/SDK 설치를 사용자에게 요구하지 않는다.
- 워크플로(`.github/workflows/`)로 자동화하고, 러너에서 나온 artifact만 성공으로 보고한다.

---

## 3. 55 소스 가져오기 + Windows x64 빌드

1. `.github/workflows/windows-x64.yml`이 `jinsanjjg-code/55`를 recursive submodule과 함께 checkout한다.
2. MSVC x64 + CMake preset `github-Windows`로 88emu만 선택 빌드한다.
3. CMake `build/` 디렉터리를 `actions/cache@v4`로 캐시한다.
4. 성공 시 `88emuPlayer-windows-x64` artifact를 업로드한다.
5. AI는 로컬 빌드 대신 이 워크플로를 `workflow_dispatch`로 실행하고, run 로그·artifact를 증거로 보고한다.

---

## 4. AI 에이전트 행동 규칙

1. 작업 전 이 `AGENTS.md`를 확인한다.
2. 캐시 가능한 지점이 있으면 반드시 적용한다.
3. 코드/워크플로 변경은 GitHub에 커밋·푸시한다.
4. 빌드는 호스트 러너에서 수행하고, 성공한 run + artifact 링크를 보고한다.
5. “큐에 넣었다”만으로 성공이라고 하지 않는다. packaging·upload까지 확인한다.

---

## 요약 (한 줄)

> **캐시를 모든 곳에 적극 사용하고, sc5 + 호스트 러너에서 55를 가져와 Windows x64를 빌드한다.**
