#ifndef __COMPARE_H__
#define __COMPARE_H__
//정규 파일 origin_path와 index_path를 optionstring 옵션에 따라
//비교하는 함수이다.
int text_diff(const char *origin_path, const char *index_path, const char *optionstring, int indirsearch);
//디렉토리 origin_path와 index_path를 optionstring 옵션에 따라
//비교하는 함수이다.
int dir_diff(const char *origin_path, const char *index_path, const char *optionstring);
#endif
