# prac_finder
`prac_finder`는 
- **이름**과 **크기**가 모두 같은 
- **정규 파일** 또는 **디렉토리** 항목들을 찾아내고
- 원본과 복제본 간의 차이점(속성)을 비교하는
- 프롬프트 기반 유틸리티 프로그램입니다.

```find [타겟 파일(혹은 디렉토리)] [검색 디렉토리]```
로 검색할 수 있습니다.

## 개발 언어 및 기술 스택
- C언어
- `lstat`, `open`, `read`, `opendir`, `readdir`, `realpath` 등 POSIX 시스템 호출 및 라이브러리 함수 사용.
- **LCS 알고리즘**을 이용하여 정규 파일 비교 기능을 탑재함.

## 사용
### 컴파일 방법
`make` 로 컴파일 후 생성된 prac_finder를 실행.

### 사용 방법

help 명령어를 쳤을때 나오는 안내 문구입니다.
``` 
find [FILENAME] [PATH]
     >> [INDEX] [OPTION ... ]
  

  [OPTION ... ]
   q : report only when files differ
   s : report when two files are the same
   i : ignore case differences in file contents
   r : recursively compare any subdirectories found

> help
  > exit
```
1. `FILENAME` 항목과 이름, 크기가 동일한 항목을 `PATH` 내에서 탐색합니다.
2. 이후 원본 파일의 인덱스는 0, 발견한 파일의 인덱스는 1 이상의 정수로, 테이블 형식으로 표시됩니다.
3. `INDEX`를 입력하면 원본 파일(디렉토리)과 해당 파일(디렉토리)을 비교합니다.

