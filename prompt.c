#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "find.h"

//help 출력 함수
void print_help(){
	const char *msg = "Usage:\n  > find [FILENAME] [PATH]\n     >> [INDEX] [OPTION ... ]\n  > help\n  > exit\n";
	puts(msg);
	msg = "  [OPTION ... ]\n   q : report only when files differ\n   s : report when two files are the same\n   i : ignore case differences in file contents\n   r : recursively compare any subdirectories found";
	puts(msg);
}

int main_prompt(){
	int i; //띄어쓰기 단위 argument를 셀 변수
	int wrong=0; //잘못된 입력을 받았을 경우 상태를 저장하는 변수
	char userInput[8196]; //표준 입력이 저장될 char배열
	char *tok; //strtok에 쓸 char 포인터
	char command[3][4097]; //strtok를 이용하여 띄어쓰기단위로 나눈 argument가 저장될 char 배열
	while(1){
		i = 0;
		wrong=0;
		command[0][0] = command[1][0] = command[2][0] = '\0';
		//변수 초기화

		printf("WhiteChair> "); // 기본 프롬프트
		fgets(userInput, sizeof(userInput), stdin); // 입력 받기
		
		//스페이스, 개행 단위로 문자열을 나눔.
		tok = strtok(userInput, " \n");
		while(tok != NULL){
			if(i >= 3){
				//3번 이상 나누면 알림.
				printf("too much argument.\n");
				wrong = 1;
				break;
			}
			strcpy(command[i++], tok);
			tok = strtok(NULL, " \n");
		}
		if(wrong || i == 0){
			//잘못되거나 입력이 없으면 반복문 재실행
			continue;
		}
		else if(strcmp(command[0], "find") == 0){
			//입력이 find라면
			if(i==3){
				//argument가 3개이면 find 명령 실행
				find(command[1], command[2]);
			}
			else{
				//argument 개수 불일치. find 용법 안내.
				printf("check your input. usage: find [FILENAME] [PATH]\n");
			}

		}
		else if(strcmp(command[0], "exit") == 0){
			//exit 입력시 프롬프트 종료
			printf("Prompt End\n");
			return 0;
		}
		else if(strcmp(command[0], "help") == 0){
			//help 입력시 help 출력
			print_help();
		}
		else{
			//이외의 입력은 help 출력으로 이어짐.
			print_help();
		}
	}
}


