#include "wavFile.h"

#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

long long get_file_size(const char *filename) {
    struct stat st;
    if (stat(filename, &st) == -1) {
        perror("获取文件大小失败");
        return -1;
    }
    return (long long)st.st_size;   
}


int main(int argc, char *argv[]) 
{
    const char *fileName = "iq_2025_0514_222044_fr_103100000_sa_816000.wav";

    for (int i = 1; i < argc; i++) 
    {
        if (strcmp(argv[i], "-i") == 0)
        {
            if (i + 1 < argc)
            {
                fileName = argv[++i];
            }
            else
            {
                fprintf(stderr, "错误: -i 选项后缺少输入文件名。\n");
                return 1;
            }
        } 
        else
        {
            fprintf(stderr, "错误: 未知选项 '%s'。\n", argv[i]);
            return 1;
        }
    }

    printf("Input : %s\n", fileName);


    int fileSize = (int)get_file_size(fileName);
    

    wavHandle* inputWav = wav_OpenWaveFile(fileName);
    int sampleRate = wav_GetSampleRate(inputWav);
    int channels = wav_GetChannels(inputWav);
    int bitsPerSample = wav_GetSampleBits(inputWav);

    int sampleNum = (fileSize-44) / bitsPerSample;  

    wav_SetSampleNumber_Internal(inputWav, sampleNum);

    wav_CloseFile(inputWav);

    
    return 0;

}