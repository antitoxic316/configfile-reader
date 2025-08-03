#ifndef HASHMAP_H_
#define HASHMAP_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_LOAD_FACTOR 0.7
#define ELEM_REMOVED (void*)-1

typedef struct Item_ Item;
typedef struct HashMap_ HashMap;

struct Item_ {
  char *key;
  void *obj;
};

struct HashMap_ {
  Item **bucket;
  size_t bucket_size;
  uint32_t item_cnt;
};

//bad
static int hash_string(char *str, size_t bucket_size){
  int v = 0;
  while(*str != '\0'){
    v += (uint8_t)(*str);
    str++;
  }

  return v % bucket_size;
}

//TODO: IMPLEMENT THE INDEX ROUNDING AT THE END

HashMap *hashmap_new(size_t bucket_size);
void hashmap_insert(HashMap *hm, char *key, void *item);
void hashmap_remove(HashMap *hm, char *key);
void *hashmap_get(HashMap *hm, char *key);
void hashmap_free(HashMap *hm);


HashMap *hashmap_new(size_t bucket_size){
  HashMap *self;

  self = malloc(sizeof(HashMap));

  self->bucket_size = bucket_size;
  self->bucket = malloc(bucket_size * sizeof(Item*));
  for(int i = 0; i < bucket_size; i++){
    Item *item = malloc(sizeof(Item));
    item->obj = NULL;
    item->key = NULL;
    self->bucket[i] = item; 
  }

  return self;
}

//data is owned by the caller
void hashmap_insert(HashMap *hm, char *key, void *item){
  int i = hash_string(key, hm->bucket_size);
  
  if(hm->bucket[i]->obj == NULL || strcmp(hm->bucket[i]->key, key)){
    hm->bucket[i]->obj = item;
    hm->bucket[i]->key = key;
    return;
  }

  if(hm->item_cnt > MAX_LOAD_FACTOR * hm->bucket_size){ //TODO check for small bucket sizes(1,2 etc0)
    hm->bucket_size *= 2; //TODO check for integer overflow
    hm->bucket = realloc(hm->bucket, hm->bucket_size * sizeof(Item));
    hm->bucket = memset(hm->bucket+(hm->bucket_size/2), NULL, (hm->bucket_size/2));
  }

  //linear probing
  while(hm->bucket[i]->obj != NULL || !strcmp(hm->bucket[i]->key, key)){
    i++;
  }
  hm->bucket[i]->obj = item;
  hm->bucket[i]->key = key;
  //TODO implement quadratic probing
}

void hashmap_remove(HashMap *hm, char *key){
  int i = hash_string(key, hm->bucket_size);

  if(hm->bucket[i]->obj == NULL){
    return;
  }
  while(!strcmp(hm->bucket[i]->key, key)){
    i++;
    if(i == hm->bucket_size-1){
      i %= hm->bucket_size-1;
    }
  }
  hm->bucket[i]->obj = ELEM_REMOVED;
}

void *hashmap_get(HashMap *hm, char *key){
  int i = hash_string(key, hm->bucket_size);

  while(!strcmp(hm->bucket[i]->key, key) || hm->bucket[i]->obj == NULL){
    i++;
    if(i == hm->bucket_size-1){
      i %= hm->bucket_size-1;
    }
  }

  return hm->bucket[i]->obj; //TODO make possible to make indecies circular
}

void hashmap_free(HashMap *hm){
  for(int i = 0; i < hm->bucket_size; i++){
    free(hm->bucket[i]);
  }
  free(hm->bucket);
  free(hm);
}

#endif