# sc5

이 저장소는 **개발 허브**입니다. 실제 소스는 [jinsanjjg-code/55](https://github.com/jinsanjjg-code/55)(Gearmulator / 88emu)에서 가져오며, **GitHub 호스트 러너**에서 빌드합니다.

## Development Guidelines for AI Agents

모든 AI 에이전트는 반드시 아래 문서를 개발 지침으로 삼고 준수해야 한다.

→ **[AGENTS.md](./AGENTS.md)** (필수 읽기)

### 핵심 원칙
1. **캐시를 모든 부분에 걸쳐 적극적으로 사용**하여 개발 시간을 줄인다.
2. **GitHub 저장소와 호스트 러너**에서 개발한다. (사용자 PC를 빌드 서버로 쓰지 않는다.)

### Windows x64 빌드
- 워크플로: `.github/workflows/windows-x64.yml`
- 소스: `jinsanjjg-code/55` (recursive submodules)
- 러너: `windows-2022`
- 산출물: `88emuPlayer-windows-x64` 아티팩트 (Standalone + CLI)
- 트리거: `workflow_dispatch` 또는 이 저장소의 워크플로/문서 변경 push
