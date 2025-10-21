#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libgen.h>
#include <dirent.h>
#include <errno.h>
#include "find.h"
#include "compare.h"

//디렉토리 사이즈를 계산하는 함수
off_t dir_size(const char *rt_path){
#ifdef DEBUG
	fprintf(stderr, "debug.dir_size:start! %s\n", rt_path);
#endif
	PathQueue *path_queue = make_path_queue();//디렉토리 BFS 탐색을 위한 큐 생성
	enqueue(path_queue, rt_path);//상위 디렉토리를 큐에 삽입
	char q_path[4096]; //큐에서 빼낸 path를 저장할 문자열
	char file_path[4096]; //절대경로를 저장할 문자열
	struct dirent *file_in_dir; //디렉토리 내 파일 정보가 담길 dirent 포인터
	off_t total_size = 0; //rt_path 디렉토리의 사이즈
	while(!is_queue_empty(path_queue)){//큐가 비어있지 않으면
		dequeue(path_queue, q_path);//큐에서 빼낸 path를 q_path에 저장
#ifdef DEBUG
		fprintf(stderr, "debug.dir_size.deq:%s\n", q_path);
#endif
		DIR *dir = opendir(q_path);

		//디렉토리 열기 실패
		if(dir == NULL){
			fprintf(stderr, "[dir_size.opendir() error.]\n");
			fprintf(stderr, "  dirname: %s\n  Errno:%d, %s\n", q_path, errno, strerror(errno));
			continue;
		}

		while((file_in_dir = readdir(dir)) != NULL){
			//. .. 무시
			if(strcmp(file_in_dir->d_name, ".") == 0 ||	strcmp(file_in_dir->d_name, "..") == 0){
				continue;
			}
			//절대경로로 조합 시도
			if(join_path(q_path, file_in_dir->d_name, file_path) == NULL){
				fprintf(stderr, "[dir_size.realpath() error.]\n");
				fprintf(stderr, "  dirname :%s\n  basename:%s\n  realpath:%s\n  Errno:%d, %s\n", q_path, file_in_dir->d_name, file_path, errno, strerror(errno));
				continue;	
			}
			//directory이면 enqueue
			if(file_in_dir->d_type == DT_DIR){
				enqueue(path_queue, file_path);
				continue;
			} 
			//directory가 아니라면
			else { 
				FileData *file_data = make_file_data(file_path);
				//파일 stat 불러오기 실패
				if(file_data == NULL){
					fprintf(stderr, "[dir_size.lstat() error.]\n");
					fprintf(stderr, "  file_path:%s\n  Errno:%d, %s\n", file_path, errno, strerror(errno));
					continue;
				}
				else {
#ifdef DEBUG
					fprintf(stderr, "debug.dir_size.file:%s, size:%ld\n", q_path, file_data->file_stat.st_size);
#endif
					//성공적으로 사이즈를 불러왔다면 합함.
					total_size += file_data->file_stat.st_size;
				}
				delete_file_data(file_data);
			}
		}
		closedir(dir);
	}
#ifdef DEBUG
	fprintf(stderr, "debug.dir_size: %s\ntotal_size:%ld\n", rt_path, total_size);
#endif
	delete_path_queue(path_queue);//큐 동적 해제
	return total_size;//디렉토리 사이즈 리턴
};

//디렉토리일 경우 FileData의 stat 구조체 안 st_size를 갱신하는 함수.
void update_dir_size(FileData *file_data){
	file_data->file_stat.st_size = dir_size(file_data->file_path);
}

//이름이 같고 사이즈가 같은지 판별하는 함수
int collectable(FileData *target, FileData *src){
	if(strcmp(target->file_path, src->file_path) == 0){//경로가 전부 같으면 pass
		return 0;
	}
	else if(strcmp(basename(target->file_path), basename(src->file_path)) == 0){
		//이름이 같고, 둘 다 디렉토리라면
		if(S_ISDIR(target->file_stat.st_mode) && S_ISDIR(src->file_stat.st_mode)){
			//src의 사이즈를 업데이트
			update_dir_size(src);
			//사이즈가 같으면 검색 성공.
			if(target->file_stat.st_size == src->file_stat.st_size)
				return 1;
			else
				return 0;
		}
		else if(S_ISREG(target->file_stat.st_mode) && S_ISREG(src->file_stat.st_mode)){
			//이름이 같고, 둘 다 정규파일이라면
			if(target->file_stat.st_size == src->file_stat.st_size)
				//사이즈가 같으면 검색 성공
				return 1;
			else 
				return 0;
		}
		return 0;
	}
	else
		return 0;
}


int search(FileDataList *fdl, FileData *target_file, const char *root_path){
	PathQueue *path_queue = make_path_queue(); //path 큐 생성
	enqueue(path_queue, root_path); //큐에 root_path 삽입
	char q_path[4096]; //dequeue한 데이터가 담길 문자열
	char file_path[4096]; //절대 경로를 저장할 문자열
	struct dirent *file_in_dir; //디렉토리내 파일 정보 구조체 포인터
	int target_count = 0; //검색된 파일 개수
	while(!is_queue_empty(path_queue)){//큐가 비어있지 않다면
		dequeue(path_queue, q_path); // 큐에서 path를 빼내고 q_path에 저장.
#ifdef DEBUG
		fprintf(stderr, "debug.search:%s\n", q_path);
#endif
		DIR *dir = opendir(q_path);

		//디렉토리를 여는데 실패했다면
		if(dir == NULL){
			fprintf(stderr, "[opendir() error.]\n");
			fprintf(stderr, "  dirname: %s\n  Errno:%d, %s\n", q_path, errno, strerror(errno));
			continue;
		}

		while((file_in_dir = readdir(dir)) != NULL){
			//정규 파일 혹은 디렉토리가 아닐때
			if(file_in_dir->d_type != DT_DIR && file_in_dir->d_type != DT_REG){
				continue;
			}
			//. .. 무시
			if(strcmp(file_in_dir->d_name, ".") == 0 ||	strcmp(file_in_dir->d_name, "..") == 0){
				continue;
			}
			//절대경로로 조합 시도
			if(join_path(q_path, file_in_dir->d_name, file_path) == NULL){
				fprintf(stderr, "[realpath() error.]\n");
				fprintf(stderr, "  dirname :%s\n  basename:%s\n  realpath:%s\n  Errno:%d, %s\n", q_path, file_in_dir->d_name, file_path, errno, strerror(errno));
				continue;	
			}
			FileData *file_data = make_file_data(file_path);
			//파일 stat 불러오기 실패
			if(file_data == NULL){
				fprintf(stderr, "[lstat() error.]\n");
				fprintf(stderr, "  file_path:%s\n  Errno:%d, %s\n", file_path, errno, strerror(errno));
				continue;
			}
			//directory이면 enqueue
			if(file_in_dir->d_type == DT_DIR){
				enqueue(path_queue, file_path);
			}
			//탐색 대상 발견
			if(collectable(target_file, file_data)){
				forward_to_fdl(fdl, file_data);
				++target_count;//탐색된 파일 수 증가
			}
			else{
				delete_file_data(file_data);
			}
		}
		closedir(dir);
	}
	delete_path_queue(path_queue); //큐 동적 해제
	return target_count; // 탐색된 파일 수 리턴
};

//str이 인덱스 문자열일 경우 인덱스값을 리턴하고, 그렇지 않으면 -1을 리턴한다.
int askii_to_index(const char *str){
	size_t i = 0;
	while(str[i] != '\0'){
		if('0' <= str[i] && str[i] <= '9'){
			++i;
		}
		//숫자가 아닌 문자 발견시
		else{
			//음수 리턴
			return -1;
		}
	}
	return atoi(str);
}

int find_prompt(const FileData *target, const FileDataList *fdl){
	int i; //스페이스로 구분된 문자열 개수
	int wrong=0; //잘못된 입력 상태를 저장할 변수
	char userInput[300]; //사용자 입력을 담을 배열
	char *tok; //strtok에 사용할 포인터
	char command[5][300]; //strtok에 의해 분리된 문자열을 저장할 배열
	char optionstring[15]=""; //diff 함수 호출에 필요한 옵션 문자열
	int qmode, smode, imode, rmode; //OPTION 활성 여부 저장 변수
	while(1){
		//변수 초기화
		i = 0;
		wrong=0;
		strcpy(optionstring, "");
		qmode = smode = imode = rmode = 0;
		command[0][0] = command[1][0] = command[2][0] = '\0';

		//프롬프트 출력
		printf(">> ");
		
		//사용자 입력을 받음
		fgets(userInput, sizeof(userInput), stdin);

		//userInput을 스페이스, \n을 배제하고 분리
		tok = strtok(userInput, " \n");
		while(tok != NULL){
			if(i >= 5){
				//최대 옵션 개수 초과.
				printf("too much argument.\n");
				wrong = 1;
				break;
			}
			//분리된 문자열 복사
			strcpy(command[i++], tok);
			tok = strtok(NULL, " \n");
		}
		if(i==0){
			printf("인덱스를 입력해주세요.\n");
			wrong=1;
		}
		//잘못된 경우
		if(wrong) {
			//작업 재실행
			continue;
		}
		//인덱스 문자열을 정수로 변환
		int index = askii_to_index(command[0]);
		
		if(index == -1){//정수로만 되어있는 문자열이 아니라면
			printf("Invalid index.\n");
			//작업 재실행
			continue;
		}
		int j=1;
		//입력받은 옵션을 optionstring의 뒤에 추가
		for(;j<i;j++){
			if(strcmp(command[j], "q") == 0 && !qmode){
				qmode = 1;
				strcat(optionstring, "-q ");
			}
			else if(strcmp(command[j], "s") == 0 && !smode){
				smode = 1;
				strcat(optionstring, "-s ");
			}
			else if(strcmp(command[j], "i") == 0 && !imode){
				imode = 1;
				strcat(optionstring, "-i ");
			}
			else if(strcmp(command[j], "r") == 0 && !rmode){
				rmode = 1;
				strcat(optionstring, "-r ");
			} 
			else {
				wrong = 1;
				printf("Invalid input. check your input please.\n");
				break;
			}
		}
		if(strlen(optionstring) > 2){
			//마지막 공백을 없애기 위한 작업
			if(optionstring[strlen(optionstring)-1] == ' '){
				optionstring[strlen(optionstring)-1] = '\0';
			}
		}
		//인덱스 범위가 맞기 않으면
		if(index == 0 || index > (int)fdl->count){
			printf("Invalid index.\n");
			wrong = 1;
		}
		if(wrong){
			//작업 재실행
			continue;
		}
		else{
			//정규 파일일 경우
			if(S_ISREG(target->file_stat.st_mode)){
				text_diff(target->file_path, fdl->arr[index-1]->file_path, optionstring, 0);
			}
			//디렉토리 파일일 경우
			else if(S_ISDIR(target->file_stat.st_mode)){
				dir_diff(target->file_path, fdl->arr[index-1]->file_path, optionstring);
			}
			break;
		}
	}
	return 0;
}

//find 명령을 수행하는 함수
int find(const char *target_path, const char *path){
	char target_real_path[4096]; //FILENAME 절대 경로를 담을 배열
	char path_to_search[4096];  //PATH 절대 경로를 담을 배열
	//타겟파일 경로를 절대경로로 변환
	if(realpath(target_path, target_real_path) == NULL){
		fprintf(stderr, "[FILENAME ERROR.]\n");
		fprintf(stderr, "  Errno:%d, %s\n", errno, strerror(errno));
		return -1;
	}
	//make_file_data 함수로 FileData 가져오기
	FileData *target_file = make_file_data(target_real_path);
	if(target_file == NULL){
		fprintf(stderr, "[lstat error.]\n");
		fprintf(stderr, "  target_real_path:%s\n  Errno:%d, %s\n", target_real_path, errno, strerror(errno));
		return -2;
	}
	//디렉토리일 경우 사이즈 업데이트
	if(S_ISDIR(target_file->file_stat.st_mode)){
		update_dir_size(target_file);
	}
	//path를 절대경로로 변환
	if(realpath(path, path_to_search) == NULL){
		fprintf(stderr, "[PATH ERROR.]\n");
		fprintf(stderr, "  Errno:%d, %s\n", errno, strerror(errno));
		delete_file_data(target_file);
		return -3;
	}
	
	FileDataList *fdl = make_list();//FileDataList 생성
	int count = search(fdl, target_file, path_to_search);//검색 후 count에 검색된 파일 수 저장
	fdl_sort(fdl);//검색된 FileDataList를 Path 아스키 순으로 정렬
	print_table(target_file, fdl);//정렬된 FileDataList를 출력
	if(count){
		//인덱스 파일 작업을 위한 프롬프트 실행
		find_prompt(target_file, fdl);
	} 
	else {
		printf("(None)\n");
	}
	delete_file_data(target_file);
	delete_list(fdl);
	return 0;
}

