#include "draDecoder.h"
#include "wavFile.h"
#include "ts.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int error;

    const char *draFileName  = "test16.dra";
    const char *waveFileName = "test16.wav";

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
                waveFileName = argv[++i];
            } 
            else
            {
                fprintf(stderr, "错误: -o 选项后缺少输出文件名。\n");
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
    printf("WAV file: %s\n", waveFileName);

    draDecoderHandle draHandle;
    draHandle = draDecoder_Init();
    int inputBuffersize = draDecoder_GetMaxInputDataSize(draHandle);

    FILE* draFile = fopen(draFileName, "rb");
    unsigned char *dra_buffer = malloc(sizeof(unsigned char) * inputBuffersize);

    wavHandle pcmFile = wav_CreateFile (waveFileName, 1, 24000, 16);

    int i = 0;
    while (1)
    {
        int audioLength;
        short* audioBuffer;
        inputBuffersize = draDecoder_GetMaxInputDataSize(draHandle);
        int readSize = fread(dra_buffer, sizeof(unsigned char), inputBuffersize, draFile);
        if (readSize != inputBuffersize)
            break;

        error = draDecoder_Process(draHandle, dra_buffer, inputBuffersize);

        if (!error)
        {
            audioBuffer = draDecoder_GetAudioStream (draHandle, &audioLength);
            wav_WriteShort(pcmFile, audioBuffer, audioLength);
        }

        printf("%d, %d\r\n", i, audioLength);
        i++;
    }

    int channel = draDecoder_GetAudioChannels(draHandle);    
    wav_SetChannels (pcmFile, channel);

    int sampleRate = draDecoder_GetAudioSampleRate(draHandle);
    wav_SetSampleRate (pcmFile, sampleRate);
  
    wav_CloseFile (pcmFile);

    fclose(draFile);
    free(dra_buffer);

    draDecoder_Release (draHandle);

    printf("all done.");
    scanf("");
    return 0;
}
