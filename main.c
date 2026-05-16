#include <stdio.h>
#include <string.h>
#include "minheap.h"
#include "huffman.h"
int main(int argc,char* argv[])
{
    if(argc!=4){
        printf("Usage:\n");
        printf("./myzip -c input.txt output.huf\n");
        printf("./myzip -d output.huf output.txt\n");
        return 0;
    }
    if(strcmp(argv[1],"-c")==0){
        compress(argv[2],argv[3]);
        printf("compress bingo! %s -> %s\n",argv[2],argv[3]);
    }
    if(strcmp(argv[1],"-d")==0){
        decompress(argv[2],argv[3]);
        printf("decompress bingo! %s -> %s\n",argv[2],argv[3]);
    }
    return 0;
}