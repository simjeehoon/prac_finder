#ifndef __FILE_DATA_H__
#define __FILE_DATA_H__
#include <sys/stat.h>
#include <stddef.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <dirent.h>
#include <string.h>

//file의 stat 구조체 및 path 정보를 담을 구조체 
typedef struct _file_data{
	struct stat file_stat;
	size_t file_path_length;
	char *file_path;
}FileData;

//파라미터로 넘어온 path를 이용하여 stat 구조체를 얻고 FileData를 동적할당.
FileData *make_file_data(const char *path);
//FileData를 동적 해제
void delete_file_data(FileData *fd);

//FileData 포인터를 담을 동적 배열
typedef struct _file_data_list{
	FileData **arr;
	size_t count;
	size_t capacity;
}FileDataList;

//디렉터리 경로와 파일 이름을 합쳐서 dst에 realpath를 저장.
char* join_path(const char *dir_path, const char *file_name, char *dst);

//FileDataList를 동적 할당하는 함수.
FileDataList *make_list();
//FileDataList를 동적 해제하는 함수.
void delete_list(FileDataList *fdl);
//FileDataList에 FileData의 포인터를 저장하는 함수
void forward_to_fdl(FileDataList *fdl, FileData *data);
//포맷에 맞춰서 target File과 FileDataList에 있는 FileData 정보를 출력
void print_table(const FileData *target, const FileDataList* fdl);
//FileDataList를 path 아스키 순으로 정렬
void fdl_sort(FileDataList *fdl);

#endif
