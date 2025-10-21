/*
 * voice_recognize.cxx
 *
 *  Created on: 2022年7月29日
 *      Author: Administrator
 */

#include <algorithm>
#include <cstdint>
#include <iterator>

#include "tensorflow/lite/core/c/common.h"
#include "tensorflow/lite/micro/examples/micro_speech/micro_model_settings.h"
#include "tensorflow/lite/micro/examples/micro_speech/recognize_commands.h"
#include "tensorflow/lite/micro/examples/micro_speech/models/audio_preprocessor_int8_model_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/models/micro_speech_quantized_model_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/no_1000ms_audio_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/no_30ms_audio_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/noise_1000ms_audio_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/silence_1000ms_audio_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/yes_1000ms_audio_data.h"
#include "tensorflow/lite/micro/examples/micro_speech/testdata/yes_30ms_audio_data.h"
#include "tensorflow/lite/micro/micro_interpreter.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "tensorflow/lite/micro/micro_mutable_op_resolver.h"
#include "tensorflow/lite/micro/testing/micro_test.h"

#include "voice_recognize.h"

constexpr int kAudioSampleDurationCount =
    kFeatureDurationMs * kAudioSampleFrequency / 1000;
constexpr int kAudioSampleStrideCount =
    kFeatureStrideMs * kAudioSampleFrequency / 1000;

namespace {
using MicroSpeechOpResolver = tflite::MicroMutableOpResolver<4>;
using AudioPreprocessorOpResolver = tflite::MicroMutableOpResolver<18>;
using Features = int8_t[kFeatureCount][kFeatureSize];

class shadow_interpreter: public tflite::MicroInterpreter{
public:
    shadow_interpreter(const tflite::Model* model, const tflite::MicroOpResolver& op_resolver,
                       uint8_t* tensor_arena, size_t tensor_arena_size)
            :tflite::MicroInterpreter(model, op_resolver, tensor_arena, tensor_arena_size)
    {
    }

    size_t used_bytes() {
        return allocator().used_bytes();
    }
};

TfLiteStatus RegisterOps(MicroSpeechOpResolver& op_resolver) {
  TF_LITE_ENSURE_STATUS(op_resolver.AddReshape());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFullyConnected());
  TF_LITE_ENSURE_STATUS(op_resolver.AddDepthwiseConv2D());
  TF_LITE_ENSURE_STATUS(op_resolver.AddSoftmax());
  return kTfLiteOk;
}

TfLiteStatus RegisterOps(AudioPreprocessorOpResolver& op_resolver) {
  TF_LITE_ENSURE_STATUS(op_resolver.AddReshape());
  TF_LITE_ENSURE_STATUS(op_resolver.AddCast());
  TF_LITE_ENSURE_STATUS(op_resolver.AddStridedSlice());
  TF_LITE_ENSURE_STATUS(op_resolver.AddConcatenation());
  TF_LITE_ENSURE_STATUS(op_resolver.AddMul());
  TF_LITE_ENSURE_STATUS(op_resolver.AddAdd());
  TF_LITE_ENSURE_STATUS(op_resolver.AddDiv());
  TF_LITE_ENSURE_STATUS(op_resolver.AddMinimum());
  TF_LITE_ENSURE_STATUS(op_resolver.AddMaximum());
  TF_LITE_ENSURE_STATUS(op_resolver.AddWindow());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFftAutoScale());
  TF_LITE_ENSURE_STATUS(op_resolver.AddRfft());
  TF_LITE_ENSURE_STATUS(op_resolver.AddEnergy());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFilterBank());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFilterBankSquareRoot());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFilterBankSpectralSubtraction());
  TF_LITE_ENSURE_STATUS(op_resolver.AddPCAN());
  TF_LITE_ENSURE_STATUS(op_resolver.AddFilterBankLog());
  return kTfLiteOk;
}

int LoadMicroSpeechModelAndPerformInference(
    const Features& features,
    tflite::MicroInterpreter* interpreter,
    RecognizeCommands *recognizer,
    uint32_t current_time) {

  TfLiteTensor* input = interpreter->input(0);
  TfLiteTensor* output = interpreter->output(0);

  float output_scale = output->params.scale;
  int output_zero_point = output->params.zero_point;

  std::copy_n(&features[0][0], kFeatureElementCount,
              tflite::GetTensorData<int8_t>(input));
  interpreter->Invoke();

  uint8_t cmd_idx;
  uint8_t score = 0;
  bool is_new_command = false;
  recognizer->ProcessLatestResults(
                output, current_time, &cmd_idx, &score, &is_new_command);

//  // Dequantize output values
//  float category_predictions[kCategoryCount];
//  for (int i = 0; i < kCategoryCount; i++) {
//    category_predictions[i] =
//        (tflite::GetTensorData<int8_t>(output)[i] - output_zero_point) *
//        output_scale;
//    MicroPrintf("  %.4f %s", static_cast<double>(category_predictions[i]),
//                kCategoryLabels[i]);
//  }

  if (is_new_command) {
      return cmd_idx | (score << 8);
  }
  else {
      return -1;
  }

//  return kTfLiteOk;
}

TfLiteStatus GenerateSingleFeature(const int16_t* audio_data,
                                   const int audio_data_size,
                                   int8_t* feature_output,
                                   tflite::MicroInterpreter* interpreter) {
  TfLiteTensor* input = interpreter->input(0);
  TfLiteTensor* output = interpreter->output(0);

  std::copy_n(audio_data, audio_data_size,
              tflite::GetTensorData<int16_t>(input));
  interpreter->Invoke();
  std::copy_n(tflite::GetTensorData<int8_t>(output), kFeatureSize,
              feature_output);

  return kTfLiteOk;
}
}   // namespace

static AudioPreprocessorOpResolver audio_preprocess_op_resolver;
static MicroSpeechOpResolver micro_speech_op_resolver;
static tflite::MicroInterpreter *audio_preprocess_interpreter;
static tflite::MicroInterpreter *micro_speech_interpreter;
static RecognizeCommands *recognizer;
Features g_features;
constexpr size_t kArenaSize = 12*1024;  // xtensa p6
alignas(16) uint8_t g_arena[kArenaSize];
constexpr size_t kArenaSize_2 = 11*1024;  // xtensa p6
alignas(16) uint8_t g_arena_2[kArenaSize];

static uint8_t feature_index;
static int32_t current_time;

static int16_t pcm_buffer[kAudioSampleDurationCount];
static uint32_t pcm_buffer_index;

void *voice_recognize_init(int32_t average_window_duration_ms, uint8_t detection_thd, int32_t suppression_ms, int32_t minimum_count)
{
    const tflite::Model* model;
    static bool operator_added = false;

    model = tflite::GetModel(g_audio_preprocessor_int8_model_data);

    if (operator_added == false) {
        RegisterOps(audio_preprocess_op_resolver);
    }

    audio_preprocess_interpreter = new tflite::MicroInterpreter(model, audio_preprocess_op_resolver, g_arena, kArenaSize);
    audio_preprocess_interpreter->AllocateTensors();

    model = tflite::GetModel(g_micro_speech_quantized_model_data);

    if (operator_added == false) {
        RegisterOps(micro_speech_op_resolver);
    }

    micro_speech_interpreter = new tflite::MicroInterpreter(model, micro_speech_op_resolver, g_arena_2, kArenaSize_2);
    micro_speech_interpreter->AllocateTensors();

    recognizer = new RecognizeCommands(average_window_duration_ms,
                                                    detection_thd, suppression_ms, minimum_count);
    feature_index = 0;
    current_time = 0;
    pcm_buffer_index = 0;

    operator_added = true;

    return NULL;
}

void voice_recognize_destroy(void *)
{
    delete recognizer;
    delete micro_speech_interpreter;
    delete audio_preprocess_interpreter;
}

int voice_recognize_entity(const int16_t *pcm, uint32_t *_samples)
{
    uint32_t samples = *_samples;
    int ret = -1;

    if (samples) {
        uint32_t last_space = kAudioSampleDurationCount - pcm_buffer_index;
        if (samples < last_space) {
            std::copy_n(pcm, samples,
                    &pcm_buffer[pcm_buffer_index]);
            pcm_buffer_index += samples;
        }
        else {
            std::copy_n(pcm, last_space,
                    &pcm_buffer[pcm_buffer_index]);
            *_samples = last_space;
            pcm_buffer_index = 0;

            current_time += 30;
            GenerateSingleFeature(pcm_buffer, kAudioSampleDurationCount, g_features[feature_index], audio_preprocess_interpreter);

            feature_index++;
            if (feature_index == kFeatureCount) {
                ret = LoadMicroSpeechModelAndPerformInference(g_features, micro_speech_interpreter, recognizer, current_time);

                std::copy_n(&g_features[1][0], kFeatureSize * (kFeatureCount - 1),
                                &g_features[0][0]);
                feature_index--;
            }
        }
    }

    return ret;
}
