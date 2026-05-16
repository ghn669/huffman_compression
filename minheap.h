#ifndef MINHEAP_H
#define MINHEAP_H
typedef struct Minheap Minheap;

Minheap* minheapCreate(int capacity,int (*cmp) (const void*,const void*));

int minheap_push(Minheap* minheap,void* data);
void* minheap_pop(Minheap* minheap);
void* minheap_top(Minheap* minheap);

int minheap_size(Minheap* minheap);

int minheap_empty(Minheap* minheap);

void minheap_destroy(Minheap* minheap);

#endif