#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

//text file의 각 라인 텍스트 정보와 개행으로 끝나는지에 대한 정보를 담을 구조체
typedef struct _text_file{
	char *eachline[1025];
	int line_count;
	int endwithletter;
}TextFile;

//file_name을 open하여 text정보를 dst에 저장
int get_text_data(const char *file_name, TextFile *dst){
	int fd = open(file_name, O_RDONLY);
	if(fd < 0){
		printf("[open error, %s]\n  Errorno:%d, %s\n", file_name, errno, strerror(errno)); 
		return -1;
	}
	//사이즈 얻어오기
	off_t size = lseek(fd, (off_t)0, SEEK_END); 
	if(size < 0){
		printf("[lseek error]\n  Errorno:%d, %s\n", errno, strerror(errno)); 
		return -2;
	}
	//수용 사이즈를 초과할 경우 함수 종료
	if(size > 1023){
		printf("file size error. %s has %ld letter. It only works with 1023 characters or less.\n", file_name, size);
		close(fd);
		return -3;
	}
	char buf[1025] = {0};
	int read_size;
	//lseek으로 offset을 처음으로 옮긴다.
	if(lseek(fd, (off_t)0, SEEK_SET) < 0){
		printf("[lseek error]\n  Errorno:%d, %s\n", errno, strerror(errno)); 
		return -4;
	}
	//전체 파일 텍스트를 buf에 담는다.
	if((read_size = read(fd, buf, size)) < 0){
		printf("read error:%s\n", file_name);
		close(fd);
		return -5;
	}
	//문자열의 마지막 처리
	buf[read_size] = '\0';
	char tmp[1025];
	char *line;
	int bi = 0, ti = 0;
	dst->line_count = 0;
	//마지막 글자가 개행이 아니라면 1, 맞으면 0 저장
	dst->endwithletter = !(buf[read_size - 1] == '\n');
	while(bi < read_size){
		int c = buf[bi++];
		if(c == '\n'){//개행이라면
			tmp[ti++] = c;
			line = (char *)malloc((ti+1)*sizeof(char));
			int i = 0;
			for(; i < ti ; i++){
				line[i] = tmp[i];
			}
			line[i] = '\0';
			dst->eachline[dst->line_count++] = line; //개행을 포함한 문자열 저장
			ti = 0;
		} else {
			tmp[ti++] = c;
		}
	}
	//개행으로 끝나지 않은 문자열도 저장
	if(ti != 0){
		line = (char *)malloc((ti+1)*sizeof(char));
		int i = 0;
		for(; i < ti ; i++){
			line[i] = tmp[i];
		}
		line[i] = '\0';
		dst->eachline[dst->line_count++] = line;
	}
	close(fd);
	return 0;
}

//TextFile을 동적 해제하는 함수
void delete_text_data(TextFile *dst){
	for(int i = 0 ; i < dst->line_count ; i++){
		free(dst->eachline[i]);
	}
}

//두개의 정수를 리턴하기위한 Pair 구조체
typedef struct _pair{
	int i, j;
}Pair;

//두 정규 파일의 차이점을 저장하기 위한 구조체
typedef struct _dif_data{
	int o1, o2, n1, n2;
	char mode;
}DifData;

//DifData를 동적할당하여 생성하는 함수
DifData *make_dif_data(int o1, int o2, char mode, int n1, int n2){
	DifData *data = (DifData *)malloc(sizeof(DifData));
	data->o1 = o1;
	data->o2 = o2;
	data->n1 = n1;
	data->n2 = n2;
	data->mode = mode;
	return data;
}

//DifData를 저장하기 위한 동적 배열 구조체
typedef struct _dif_data_table{
	DifData** diftable;
	int count;
	int capacity;
} DifTable;

//DifTable 생성 함수
void make_dif_table(DifTable* diftable){
	diftable->count = 0;
	diftable->capacity = 10;
	diftable->diftable = (DifData **)calloc(diftable->capacity, sizeof(DifData*));
}

//DifTable 동적 해제 함수
void delete_dif_table(DifTable* diftable){
	for(int i = 0 ; i < diftable->count ; i++){
		free(diftable->diftable[i]);
	}
	free(diftable->diftable);
}

//DifTable에 DifData 포인터를 저장하는 함수
int forward_to_dif_table(DifTable *difTable, DifData *difData){
	//배열 공간이 꽉찼다면
	if(difTable->count >= difTable->capacity){
		DifData **tmp = (DifData **)calloc(difTable->capacity*2, sizeof(DifData*));
		memcpy(tmp, difTable->diftable, sizeof(DifData*)*difTable->count);
		free(difTable->diftable);
		difTable->diftable = tmp;
		difTable->capacity *= 2;
	}
	difTable->diftable[difTable->count++] = difData;
	return difTable->count;
}

//LCS 배열에서 i, j 위치의 값과 동일한 가장 좌상단의 위치를 얻는 함수.
//Pair 구조체에 가장 좌상단의 좌표값 2개가 담긴다.
Pair find_lefthigh(const int *lcstable, int f2lc, int i, int j){
	int ti = i, tj = j;
	while(1){
		int val = lcstable[ti*(f2lc+1) + tj];
		if(ti >= 1 && lcstable[(ti-1)*(f2lc+1) + tj] == val)
			--ti;
		else if(tj >= 1 && lcstable[(ti)*(f2lc+1) + tj-1] == val)
			--tj;
		else
			break;
	}
	Pair p;
	p.i = ti;
	p.j = tj;
	return p;
}

//LCS 배열로부터 DifTable의 정보를 갱신하는 함수
int search_file_diff(const int *lcstable, int f1lc, int f2lc, DifTable *diftable){
	int i = f1lc, j = f2lc;
	Pair p;//좌상단 좌표 구조체 변수
	while(i > 0 && j > 0){
		p = find_lefthigh(lcstable, f2lc, i, j); //값이 같은 좌상단 좌표를 얻는다.
		if(p.i == i && p.j != j){
			//FILENAME의 f1lc-i 행 다음에 INDEX의 f2lc-(j-1)~f2lc-(p.j) 줄이 추가됨.
			forward_to_dif_table(diftable, make_dif_data(f1lc-i, f1lc-i,'a', f2lc-(j-1), f2lc-(p.j)));
		}
		else if(p.i != i && p.j == j){
			//FILENAME의 f1lc-(i-1)~f1lc-(p.i) 내용이 INDEX의 f2lc-j 행 다음에 삭제됨.
			forward_to_dif_table(diftable, make_dif_data(f1lc-(i-1), f1lc-(p.i),'d', f2lc-j, f2lc-j));
		}
		else if(p.i != i && p.j != j){
			//FILENAME의 f1lc-(i-1)~f1lc-(p.i) 내용이 INDEX의 f2lc-(j-1)~f2lc-(p.j) 로 변경됨.
			forward_to_dif_table(diftable, make_dif_data(f1lc-(i-1), f1lc-(p.i),'c', f2lc-(j-1), f2lc-(p.j)));
		}
		i = p.i-1;
		j = p.j-1;
	}
	if(i <= 0 && j > 0){
		//FILENAME의 마지막 행 다음에 INDEX의 f2lc-(j-1)~f2lc-(p.j) 줄이 추가됨.
		forward_to_dif_table(diftable, make_dif_data(f1lc, f1lc,'a', f2lc-(j-1), f2lc));
	}
	else if(i > 0 && j <= 0){
		//FILENAME의 f1lc-(i-1)~f1lc-(p.i) 내용이 INDEX의 마지막 행 다음에 삭제됨.
		forward_to_dif_table(diftable, make_dif_data(f1lc-(i-1), f1lc, 'd', f2lc, f2lc));
	}
	//차이점 개수 반환
	return diftable->count;
}

//DifTable에 저장된 두 텍스트파일의 차이점을 알기쉽게 출력
void view_diff(DifTable *difTable, TextFile *originFile, TextFile *indexFile){
	int front_single=0;
	int back_single=0;
	for(int i = 0 ; i < difTable->count ; i++){
		//o1, o2 값이 동일하다면 (값이 하나라면)
		if(difTable->diftable[i]->o1 == difTable->diftable[i]->o2){
			front_single = 1;
		}
		else {
			front_single = 0;
		}
		//n1, n2 값이 동일하다면 (값이 하나라면)
		if(difTable->diftable[i]->n1 == difTable->diftable[i]->n2){
			back_single = 1;
		}
		else {
			back_single = 0;
		}

		if(front_single){ //값이 하나면 하나만 출력
			printf("%d", difTable->diftable[i]->o1);
		}
		else{
			printf("%d,%d", difTable->diftable[i]->o1, difTable->diftable[i]->o2);
		}
		printf("%c", difTable->diftable[i]->mode);
		if(back_single){ //값이 하나면 하나만 출력
			printf("%d", difTable->diftable[i]->n1);
		}
		else{
			printf("%d,%d", difTable->diftable[i]->n1, difTable->diftable[i]->n2);
		}
		printf("\n");
		//a가 아니면 o1,o2 사이의 FILENAME 텍스트 라인 출력
		if(difTable->diftable[i]->mode != 'a'){
			for(int j = difTable->diftable[i]->o1 ; j <= difTable->diftable[i]->o2 ; j++){
				printf("< %s", originFile->eachline[j-1]);
				if(j == originFile->line_count && originFile->endwithletter){
					//파일의 마지막이 개행이 아니면
					printf("\n\\ No newline at end of file\n");
				}
			}
		}
		//c일 경우 구분선 출력
		if(difTable->diftable[i]->mode == 'c'){
			printf("---\n");
		}
		//d가 아니면 n1,n2 사이의 INDEX 텍스트 라인 출력
		if(difTable->diftable[i]->mode != 'd'){
			for(int j = difTable->diftable[i]->n1 ; j <= difTable->diftable[i]->n2 ; j++){
				printf("> %s", indexFile->eachline[j-1]);
				if(j == indexFile->line_count && indexFile->endwithletter){
					//파일의 마지막이 개행이 아니면
					printf("\n\\ No newline at end of file\n");
				}
			}
		}
	}
}

//대소문자 구분이 없는 strcmp 함수
int caseInsensitiveStrcmp(const char* s1, const char* s2){
	int i = 0;
	int c1, c2;
	while(s1[i] != '\0' && s2[i] != '\0'){
		c1 = s1[i];
		c2 = s2[i];
		if('A' <= c1 && c1 <= 'Z'){//c1이 대문자라면
			c1 += 32;//c1 소문자화
		}
		if('A' <= c2 && c2 <= 'Z'){//c2가 대문자라면
			c2 += 32;//c2 소문자화
		}
		if(c1 == c2){
			++i;
		}else{
			if(c1 > c2)
				return 1;
			else
				return -1;
		}
	}
	if(s1[i] == '\0' && s2[i] == '\0')
		return 0;
	else if(s1[i] != '\0')
		return 1;
	else
		return -1;
}

//문자열 쌍 구조체
struct path_pair{
	const char *opath;
	const char *ipath;
};

//op와 ip의 경로에서 동일한 부모 디렉토리 부분을 제외한 문자열쌍 리턴
//parent_step은 포함할 부모 디렉토리 개수.
struct path_pair get_short_paths(const char *op, const char*ip){
	struct path_pair pp;
	int i = 0;
	int lastslash = -1;
	while(op[i] == ip[i]){
		if(op[i] == '/')
			lastslash = i;
		++i;
	}
	//동일한 부모 디렉토리가 없다면
	if(lastslash == -1){
		pp.opath = op; //그대로 리턴
		pp.ipath = ip;
	} else {
		pp.opath = op+lastslash+1;
		pp.ipath = ip+lastslash+1;
	}
	return pp;
}

//정규파일 비교 함수
int text_compare(TextFile *f1, TextFile *f2, const char* s_ofile, const char* s_ifile, const char *optionstring, int indirsearch){
	int (*cmp)(const char*, const char*);//비교에 쓰일 함수
	//i 옵션이 있다면
	if(strchr(optionstring, 'i') != NULL)
		cmp = caseInsensitiveStrcmp; //대소문자 구별없는 문자열 비교함수
	else
		cmp = strcmp; //일반 문자열 비교함수
	int *lcstable = (int *)calloc((f1->line_count+1)*(f2->line_count+1), sizeof(int));//LCS 정보가 담길 배열 동적할당

	//텍스트를 마지막부터 순서대로 비교
	for(int i = 1 ; i < f1->line_count+1 ; i++){
		for(int j = 1 ; j < f2->line_count+1 ; j++){
			if(cmp(f1->eachline[f1->line_count - i], f2->eachline[f2->line_count - j]) == 0){
				lcstable[i*(f2->line_count+1) + j] = lcstable[(i-1)*(f2->line_count+1) + (j-1)] + 1; 
			}
			else{
				if(lcstable[(i-1)*(f2->line_count+1) + (j)] > lcstable[(i)*(f2->line_count+1) + (j-1)])
					lcstable[i*(f2->line_count+1) + j] = lcstable[(i-1)*(f2->line_count+1) + (j)];
				else
					lcstable[i*(f2->line_count+1) + j] = lcstable[(i)*(f2->line_count+1) + (j-1)];
			}
		}
	}
	
	DifTable df;//차이점들이 저장될 DifTable 변수
	make_dif_table(&df);//DifTable 동적 할당
	search_file_diff(lcstable, f1->line_count, f2->line_count, &df);//lcstable로부터 DifTable 정보를 얻어옴.
	//디렉토리 비교중 호출되었으며, q모드가 아니고, 서로 다른 파일일 경우 
	//diff [option] [FILENAME의 파일] [INDEX의 파일] 출력
	if(df.count && indirsearch && strchr(optionstring, 'q') == NULL){
		if(strlen(optionstring) >= 2){
			//option string을 표시.
			printf("diff %s %s %s\n", optionstring, s_ofile, s_ifile);
		}
		else{
			//option string을 표시하지 않음.
			printf("diff %s %s\n", s_ofile, s_ifile);
		}
	}
	//q모드가 아니라면
	if(strchr(optionstring, 'q') == NULL)
		view_diff(&df, f1, f2);
	else if(df.count){
		//q모드이고 다른 파일이라면
		printf("Files %s and %s differ\n", 
			s_ofile, s_ifile);	
	}

	//s모드이고 같은 파일이라면
	if(strchr(optionstring, 's') != 0 && df.count == 0){
		printf("Files %s and %s are identical\n",
			s_ofile, s_ifile);	
	}
	int df_count = df.count;
	delete_dif_table(&df); //DifTable 동적 해제
	free(lcstable); //LCS 배열 동적 해제
	return df_count; //차이점 개수 리턴. 동일한 파일은 0 리턴.
}

// 두 텍스트파일을 비교.
int text_diff(const char *origin_path, const char *index_path, const char *optionstring, int indirsearch){
	TextFile t, u;
	//origin_path와 index_path의 text data를 얻음.
	if(get_text_data(origin_path, &t) < 0){
		return -1;
	}
	if(get_text_data(index_path, &u) < 0){
		return -1;
	}
	//동일한 부모 디렉토리는 생략하는 문자열을 얻음.
	struct path_pair pp = get_short_paths(origin_path, index_path);
	//텍스트 비교
	int dif_count = text_compare(&t, &u, pp.opath, pp.ipath, optionstring, indirsearch);
	delete_text_data(&t);
	delete_text_data(&u);
	return dif_count;
}

//scandir에 사용할 필터 함수.
static int filter(const struct dirent *dirent){
	if(strcmp(dirent->d_name, ".") == 0 || strcmp(dirent->d_name, "..") == 0){
		//., .. 디렉토리는 pass
		return 0;
	}
	else if(dirent->d_type != DT_DIR && dirent->d_type != DT_REG){
		//정규 파일/디렉토리 파일이 아니면 pass
		return 0;
	}
	else
		return 1;
}

//dir_name과 basename을 조합하여 dst에 저장하는 함수. 
//realpath_mode이 0이 아니면 dst에 realpath를 사용한 절대경로가 저장된다.
char *simple_join(const char*dirname, const char*basename, char *dst, int realpath_mode){
	char tmp[4096]="";
	strcat(tmp, dirname);
	if(tmp[strlen(tmp)-1] != '/'){
		strcat(tmp, "/");// 마지막이 /로 끝난 dirname이 아닐 경우 '/' 추가
	}
	strcat(tmp, basename);
	if(realpath_mode){
		if(realpath(tmp, dst) == NULL){
			fprintf(stderr, "[realpath error]\n  dir:%s\n  base:%s\n  Errno %d, %s\n", dirname, basename, errno, strerror(errno));
			return NULL;
		}
	}
	else{
		strcpy(dst, tmp);
	}
	return dst;
}

//디렉토리 비교 함수.
int dir_diff(const char *f_origin_path, const char *f_index_path, const char* optionstring){
	char buf1[4097]; //문자열 저장을 위한 임시 배열
	char buf2[4097]; //문자열 저장을 위한 임시 배열
	struct path_pair pp = get_short_paths(f_origin_path, f_index_path); //두 path의 부모 디렉토리는 생략하여 표현
	struct dirent **origin_dirents, **index_dirents; //scandir을 위한 dirent배열 포인터
	//두 디렉토리의 파일들을 파일이름 아스키순으로 정렬하여
	//각각 origin_dirents, index_dirents에 저장.
	int origin_count = scandir(f_origin_path, &origin_dirents, filter, alphasort); 
	if(origin_count < 0){
		fprintf(stderr, "[%s scandir error]\n  errno:%d, %s\n", f_origin_path, errno, strerror(errno));
		return -1;
	}
	int index_count = scandir(f_index_path, &index_dirents, filter, alphasort);
	if(index_count < 0){
		fprintf(stderr, "[%s scandir error]\n  errno:%d, %s\n", f_index_path, errno, strerror(errno));
		return -2;
	}
	int oidx = 0, iidx = 0;
	//두 디렉토리의 파일을 동시에 비교
	while(oidx < origin_count && iidx < index_count){
		int cmpval = strcmp(origin_dirents[oidx]->d_name, index_dirents[iidx]->d_name);
		//파일 이름이 서로 다르다면
		if(cmpval > 0){
			printf("Only in %s: %s\n", pp.ipath, index_dirents[iidx]->d_name);
			free(index_dirents[iidx++]);
		}
		else if(cmpval < 0){
			printf("Only in %s: %s\n", pp.opath, origin_dirents[oidx]->d_name);
			free(origin_dirents[oidx++]);
		}
		//파일 이름이 서로 같다면
		else{
			//각각의 단축 path에 파일이름을 더한다.
			char *s_opath = simple_join(pp.opath, origin_dirents[oidx]->d_name, buf1, 0);
			char *s_ipath = simple_join(pp.ipath, index_dirents[iidx]->d_name, buf2, 0);
			//파일 타입이 다르다면 해당 사실을 알림.
			if(index_dirents[iidx]->d_type != origin_dirents[oidx]->d_type){
				if(origin_dirents[oidx]->d_type == DT_DIR){
					printf("File %s is a directory while file %s is a regular file\n", 
							s_opath, s_ipath);
				}
				else{
					printf("File %s is a regular file while file %s is a directory\n", 
							s_opath, s_ipath);
				}
			}
			//파일 타입이 같다면
			else{
				//디렉토리라면
				if(origin_dirents[oidx]->d_type == DT_DIR){
					if(strchr(optionstring, 'r') == NULL){
						//재귀모드가 아니면 메세지 출력
						printf("Common subdirectories: %s and %s\n", 
								s_opath, s_ipath);
					} else {
						char *f_odirent_path = simple_join(f_origin_path, origin_dirents[oidx]->d_name,buf1,1);
						char *f_idirent_path = simple_join(f_index_path, index_dirents[iidx]->d_name,buf2, 1);
						//재귀모드라면 절대경로를 얻어내어 재귀 탐색
						dir_diff(f_odirent_path, f_idirent_path, optionstring);
					}
				}
				//파일이라면
				else{
					char *f_odirent_path = simple_join(f_origin_path, origin_dirents[oidx]->d_name,buf1, 1);
					char *f_idirent_path = simple_join(f_index_path, index_dirents[iidx]->d_name,buf2, 1);
					//절대경로를 얻어내어 파일 텍스트 비교
					text_diff(f_odirent_path, f_idirent_path, optionstring, 1);
				}
			}
			free(origin_dirents[oidx++]);
			free(index_dirents[iidx++]);
		}
	}
	//origin_dirents의 내용이 남아 있다면 처리.
	while(oidx < origin_count){
		printf("Only in %s: %s\n", pp.opath, origin_dirents[oidx]->d_name);
		free(origin_dirents[oidx++]);
	}
	//index_dirents의 내용이 남아 있다면 처리.
	while(iidx < index_count){
		printf("Only in %s: %s\n", pp.ipath, index_dirents[iidx]->d_name);
		free(index_dirents[iidx++]);
	}
	free(origin_dirents);
	free(index_dirents);
	return 0;
}

