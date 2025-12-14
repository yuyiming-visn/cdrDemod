#include "draDecoder.h"
#include "wavFile.h"
#include "ts.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define DEFAULT_BLOCK_SIZE  160


int main(int argc, char *argv[]) 
{
    const char *draFileName = "test16.dra";
    const char *tsFileName = "test16.ts";
    int block_size = DEFAULT_BLOCK_SIZE;

    for (int i = 1; i < argc; i++) 
    {
        if (strcmp(argv[i], "-i") == 0)
        {
            if (i + 1 < argc)
            {
                draFileName = argv[++i];
            }
            else
            {
                fprintf(stderr, "错误: -i 选项后缺少输入文件名。\n");
                return 1;
            }
        } 
        else if (strcmp(argv[i], "-o") == 0)
        {
            if (i + 1 < argc)
            {
                tsFileName = argv[++i];
            } 
            else
            {
                fprintf(stderr, "错误: -o 选项后缺少输出文件名。\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "-b") == 0)
        {
            if (i + 1 < argc)
            {
                block_size = atoi(argv[++i]);
                if (block_size <= 0)
                {
                    fprintf(stderr, "错误: 块大小必须为正整数。\n");
                    return 1;
                }
            }
            else
            {
                fprintf(stderr, "错误: -b 选项后缺少块大小参数。\n");
                return 1;
            }
        } 
        else
        {
            fprintf(stderr, "错误: 未知选项 '%s'。\n", argv[i]);
            return 1;
        }
    }

    printf("DRA file: %s\n", draFileName);
    printf("TS  file: %s\n", tsFileName);
    printf("Block Size: %d\n", block_size);

    FILE* draFile = fopen(draFileName, "rb");
    unsigned char *dra_buffer = malloc(sizeof(unsigned char) * block_size);

    tsHandle tsHandle = ts_Init ();
    FILE* tsFile = fopen(tsFileName, "wb");
    ts_byte *ts_buffer = malloc(sizeof(unsigned char) * TS_BLOCK_SIZE);

    int tsFileSize, tsSize, readSize;

    int id=0;
    tsSize = ts_GenPAT (tsHandle, ts_buffer);
    tsFileSize = fwrite(ts_buffer, sizeof(ts_byte), TS_BLOCK_SIZE, tsFile);

    tsSize = ts_GenPMT (tsHandle, id, ts_buffer);
    tsFileSize = fwrite(ts_buffer, sizeof(ts_byte), TS_BLOCK_SIZE, tsFile);

    int i=0;
    while (1)
    {
        readSize = fread(dra_buffer, sizeof(unsigned char), block_size, draFile);
        if (readSize != block_size)
            break;

        tsSize = ts_GenES (tsHandle, id, dra_buffer, block_size, ts_buffer);
        tsFileSize = fwrite(ts_buffer, sizeof(ts_byte), TS_BLOCK_SIZE, tsFile);
  
        printf("%d,  %d,  %d,  %d\r\n", i, readSize, tsSize, tsFileSize);
        i++;
    }
 
    fclose (tsFile);
    free(ts_buffer);

    fclose(draFile);
    free(dra_buffer);

    printf("all done.");
    scanf("");
    return 0;

}