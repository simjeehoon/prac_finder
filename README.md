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

## 프로그램 사용 방법
### 1 컴파일 방법
`make` 로 컴파일 후 생성된 prac_finder를 실행.

### 2 사용 방법

명령어 목록

1. find
``` 
find [FILENAME] [PATH]
     >> [INDEX] [OPTION ... ]
```
`FILENAME` 항목과 이름, 크기가 동일한 항목을 `PATH` 내에서 탐색합니다.
이후 원본 파일의 인덱스는 0, 발견한 파일의 인덱스는 1 이상의 정수로, 테이블 형식으로 표시됩니다.
`INDEX`를 입력하면 원본 파일(디렉토리)과 해당 파일(디렉토리)을 비교합니다.

  > [OPTION ... ]
  >>  i : 파일에서 각 줄을 비교할 때 대소문자 구별을 하지 않는다. 

  >>  q : 파일이 다를 때 차이점을 상세히 출력하지 않고 Files [원본파일] and [비교파일] differ를 출력한다.

  >>  s : 파일이 동일할 때 Files [원본파일] and [비교파일] are ientical을 출력한다.

  >>  r : 동일한 이름의 디렉토리를 발견하면 이후에도 재귀적으로 탐색한다.

2. help
 
    프로그램 사용 방법이 표시됩니다.

3. exit

    프로그램을 종료합니다.

### 3 실행 스크린샷
![이미지1](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/s1.png?raw=true)

1. `make` 를 이용해 컴파일하여 `prac_finder`가 생성되었다.

![이미지2](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/s2.png?raw=true)

2. `find` 명령어를 사용한 모습이다. 4번과 비교해보겠다.

![이미지3](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/s3.png?raw=true)

3. `1d0`, `4c3,4` 라고 출력되었다. 원래 파일의 1번째 줄이 비교 대상에서는 제거되었고, 원래 파일의 4번째줄이 비교 대상에서는 3~4줄로 바뀌었다는 이야기이다.

    만일 비교 대상에 추가된 내용이 있다면 `(n1,n2)a(n3,n4)` 이런식으로 출력된다.

    해당 기능은 LCS 알고리즘을 이용하여 구현하였다.

    파일중 마지막 글자가 개행이 아닌 경우
    `\ No newline at end of file` 이라고 뜬다.


![이미지4](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/b1.png?raw=true)

  디렉토리 비교 모습이다.

![이미지5](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/b2.png?raw=true)

![이미지6](https://github.com/simjeehoon/src_repository/blob/master/prac_finder/master/b3.png?raw=true)

