#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include "minheap.h"
#include "huffman.h"
int cmp_huff(const void* a,const void* b)
{
    return ((Huffman*)a)->freq-((Huffman*)b)->freq;
}
Huffman* createNode(unsigned char c,int freq)
{
    Huffman* node = (Huffman*)malloc(sizeof(Huffman));
    if(!node){
        return NULL;
    }
    node->c = c;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}
Huffman* buildHuffman(int freq[])
{
    Minheap* minheap = minheapCreate(256,cmp_huff);
    for(int i=0;i<256;i++){
        if(freq[i]>0){
            Huffman* node = createNode((unsigned char)i,freq[i]);
            minheap_push(minheap,node);
        }
    }
    while(minheap_size(minheap)>1){
        Huffman* left = minheap_pop(minheap);
        Huffman* right = minheap_pop(minheap);
        Huffman* parent = createNode(0,left->freq+right->freq);
        parent->left = left;
        parent->right = right;
        minheap_push(minheap,parent);
    }
    Huffman* root = minheap_pop(minheap);
    minheap_destroy(minheap);
    return root;
}
void count_freq(FILE* fp,int freq[256])
{
    unsigned char c;
    while(fread(&c,1,1,fp)==1){
        freq[c]++;
    }
}
void get_huff_code(Huffman* root,char code[],int idx,char huff_code[][50])
{
    if(!root){
        return;
    }
    if(!root->left&&!root->right){
        code[idx] = '\0';
        strcpy(huff_code[root->c],code);
        return;
    }
    code[idx] = '0';
    get_huff_code(root->left,code,idx+1,huff_code);
    code[idx] = '1';
    get_huff_code(root->right,code,idx+1,huff_code);
}
void compress(const char* in_filename,const char* out_filename)
{
    FILE* in = fopen(in_filename,"rb");
    FILE* out = fopen(out_filename,"wb");
    if(!in||!out){
        return;
    }
    int freq[256]={0};
    count_freq(in,freq);
    rewind(in);
    Huffman *root = buildHuffman(freq);
    char huff_code[256][50]={0};
    char code[50];
    get_huff_code(root,code,0,huff_code);

    fwrite(freq,sizeof(int),256,out);

    unsigned char bit_buf = 0;
    int bit_cnt = 0;
    unsigned char c;
    while(fread(&c,1,1,in)==1){
        char*s = huff_code[c];
        for(int i=0;s[i]!='\0';i++){
            bit_buf = (bit_buf<<1)|(s[i]-'0');
            bit_cnt++;
            if(bit_cnt==8){
                fwrite(&bit_buf,1,1,out);
                bit_buf = 0;
                bit_cnt = 0;
            }
        }
    }
    if(bit_cnt>0){
        bit_buf <<=(8-bit_cnt);
        fwrite(&bit_buf,1,1,out);
    }
    fclose(in);
    fclose(out);
}
void decompress(const char* in_filename,const char* out_filename)
{
    FILE* in = fopen(in_filename,"rb");
    FILE* out = fopen(out_filename,"wb");
    int freq[256] = {0};
    fread(freq,sizeof(int),256,in);
    Huffman* root = buildHuffman(freq);
    Huffman* cur = root;
    unsigned char byte;
    while(fread(&byte,1,1,in)==1){
        for(int i=7;i>=0;i--){
            int bit = (byte>>i)&1;
            if(bit == 0){
                cur = cur->left;
            }
            else{
                cur = cur->right;
            }
            if(!cur->left&&!cur->right){
                fwrite(&cur->c,1,1,out);
                cur = root;
            }
        }
    }
    fclose(in);
    fclose(out);
}
