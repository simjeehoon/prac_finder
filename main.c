#include "prompt.h"
#include <stdio.h>
#include <sys/time.h>

//프로그램 시작 시간과 종료  시간을 받아  초:마이크로초로 출력
void print_runtime(const struct timeval *st, const struct timeval *ed){
	long sec = ed->tv_sec - st->tv_sec;
	long usec = ed->tv_usec - st->tv_usec;
	if(usec < 0){
		sec--;
		usec += 1000000; //초를 마이크로초로 환산하여 더함
	}
	printf("Runtime: %ld:%06ld(sec:usec)\n", sec, usec);
}

//prac_finder의 메인 함수
int main(){
	//시작 시간 변수 st, 끝 시간 변수 ed
	struct timeval st, ed;

	//시작 시간 저장
	gettimeofday(&st, NULL);
	
	//메인 프롬프트 실행
	main_prompt();

	//끝 시간 저장
	gettimeofday(&ed, NULL);

	//시작과 끝 사이 소요시간을 계산하여 출력.
	print_runtime(&st, &ed);

	return 0;
}
