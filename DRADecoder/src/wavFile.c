#include "wavFile.h"

#include <stdio.h>
#include <stdlib.h>

#define WAVEFILE_HEADER_QUANTUM  44
#define AudioRawSampleRate    48000
#define AudioBitsPerSample    16
#define AudioNumberOfChannels 1

typedef struct WaveHeader
{
    char FileID[4];      
    int  FileSize;               
    char WaveID[4] ;     
    
    char FormatID[4];             
    int FormatSize;               
    short FormatTag;           
    short Channels;             
    int SamplesPerSec;            
    int AvgBytesPerSec;       
    short BlockAlign;           
    short BitsPerSample;       

    char DataID[4] ;      
    int  DataSize;       

} WaveHeader;

typedef struct WaveHandle
{
    WaveHeader *header;
    FILE *file;
    int numberOfSamples;
} WaveHandle;

static void wav_WriteFileHeader(WaveHeader *header,  FILE *file)
{
    fseek(file, 0, SEEK_SET);
    fwrite(header, sizeof(WaveHeader), 1, file);
   return;
}

static WaveHeader* wav_ReadFileHeader(FILE *file)
{
    WaveHeader *header = (WaveHeader*)malloc(sizeof(WaveHeader));
    fseek(file, 0, SEEK_SET);
    fread(header, sizeof(WaveHeader), 1, file);
    return header;
}

static void wav_UpdateHeader(WaveHeader *header, int numberOfSamples, int channeles, int sampleRate, int bits)
{
    header->DataID[0] = 'd';
    header->DataID[1] = 'a';
    header->DataID[2] = 't';
    header->DataID[3] = 'a';
    header->DataSize = numberOfSamples * bits / 8;

    header->FormatID[0] = 'f';
    header->FormatID[1] = 'm';
    header->FormatID[2] = 't';
    header->FormatID[3] = ' ';
    header->FormatSize = 16;
    header->FormatTag = 1;
    header->Channels = channeles;
    header->SamplesPerSec = sampleRate;
    header->AvgBytesPerSec = sampleRate * channeles * bits / 8;
    header->BlockAlign = (short)(channeles * bits / 8);
    header->BitsPerSample = bits;

    header->FileID[0] = 'R';
    header->FileID[1] = 'I';
    header->FileID[2] = 'F';
    header->FileID[3] = 'F';
    header->FileSize = header->DataSize + 4 + 4;      
    header->FileSize += (header->FormatSize + 4 + 4);     
    header->FileSize += 4;    
    header->WaveID[0] = 'W';
    header->WaveID[1] = 'A';
    header->WaveID[2] = 'V';
    header->WaveID[3] = 'E';

    return;
}

void wav_SetChannels (wavHandle handle, int channels)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    _handle->header->Channels = channels;
}

void wav_SetSampleRate (wavHandle handle, int samplerate)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    _handle->header->SamplesPerSec = samplerate;
}

void wav_SetSampleBits (wavHandle handle, int samplebits)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    _handle->header->BitsPerSample = samplebits;
}

void wav_SetSampleNumber_Internal (wavHandle handle, int sampleNumber)
{
    WaveHandle *_handle = (WaveHandle*)handle;
     _handle->numberOfSamples = sampleNumber;
}

int wav_GetChannels (wavHandle handle)
{
    WaveHandle *_handle = (WaveHandle*)handle;    
    return _handle->header->Channels;
}

int wav_GetSampleRate (wavHandle handle)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    return _handle->header->SamplesPerSec;
}

int wav_GetSampleBits (wavHandle handle)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    return _handle->header->BitsPerSample;
}

wavHandle wav_OpenWaveFile (const char *filename)
{
    WaveHandle *_handle = (WaveHandle*) malloc(sizeof(WaveHandle));
    _handle->file = fopen(filename, "rb+");
    _handle->header = wav_ReadFileHeader(_handle->file);
    _handle->numberOfSamples = _handle->header->DataSize / _handle->header->BitsPerSample * 8;
    return (wavHandle)_handle;
}

wavHandle wav_CreateFile (const char *filename, int channels, int samplerate, int samplebits)
{
    WaveHandle *_handle = (WaveHandle*) malloc(sizeof(WaveHandle));
    _handle->file = fopen(filename, "wb");
    _handle->header = (WaveHeader*)malloc(sizeof(WaveHeader));
    wav_UpdateHeader (_handle->header, 0, channels, samplerate, samplebits);
    wav_WriteFileHeader (_handle->header, _handle->file);
    _handle->numberOfSamples = 0;
    return (wavHandle)_handle;
}

void wav_CloseFile (wavHandle handle)
{
    WaveHandle *_handle = (WaveHandle*)handle;
    wav_UpdateHeader (_handle->header, _handle->numberOfSamples, _handle->header->Channels, _handle->header->SamplesPerSec, _handle->header->BitsPerSample);
    wav_WriteFileHeader (_handle->header, _handle->file);
    fclose(_handle->file);
    free(_handle->header);
    free(_handle);
}

int wav_WriteShort(wavHandle handle, short *data, int samples)
{
    int nmemb;
    WaveHandle *_handle = (WaveHandle*)handle;
    _handle->numberOfSamples += samples;
    nmemb = fwrite(data, sizeof(short), samples, _handle->file);
    return nmemb;
}

int wav_WriteByte(wavHandle handle, char *data, int samples)
{
    int nmemb;
    WaveHandle *_handle = (WaveHandle*)handle;
    _handle->numberOfSamples += samples;
    nmemb = fwrite(data, sizeof(short), samples, _handle->file);
    return nmemb;
}

int wav_ReadShort(wavHandle handle, short *buffer, int samples)
{
    int nmemb;
    WaveHandle *_handle = (WaveHandle*)handle;
    nmemb = fread(buffer, sizeof(short), samples, _handle->file);
    return nmemb;
}

int wav_ReadByte(wavHandle handle, char *buffer, int samples)
{
    int nmemb;
    WaveHandle *_handle = (WaveHandle*)handle;
    nmemb = fread(buffer, sizeof(char), samples, _handle->file);
    return nmemb;
}

int wav_Seek(wavHandle handle, int offset, int origin)
{
    int error;
    WaveHandle *_handle = (WaveHandle*)handle;
    if (origin == SEEK_SET)
    {
        offset = WAVEFILE_HEADER_QUANTUM + offset * _handle->header->BitsPerSample / 8;
    } 
    else
    {
        offset +=  offset * _handle->header->BitsPerSample / 8;
    }

    error = fseek(_handle->file, offset, origin);
    return error;
}



