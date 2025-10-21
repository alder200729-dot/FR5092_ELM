#include <stdio.h>
#include <stdbool.h>

#include "voice_recognize.h"

#include "FreeRTOS.h"

#define kAudioSampleDurationCount       400

void main_tensorflow(void)
{
    FILE *bitInFile;
    char *bitInFileName = ".\\yes_no.pcm";

    voice_recognize_init(1000, 200, 1500, 3);

    bitInFile = fopen( bitInFileName, "rb" );
    while (1) {
        int16_t audio_data[kAudioSampleDurationCount];

        size_t in_length = fread((void *)&audio_data[0], sizeof(int16_t), kAudioSampleDurationCount, bitInFile);
        if (in_length != kAudioSampleDurationCount) {
            break;
        }

        uint32_t samples = kAudioSampleDurationCount;
        while (samples) {
            uint32_t input_samples = samples;
            int ret = voice_recognize_entity(audio_data, &input_samples);
            samples -= input_samples;
            if (ret != -1) {
                printf("CMD Type: %d, CMD Score: %d.\r\n", ret & 0xff, (ret >> 8) & 0xff);
            }
        }
    }

    voice_recognize_destroy(NULL);
}
