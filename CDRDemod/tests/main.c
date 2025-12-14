#include "cdrDemod.h"

#include <draDecoder.h>
#include <wavFile.h>

#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define DRA_PROGRAME 3
#define IQ_SIZE      130560  

#define EN_DRA       1

int main(int argc, char *argv[])
{
    clock_t start, end;
    double cpu_time_used;
    int error = 0;

    cdrDemodHandle cdrDemod = CDRDemodulation_Init();
    char iqFileName[] = "C:\\temp\\bak\\vlc-3.0.4\\Test Data\\2025_0409_Freq94M_Sa 816k.bin";
    char draFileName[] = "cdr.dra";
    draDecoderHandle draDecoder [DRA_PROGRAME];
    wavHandle pcmFile[DRA_PROGRAME];
    char *waveFileName[DRA_PROGRAME] = {"ch0.wav","ch1.wav", "ch2.wav"};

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
    
        start = clock();

        error = CDRDemodulation_Process(cdrDemod, iq_buffer, IQ_SIZE);

        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

#if EN_DRA
        if (! error)
        {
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
                        wav_WriteShort(pcmFile[j], temp_waveBuffer, temp_wavLength);
                    }
                
                    printf("%d, %d, %d, %d\r\n", i, j, temp_draLength, temp_wavLength);
                }
            }
        }
#endif

        i++;
    }

    for (int k = 0; k < DRA_PROGRAME; k++)
    {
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
