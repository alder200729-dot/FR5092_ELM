/*
 * cvsd_encoder.h
 *
 *  Created on: 2022-4-21
 *      Author: Administrator
 */

#ifndef _CVSD_ENCODER_H
#define _CVSD_ENCODER_H

#define MAX_CHAN  1 //encode channel number

#define CVSD_ENCODER_BUF_DEAL_SIZE   256

struct codec_encoder_api *cvsd_encoder_get_api(void);

#endif /* _CVSD_ENCODER_H */
