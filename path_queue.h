#ifndef __PATH_QUEUE_H__
#define __PATH_QUEUE_H__

#include <stddef.h>

//큐 구현을 위한 링크드 리스트 노드 구조체
typedef struct _linked_list_node{
	char *data;
	struct _linked_list_node *prev;
	struct _linked_list_node *next;
}LinkedListNode;

//링크드 리스트 노드 생성 함수
LinkedListNode *make_linked_list_node(const char *, LinkedListNode *prev, LinkedListNode *next);
//링크드 리스트 노드 삭제 함수
void delete_linked_list_node(LinkedListNode *node);

//Path가 담길 큐 구조체
typedef struct _path_queue{
	LinkedListNode* head;
	LinkedListNode* tail;
	int cnt;
}PathQueue;

//Path 큐 생성 함수
PathQueue *make_path_queue();
//Path 큐 삭제 함수
void delete_path_queue(PathQueue *queue);

//큐가 비어있는지 리턴
int is_queue_empty(const PathQueue *queue);

//큐에 path 삽입
int enqueue(PathQueue *queue, const char *path);

//큐에있는 path 빼내기 
char *dequeue(PathQueue *queue, char *path);

#endif
