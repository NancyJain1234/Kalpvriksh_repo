/**
 * FILENAME: LRU_cache.c
 * DESCRIPTION: LRU Cache Implementation using HashMap and Queue
 * AUTHOR: Nancy Jain
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_LEN 100
#define HASH_BUCKETS 1009
#define MAX_LINE 150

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
    Node* hashmap[HASH_BUCKETS];
} LRUCache;

int hash(int key){
    return (unsigned int)key % HASH_BUCKETS;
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
    for(int i = 0 ; i < HASH_BUCKETS ; i++) cache->hashmap[i] = NULL;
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
    if(node == cache->head) return;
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
    if(!value || strlen(value) >= DATA_LEN){
        printf("Data too long.\n");
        return;
    }
    Node* node = searchKey(cache , key);
    if(node){
        strcpy(node->data , value);
        moveFront(cache , node);
        return;
    }
    node = malloc(sizeof(Node));
    if(!node){
        printf("Dynamic memory allocation failed.\n");
        return;
    }
    node->key = key;
    strcpy(node->data , value);
    node->prev = NULL;
    node->next = NULL;
    node->hashNext = NULL;
    if(cache->count == cache->capacity){
        Node* temp = cache->tail;
        deleteHash(cache , temp->key);
        removeNode(cache , temp);
        free(temp);
        cache->count--;
    }
    insertFront(cache , node);
    insertHash(cache , node);
    cache->count++;
}

void freeLRU(LRUCache* cache){
    if(!cache) return;
    Node* temp = cache->head;
    while(temp != NULL){
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    free(cache);
}

int getLine(char str[] , int size){
    if(fgets(str , size , stdin) == NULL)   return 0;
    char *newline = strchr(str , '\n');
    if(newline){
        *newline = '\0';
        return 1;
    }
    int ch = getchar();
    if(ch == EOF || ch == '\n') return 1;
    while((ch = getchar()) != '\n' && ch != EOF){}
    printf("Input too long.\n");
    return -1;
}

static int onlySpace(const char *s){
    while(*s){
        if(*s != ' ' && *s != '\t') return 0;
        s++;
    }
    return 1;
}

int main(){
    LRUCache* cache = NULL;
    char line[MAX_LINE];
    char command[20];
    char data[MAX_LINE];
    int capacity , key , status , consumed;
    while(1){
        status = getLine(line , sizeof(line));
        if(status == 0) break;
        if(status == -1) continue;
        if(sscanf(line , "%19s" , command) != 1)    continue;
        if(strcmp(command , "createCache") == 0){
            consumed = 0;
            if(sscanf(line , "%*s %d%n" , &capacity , &consumed) != 1 || !onlySpace(line + consumed)){
                printf("Usage: createcache <capacity>.\n");
                continue;
            }
            LRUCache *newcache = createCache(capacity);
            if(!newcache){
                printf("Invalid capacity.\n");
                continue;
            }
            if(cache)   freeLRU(cache);
            cache = newcache;
            printf("Cache created successfully.\n");
        }else if (strcmp(command, "put") == 0){
            consumed = 0;
            if (sscanf(line, "%*s %d %149s%n", &key , data , &consumed) != 2 || !onlySpace(line + consumed)){
                printf("Usage: put <key> <value>\n");
                continue;
            }
            if(!cache){
                printf("Create cache first.\n");
                continue;
            }
            put(cache, key, data);
        }else if (strcmp(command, "get") == 0){
            consumed = 0;
            if (sscanf(line, "%*s %d%n", &key , &consumed) != 1 || !onlySpace(line + consumed)){
                printf("Usage: get <key>\n");
                continue;
            }
            if (cache == NULL){
                printf("Create cache first.\n");
                continue;
            }
            char* result = get(cache, key);
            printf("%s\n" , result != NULL ? result : "NULL");
        }else if (strcmp(command, "exit") == 0) break;
        else printf("Invalid Command.\n");
    }
    if(cache)   freeLRU(cache);
    return 0; 
}