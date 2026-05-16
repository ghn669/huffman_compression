#include"minheap.h"
#include<stdlib.h>
struct Minheap{
    void** arr;
    int size;
    int capacity;
    int (*cmp) (const void*,const void*);
};
static void swap(void** a,void** b)
{
    void *temp = *a;
    *a = *b;
    *b = temp;
}
static void adjust_up(Minheap* minheap,int idx)
{
    while(idx>0){
        int parent = (idx-1)/2;
        if(minheap->cmp(minheap->arr[idx],minheap->arr[parent])<0){
            swap(&minheap->arr[idx],&minheap->arr[parent]);
            idx = parent;
        }
        else{
            break;
        }
    }
}
static void adjust_down(Minheap* minheap,int idx)
{
    while(1){
        int left = idx*2+1;
        int right = idx*2+2;
        int minIdx = idx;
        if(left<minheap->size&&minheap->cmp(minheap->arr[left],minheap->arr[minIdx])<0){
            minIdx = left;
        }
        if(right<minheap->size&&minheap->cmp(minheap->arr[right],minheap->arr[minIdx])<0){
            minIdx = right;
        }
        if(idx == minIdx){
            break;
        }
        swap(&minheap->arr[idx],&minheap->arr[minIdx]);
        idx = minIdx;
    }
}
Minheap* minheapCreate(int capacity,int (*cmp) (const void*,const void*))
{
    Minheap* minheap = (Minheap*)malloc(sizeof(Minheap));
    minheap->arr = (void**)malloc(sizeof(void*)*capacity);
    minheap->size = 0;
    minheap->capacity = capacity;
    minheap->cmp = cmp;
    return minheap;
}
int minheap_push(Minheap* minheap,void* data)
{
    if(!minheap||minheap->size>=minheap->capacity){
        return 0;
    }
    minheap->arr[minheap->size] = data;
    adjust_up(minheap,minheap->size);
    minheap->size++;
    return 1;
}
void* minheap_pop(Minheap* minheap)
{
    if(!minheap||minheap->size==0){
        return NULL;
    }
    void* top = minheap->arr[0];
    minheap->arr[0] = minheap->arr[minheap->size-1];
    minheap->size--;
    adjust_down(minheap,0);
    return top;
}
void* minheap_top(Minheap* minheap)
{
    if(!minheap||minheap->size==0){
        return NULL;
    }
    return minheap->arr[0];
}
int minheap_size(Minheap* minheap)
{
    return minheap?minheap->size:0;
}
int minheap_empty(Minheap* minheap)
{
    return minheap_size(minheap)==0;
}
void minheap_destroy(Minheap* minheap)
{
    if(!minheap){
        return;
    }
    free(minheap->arr);
    free(minheap);
}