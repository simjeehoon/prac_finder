#include "file_data.h"

//stat 구조체의 time_t를 포맷에 맞게 출력
void _fd_time_print(time_t src_time){
	struct tm* timeinfo = localtime(&src_time);
	printf("%02d-%02d-%02d %02d:%02d  ",
			timeinfo->tm_year % 100, timeinfo->tm_mon+1, timeinfo->tm_mday,
			timeinfo->tm_hour, timeinfo->tm_min);
}

//find로 검색한 파일 목록 출력을 위한 헤더 출력 함수
void _print_header(){
	const char *header = "Index Size\tMode       Blocks Links UID   GID   Access          Change          Modify          Path";
	puts(header);
}

//각각의 파일을 출력하는 함수
void _print_file_data(int index, const FileData *file_data){
	//index 출력
	printf("%-5d ", index);

	const struct stat *st = &(file_data->file_stat);

	//size 출력
	printf("%ld\t", st->st_size);
	
	//mode 출력
	char file_mode_string[11] = "?---------";
	mode_t mode = st->st_mode;
	if (S_ISREG(mode)){ file_mode_string[0] = '-'; }
	else if (S_ISCHR(mode)){ file_mode_string[0] = 'c'; }
	else if (S_ISLNK(mode)){ file_mode_string[0] = 'l'; }
	else if (S_ISFIFO(mode)){ file_mode_string[0] = 'p'; }
	else if (S_ISBLK(mode)){ file_mode_string[0] = 'b'; }
	else if (S_ISSOCK(mode)){ file_mode_string[0] = 's'; }
	else if (S_ISDIR(mode)){ file_mode_string[0] = 'd'; }
	else { file_mode_string[0] = '?'; }

	if (mode & S_IRUSR){ file_mode_string[1]='r'; }
	if (mode & S_IWUSR){ file_mode_string[2]='w'; }
	if (mode & S_IXUSR){ file_mode_string[3]='x'; } 
	if (mode & S_IRGRP){ file_mode_string[4]='r'; } 
	if (mode & S_IWGRP){ file_mode_string[5]='w'; } 
	if (mode & S_IXGRP){ file_mode_string[6]='x'; } 
	if (mode & S_IROTH){ file_mode_string[7]='r'; } 
	if (mode & S_IWOTH){ file_mode_string[8]='w'; } 
	if (mode & S_IXOTH){ file_mode_string[9]='x'; }

	printf("%s ", file_mode_string);

	//할당된 블럭수 출력
	printf("%-6ld ", st->st_blocks);
	//하드링크 수 출력
	printf("%-5u ", st->st_nlink);

	//uid 출력
	printf("%-5d ", st->st_uid);
	//gid 출력
	printf("%-5d ", st->st_gid);

	//최종 접근 시간, 최종 상태 변경 시간, 최종 수정 시간 출력
	_fd_time_print(st->st_atime);
	_fd_time_print(st->st_ctime);
	_fd_time_print(st->st_mtime);

	//파일 경로 출력
	printf("%s", file_data->file_path);
	putchar('\n');
}

//find를 이용해 검색한 파일들을 출력
void print_table(const FileData* target, const FileDataList* fdl){
	_print_header();
	_print_file_data(0, target);
	for(size_t i = 0 ; i < fdl->count ; i++){
		_print_file_data(i+1, fdl->arr[i]);
	}
}

//dir_path와 file_name을 조합하여 realpath를 출력
char* join_path(const char *dir_path, const char *file_name, char *dst){
	char tmp[4096];
	sprintf(tmp, "%s/%s", dir_path, file_name);
	char *result = realpath(tmp, dst);
	return result;
}

//path를 lstat으로 열어서 stat 구초체를 얻어온 뒤 이것과  파일 경로, 파일 길이를 저장한 FileData 구조체 포인터를 리턴
FileData *make_file_data(const char *path){
	FileData *fd = (FileData *)malloc(sizeof(FileData));
	if(lstat(path, &(fd->file_stat)) < 0 ){
		fprintf(stderr, "lstat error\n");
		free(fd);
		return NULL;
	}
	fd->file_path_length = strlen(path);
	fd->file_path = (char*)malloc((fd->file_path_length+1)*sizeof(char));
	strcpy(fd->file_path, path);
	return fd;
}

//FileData 구조체 포인터를 동적 해제
void delete_file_data(FileData *fd){
	free(fd->file_path);
	free(fd);
}

//FileData를 담을 동적 배열FileDataList 생성
FileDataList *make_list(){
	FileDataList *fdl = (FileDataList*)malloc(sizeof(FileDataList));
	fdl->count = 0;
	fdl->capacity = 1;
	fdl->arr = (FileData **)calloc(fdl->capacity, sizeof(FileData*));
	return fdl;
}

//FileDataList 동적 해제
void delete_list(FileDataList *fdl){
	for(size_t i = 0; i<fdl->count ; i++){
		delete_file_data(fdl->arr[i]);
	}
	free(fdl->arr);
	free(fdl);
}

//FileDataList의 배열 공간을 확장
void _fdl_expand(FileDataList *fdl){
	FileData **newArr = (FileData **)calloc(fdl->capacity*2, sizeof(FileData *));
	memcpy(newArr, fdl->arr, (fdl->capacity)*sizeof(FileData *));
	free(fdl->arr);
	fdl->arr = newArr;
	fdl->capacity *= 2;
}

//FileData 포인터를 FileDataList의 뒤에 추가
void forward_to_fdl(FileDataList *fdl, FileData *data){
	if(fdl->count >= fdl->capacity){
		_fdl_expand(fdl);
	}
	fdl->arr[fdl->count++] = data;
}

//qsort를 위한 문자열 비교 함수.
int _fdl_strcmp(const void *a, const void *b){
	int val = strcmp((*(FileData**)a)->file_path, (*(FileData**)b)->file_path);
	if(val > 0)
		return 1;
	else if (val < 0)
		return -1;
	else
		return 0;
}

//FileDataList를 path 아스키순으로 정렬
void fdl_sort(FileDataList *fdl){
	qsort(fdl->arr, (fdl->count), sizeof(FileData*), _fdl_strcmp);
}
