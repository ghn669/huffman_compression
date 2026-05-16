#ifndef HUFF_MAN
#define HUFF_MAN
#include<stdio.h>
typedef struct huffman{
    unsigned char c;
    int freq;
    struct huffman* left;
    struct huffman* right;
}Huffman;
Huffman* createNode(unsigned char c,int freq);
Huffman* buildHuffman(int freq[]);
void count_freq(FILE* fp,int freq[256]);
void get_huff_code(Huffman* root,char code[],int idx,char huff_code[][50]);
void compress(const char* in_filename,const char* out_filename);
void decompress(const char* in_filename,const char* out_filename);
#endif