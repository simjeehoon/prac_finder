#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "path_queue.h"

//링크드 리스트 노드 생성 함수
LinkedListNode *make_linked_list_node(const char *data, LinkedListNode *prev, LinkedListNode *next){
	LinkedListNode * node = (LinkedListNode *)malloc(sizeof(LinkedListNode));
	node->prev = prev;
	node->next = next;
	if(data != NULL){
		node->data = (char *)malloc((strlen(data)+1)*sizeof(char));
		strcpy(node->data, data);
	} else {
		node->data = NULL;
	}
	return node;
}

//링크드 리스트 노드 생성 함수
void delete_linked_list_node(LinkedListNode *node){
	if(node->data != NULL){
		free(node->data);
	}
	free(node);
}

//Path 큐 생성 함수
PathQueue *make_path_queue(){
	PathQueue *queue = (PathQueue *)malloc(sizeof(PathQueue));
	queue->head = make_linked_list_node(NULL, NULL, NULL);
	queue->tail = make_linked_list_node(NULL, NULL, NULL);
	queue->head->prev = queue->head;
	queue->head->next = queue->tail;
	queue->tail->prev = queue->head;
	queue->tail->next = queue->tail;
	queue->cnt = 0; 
	return queue;
};

//Path 큐 삭제 함수
void delete_path_queue(PathQueue *queue){
	LinkedListNode* cur = queue->head;
	LinkedListNode* tmp = NULL;
	while(cur != queue->tail){
		tmp = cur->next;
		delete_linked_list_node(cur);
		cur = tmp;
	}
	delete_linked_list_node(queue->tail);
	free(queue);
};

//큐가 비어있는지 리턴
int is_queue_empty(const PathQueue *queue){
	return queue->cnt == 0;
}

//큐에 path 삽입
int enqueue(PathQueue *queue, const char *path){
	LinkedListNode *newNode = make_linked_list_node(path, queue->tail->prev, queue->tail);
	queue->tail->prev->next = newNode;
	queue->tail->prev = newNode;
	return ++(queue->cnt);
};

//큐에 있는 path를 빼냄.
char *dequeue(PathQueue *queue, char *path){
	if(queue->cnt > 0){
		//path가 가리키는 메모리에 가장 앞의 노드 문자열을 복사
		strcpy(path, queue->head->next->data);
		LinkedListNode *todel = queue->head->next;
		todel->next->prev = queue->head;
		queue->head->next = todel->next;
		delete_linked_list_node(todel);
		--(queue->cnt);
		//스트링을 복사한 포인터 리턴
		return path;
	}
	else {
		return NULL;
	}
};

