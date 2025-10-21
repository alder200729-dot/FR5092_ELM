/*
 * Copyright (c) 2007-2022 Cadence Design Systems, Inc.
 * 
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included
 * in all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */


/*****************************************************************************/
/*                                                                           */
/*                            Audio Standards                                */
/*                                                                           */
/*                                                                           */
/*****************************************************************************/

/*****************************************************************************/
/*                                                                           */
/*  File Name        : xa_ctenhaacplus_enc_config_params.h                   */
/*                                                                           */
/*  Description      : Configuration parameters list                         */
/*                                                                           */
/*  List of Functions: None                                                  */
/*                                                                           */
/*  Issues / Problems: None                                                  */
/*                                                                           */
/*  Revision History :                                                       */
/*                                                                           */
/*        DD MM YYYY       Author                Changes                     */
/*                                                                           */
/*****************************************************************************/

#ifndef __XA_AAC_ENC_CONFIG_PARAMS_H__
#define __XA_AAC_ENC_CONFIG_PARAMS_H__

/* aac_enc-specific configuration parameters */
enum xa_config_param_aac_enc {
  XA_AACENC_CONFIG_PARAM_SAMP_FREQ = 0,
  XA_AACENC_CONFIG_PARAM_NUM_CHANNELS = 1,
  XA_AACENC_CONFIG_PARAM_BITRATE = 2,
  XA_AACENC_CONFIG_PARAM_CHMODE = 3,
  XA_AACENC_CONFIG_PARAM_AAC_CLASSIC = 4,
  XA_AACENC_CONFIG_PARAM_USE_SPEECH_CONF = 5,
  XA_AACENC_CONFIG_PARAM_PCM_WDSZ = 6,
  XA_AACENC_CONFIG_PARAM_USE_ADIF = 7,
  XA_AACENC_CONFIG_PARAM_USE_CRC = 8,
  XA_AACENC_CONFIG_PARAM_USE_STEREO_PRE_PRO = 9,
  XA_AACENC_CONFIG_PARAM_QUALITY_LEVEL = 10,
  XA_AACENC_CONFIG_PARAM_USE_PNS = 11,
  XA_AACENC_CONFIG_PARAM_USE_TNS = 12,
  XA_AACENC_CONFIG_PARAM_SBR_ACTIVE = 13
};

/* commands */
#include "xa_apicmd_standards.h"

/* aac_enc-specific commands */
/* (none) */

/* aac_enc-specific command types */
/* (none) */

/* error codes */
#include "xa_error_standards.h"

#define XA_CODEC_AAC_ENC   4

/* aac_enc-specific error codes */
/*****************************************************************************/
/* Class 0: API Errors                                                       */
/*****************************************************************************/
/* Nonfatal Errors */
enum xa_error_nonfatal_api_aac_enc {
    XA_AACENC_API_NONFATAL_CRC_DEACTIVATED       = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_api, XA_CODEC_AAC_ENC, 0),
    XA_AACENC_API_NONFATAL_AACPLUS_NOT_AVAIL     = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_api, XA_CODEC_AAC_ENC, 1),
    XA_AACENC_API_NONFATAL_SBR_INIT_OUT_OF_BOUND = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_api, XA_CODEC_AAC_ENC, 2),
    XA_AACENC_API_NONFATAL_CHMODE_NOT_ALLOWED    = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_api, XA_CODEC_AAC_ENC, 3)
};

/* Fatal Errors */
enum xa_error_fatal_api_aac_enc {
    XA_AACENC_API_FATAL_DNSAMP_INIT_FAILED = XA_ERROR_CODE(xa_severity_fatal, xa_class_api, XA_CODEC_AAC_ENC, 4), /* This error is now deprecated */
    XA_AACENC_API_FATAL_AAC_INIT_FAILED    = XA_ERROR_CODE(xa_severity_fatal, xa_class_api, XA_CODEC_AAC_ENC, 5)
};

/*****************************************************************************/
/* Class 1: Configuration Errors                                             */
/*****************************************************************************/
/* Nonfatal Errors */
enum xa_error_nonfatal_config_aac_enc {
  XA_AACENC_CONFIG_NONFATAL_PNS_NOT_ENABLED = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_config, XA_CODEC_AAC_ENC, 0)
};

/* Fatal Errors */
enum xa_error_fatal_config_aac_enc {
    XA_AACENC_CONFIG_FATAL_BITRATE            = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 0),
    XA_AACENC_CONFIG_FATAL_CHMODE             = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 1),
    XA_AACENC_CONFIG_FATAL_AAC_CLASSIC        = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 2),
    XA_AACENC_CONFIG_FATAL_USE_SPEECH_CONF    = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 3),
    XA_AACENC_CONFIG_FATAL_USE_ADIF           = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 4),
    XA_AACENC_CONFIG_FATAL_USE_CRC            = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 5),
    XA_AACENC_CONFIG_FATAL_USE_STEREO_PRE_PRO = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 6),
    XA_AACENC_CONFIG_FATAL_QUALITY_LEVEL      = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 7),
    XA_AACENC_CONFIG_FATAL_USE_PNS            = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 8),
    XA_AACENC_CONFIG_FATAL_USE_TNS            = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 9),
    XA_AACENC_CONFIG_FATAL_SAMP_FREQ          = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 10),
    XA_AACENC_CONFIG_FATAL_NUM_CHANNELS       = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 11),
    XA_AACENC_CONFIG_FATAL_PCM_WDSZ           = XA_ERROR_CODE(xa_severity_fatal, xa_class_config, XA_CODEC_AAC_ENC, 12)
};

/*****************************************************************************/
/* Class 2: Execution Class Errors                                           */
/*****************************************************************************/
/* Nonfatal Errors */
enum xa_error_nonfatal_execute_aac_enc {
    XA_AACENC_EXECUTE_NONFATAL_NEED_MORE = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_execute, XA_CODEC_AAC_ENC, 0),
    XA_AACENC_EXECUTE_NONFATAL_INSUFFICIENT_LAST_FRAME = XA_ERROR_CODE(xa_severity_nonfatal, xa_class_execute, XA_CODEC_AAC_ENC, 1)
};

/* Fatal Errors */
enum xa_error_fatal_execute_aac_enc {
    XA_AACENC_EXECUTE_FATAL_INIT_NOT_DONE = XA_ERROR_CODE(xa_severity_fatal, xa_class_execute, XA_CODEC_AAC_ENC, 0)
};

#include "xa_type_def.h"

#if defined(__cplusplus)
extern "C" {
#endif /* __cplusplus */
xa_codec_func_t xa_aac_enc;
#if defined(__cplusplus)
}
#endif /* __cplusplus */
#endif /* __XA_AAC_ENC_CONFIG_PARAMS_H__ */
