#include <cdrDemod.h>
#include <draDecoder.h>
#include <wavFile.h>

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define DRA_PROGRAME 3
#define IQ_SIZE      130560  

#define EN_DRA       1

int main(int argc, char *argv[])
{
    int error = 0;

    const char *iqFileName = "iq_test.bin";
    const char *draFileName = "cdr.dra";

    wavHandle pcmFile[DRA_PROGRAME];
    char *waveFileName[DRA_PROGRAME] = {"ch0.wav","ch1.wav", "ch2.wav"};


    for (int i = 1; i < argc; i++) 
    {
        if (strcmp(argv[i], "-i") == 0)
        {
            if (i + 1 < argc)
            {
                iqFileName = argv[++i];
            }
            else
            {
                fprintf(stderr, "错误: -i 选项后缺少输入文件名。\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "-dra") == 0)
        {
            if (i + 1 < argc)
            {
                draFileName = argv[++i];
            }
            else
            {
                fprintf(stderr, "错误: -dra 选项后缺少输入文件名。\n");
                return 1;
            }
        } 
        else if (strcmp(argv[i], "-o") == 0) 
        {
            i++;
            int file_count = 0;
            while (i < argc && argv[i][0] != '-') 
            {
                if (file_count < DRA_PROGRAME) 
                {
                    waveFileName[file_count] = argv[i];
                    file_count++;
                } 
                else 
                {
                    fprintf(stderr, "输出文件数量超出限制\n");
                    return 1;
                }
                i++;
            }
            i--;  
        }
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) 
        {
            printf("用法: %s [选项]\n", argv[0]);
            printf("选项:\n");
            printf("  -i <文件名>    输入 IQ 文件名\n");
            printf("  -dra <文件名>  输出 DRA 文件名\n");
            printf("  -o <文件名>    输出 WAV 文件名\n");
            printf("  -h, --help     显示帮助信息\n");
            return 0;
        }
        else
        {
            fprintf(stderr, "错误: 未知选项 '%s'。\n", argv[i]);
            return 1;
        }
    }
    printf("IQ file: %s\n", iqFileName);
    printf("DRA file: %s\n", draFileName);
    for (int i = 0; i < DRA_PROGRAME; i++) 
    {
        printf("WAV file %d: %s\n", i, waveFileName[i]);
    }

    cdrDemodHandle cdrDemod = CDRDemodulation_Init();
    draDecoderHandle draDecoder [DRA_PROGRAME];
    int temp_wavLength;
    int temp_draLength;
    cdr_byte *temp_draStream;
    short    *temp_waveBuffer;
    for (int k = 0; k < DRA_PROGRAME; k++)
    {
        draDecoder[k] = draDecoder_Init();
        pcmFile[k] = wav_CreateFile (waveFileName[k], 1, 24000, 16);
    }

    FILE* iqFile = fopen(iqFileName, "rb");
    fseek(iqFile, 65536, SEEK_SET);
    short *iq_raw =  malloc (sizeof (short) * IQ_SIZE *2);
    cdr_complex *iq_buffer = malloc(sizeof(cdr_complex) * IQ_SIZE);
    
    FILE* draFile = fopen(draFileName, "wb");
  
    fseek(iqFile, sizeof(short)*2*IQ_SIZE*16, SEEK_SET);
    int i = 0;
    while (i<1000)
    {
        int readSize = fread(iq_raw, sizeof(short)*2, IQ_SIZE, iqFile);
        if (readSize != IQ_SIZE)
            break;
        
        for (int j = 0; j < IQ_SIZE; j++)
        {
            iq_buffer[j] = iq_raw [j *2]+ iq_raw[j*2+1]*I;
        }

        error = CDRDemodulation_Process(cdrDemod, iq_buffer, IQ_SIZE);
        int bufferSize = CDRDemodulation_GetBufferSize (cdrDemod); 
        printf("iq: %d, %d, %d \r\n", i, error, bufferSize);

#if EN_DRA
        if (! error)
        {
            int channels, sampleRate;
            for (int j = 0; j < DRA_PROGRAME; j++)
            {
                temp_draStream = CDRDemodulation_GetDraStream (cdrDemod, j, &temp_draLength);
                if (temp_draLength>0)
                {
                    fwrite(temp_draStream, 1, temp_draLength, draFile);

                    error = draDecoder_Process(draDecoder[j], temp_draStream, temp_draLength);                   

                    if (!error)
                    {
                        temp_waveBuffer = draDecoder_GetAudioStream (draDecoder[j], &temp_wavLength);
                        channels = draDecoder_GetAudioChannels (draDecoder[j]);
                        sampleRate = draDecoder_GetAudioSampleRate (draDecoder[j]);
                        wav_WriteShort(pcmFile[j], temp_waveBuffer, temp_wavLength);
                    }
                
                    printf("%d, %d, %d, %d, %d, %d\r\n", i, j, temp_draLength, temp_wavLength, channels, sampleRate);
                }
            }
        }
#endif

        i++;
    }

    for (int k = 0; k < DRA_PROGRAME; k++)
    {
        int channels = draDecoder_GetAudioChannels (draDecoder[k]);
        wav_SetChannels (pcmFile[k], channels);
        wav_CloseFile (pcmFile[k]);
        
        draDecoder_Release (draDecoder[k]);
    }

    fclose(iqFile);
    free(iq_buffer);

    fclose(draFile);

    CDRDemodulation_Release (cdrDemod);

    printf("all done.");
    scanf("");
    return 0;
}
