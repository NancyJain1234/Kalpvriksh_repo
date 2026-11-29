/**
 * FILENAME: LRU_cache.c
 * DESCRIPTION: LRU Cache Implementation using HashMap and Queue
 * AUTHOR: Nancy Jain
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DATA_LEN 100
#define SIZE 1009

typedef struct Node{
    int key;
    struct Node* next;
    struct Node* prev;
    struct Node* hashNext;
    char data[DATA_LEN];
} Node;

typedef struct LRUCache{
    int capacity;
    int count;
    Node* head , *tail;
    Node* hashmap[SIZE];
} LRUCache;

int hash(int key){
    return (unsigned int)key % SIZE;
}

Node* searchKey(LRUCache* cache , int key){
    int index = hash(key);
    Node* temp = cache->hashmap[index];
    while(temp != NULL){
        if(temp->key == key) return temp;
        temp = temp->hashNext;
    }
    return NULL;
}

void insertHash(LRUCache* cache , Node* node){
    int index = hash(node->key);
    node->hashNext = cache->hashmap[index];
    cache->hashmap[index] = node;
}

void deleteHash(LRUCache* cache , int key){
    int index = hash(key);
    Node* temp = cache->hashmap[index];
    Node* prev = NULL;
    while(temp != NULL){
        if(temp->key == key){
            if(prev == NULL) cache->hashmap[index] = temp->hashNext;
            else prev->hashNext = temp->hashNext;
            return;
        }
        prev = temp;
        temp = temp->hashNext;
    }
}

LRUCache* createCache(int capacity){
    if(capacity < 1 || capacity > 1000)  return NULL;
    LRUCache* cache = malloc(sizeof(LRUCache));
    if(cache == NULL)   return NULL;
    cache->capacity = capacity;
    cache->count = 0;
    cache->head = NULL;
    cache->tail = NULL;
    for(int i = 0 ; i < SIZE ; i++) cache->hashmap[i] = NULL;
    return cache;
}

void removeNode(LRUCache* cache , Node* node){
    if(node->prev != NULL)  node->prev->next = node->next;
    else    cache->head = node->next;
    if(node->next != NULL)  node->next->prev = node->prev;
    else    cache->tail = node->prev;
    node->prev = NULL;
    node->next = NULL;
}

void insertFront(LRUCache* cache , Node* node){
    node->prev = NULL;
    node->next = cache->head;
    if(cache->head != NULL) cache->head->prev = node;
    else cache->tail = node;
    cache->head = node;
}

void moveFront(LRUCache* cache , Node* node){
    if(!cache->head) return;
    removeNode(cache , node);
    insertFront(cache , node);
}

char* get(LRUCache* cache , int key){
    Node* node = searchKey(cache , key);
    if(!node) return NULL;
    moveFront(cache , node);
    return node->data;
}

void put(LRUCache* cache , int key , const char* value){
    if(!value || strlen(value) >= DATA_LEN) return;
    Node* node = searchKey(cache , key);
    if(node){
        strcpy(node->data , value);
        moveFront(cache , node);
        return;
    }
    if(cache->count == cache->capacity){
        Node* temp = cache->tail;
        deleteHash(cache , temp->key);
        removeNode(cache , temp);
        free(temp);
        cache->count--;
    }
    node = malloc(sizeof(Node));
    if(!node) return;
    node->key = key;
    strcpy(node->data , value);
    node->prev = NULL;
    node->next = NULL;
    node->hashNext = NULL;
    insertFront(cache , node);
    insertHash(cache , node);
    cache->count++;
}

void freeLRU(LRUCache* cache){
    Node* temp = cache->head;
    while(temp != NULL){
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    free(cache);
}

void getLine(char str[] , int size){
    fgets(str , size , stdin);
    str[strcspn(str , "\n")] = '\0';
}

int main(){
    LRUCache* cache = NULL;
    char line[150];
    char command[20];
    char data[DATA_LEN];
    int capacity , key;
    while(1){
        getLine(line , sizeof(line));
        if(sscanf(line , "%19s" , command) != 1)    continue;
        if(strcmp(command , "createCache") == 0){
            if(sscanf(line , "%*s %d" , &capacity) != 1)    continue;
            if(cache) freeLRU(cache);
            cache = createCache(capacity);
            if(!cache){
                printf("Invalid capacity.\n");
                return 1;
            }
        }else if (strcmp(command, "put") == 0){
            if (sscanf(line, "%*s %d %99s", &key , data) != 2)  continue;
            if (cache != NULL)  put(cache, key, data);
        }else if (strcmp(command, "get") == 0){
            if (sscanf(line, "%*s %d", &key) != 1)  continue;
            if (cache != NULL){
                char* result = get(cache, key);
                printf("%s\n" , result != NULL ? result : "NULL");
            }
            else    printf("NULL\n");
        }else if (strcmp(command, "exit") == 0) break;
        else printf("Invalid Commands.\n");
    }
    if(cache)   freeLRU(cache);
    return 0; 
}