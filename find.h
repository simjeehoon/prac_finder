#ifndef __FIND_H__
#define __FIND_H__

#include "file_data.h"
#include "path_queue.h"
//find 명령어를 수행할 함수.
//FILENAME에 해당하는 것이 target_path이고,
//PATH에 해당하는것이 path이다.
//성공시 0을 리턴하고, 실패할 경우 음수값을 리턴한다.
int find(const char *target_path, const char *path);

#endif
