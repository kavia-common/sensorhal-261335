/*
* Copyright 2020 Comcast Cable Communications Management, LLC
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*
* SPDX-License-Identifier: Apache-2.0
*/

#ifndef __IMAGE_PROCESS_HAL_API_H__
#define __IMAGE_PROCESS_HAL_API_H__
#include "rdk_debug.h"

typedef enum
{
        IR_LED_NONE = 0,
        IR_LED_OPEN,
        IR_LED_OFF,
        IR_LED_MANUAL_ADJUST,
        IR_LED_AUTO_ADJUST
}IR_LED_ACTION;

typedef enum
{
        IR_LED_LUM_AUTO = 0,
        IR_LED_LUM_LIGHTEST,
        IR_LED_LUM_LIGHTER,
        IR_LED_LUM_NORMAL,
        IR_LED_LUM_STRONGER,
        IR_LED_LUM_STRONGEST
}IR_LED_LUM_LEVEL;

typedef enum
{
        DAY_NIGHT_SWITCH_AUTO = 0,
        DAY_NIGHT_SWITCH_SCH,
        DAY_NIGHT_SWITCH_DAY,
        DAY_NIGHT_SWITCH_NIGHT,
}DAY_NIGHT_SWITCH_METHOD;

typedef struct {
        int exposure_level_change;
        int exposure_level_value;
        int exposure_change;
        int exposure_value;
        int frequency_change;
        int frequency_value;
        int nightmode_change;
        int nightmode_value;

        int awb_change;
        int awb_value;
        int sharpness_change;
        int sharpness_value;
        int contrast_change;
        int contrast_value;
        int auto_iris_test_change;
        int auto_iris_test_value;

        int read_register_change;
        int read_register_address;
        int read_register_value;
        int write_register_change;
        int write_register_address;
        int write_register_value;
        int current_exposure_level;
} SENSOR_Internal;
/* White balance setting */
typedef struct {
	int metering_mode;
	int exposure_level;
	int anti_flicker_mode;
//	int shutter_time_max;
//	int shutter_time_min;
	int slow_shutter_enable;
} exposure_control_settings;

typedef struct {
        int enabled;
        int wb_mode;
        int wb_method;
	int wb_env;
} white_banlance_settings;


typedef struct {
	int rgb; 
	int cfa;
} _luma;


/* Error codes */
typedef enum _imgProcHalErr_t {
        HAL_FAILURE = -1,
        HAL_SUCCESS = 0,
}imgProcHalErr_t;


imgProcHalErr_t imghal_start_img_process(int hdrplus_chan_map);
imgProcHalErr_t imghal_stop_img_process();
imgProcHalErr_t imghal_set_hdr_channel(int enable);

imgProcHalErr_t imghal_enable_ae(int enable);
imgProcHalErr_t imghal_update_ae_parameter(int enable, int anti_flicker);
/**
* AE lines, shutter, gain, DC-iris, metering
*/
imgProcHalErr_t imghal_set_exposure_control_settings(exposure_control_settings* wb_settings);

/**
*  White balance settings (AWB control, WB mode, RGB gain)
*/
imgProcHalErr_t imghal_set_white_balance_settings(white_banlance_settings* wb_settings);

/**
* 
*/
imgProcHalErr_t imghal_set_image_saturation(int staturation);

/**
*
*/
imgProcHalErr_t imghal_set_image_brightness(int brightness);

/**
*
*/
imgProcHalErr_t imghal_set_image_contrast(int contrast);

/**
*
*/
imgProcHalErr_t imghal_set_image_sharpness(int sharpness);

imgProcHalErr_t imghal_enable_day_night_mode(int dayNightMode);
#ifdef AMBA
imgProcHalErr_t imghal_get_luminance_value((_luma*  luma);
#else
imgProcHalErr_t imghal_get_luminance_value(float *luminance);
#endif
imgProcHalErr_t imghal_get_white_balance_settings(white_banlance_settings* wb_settings);
imgProcHalErr_t imghal_get_exposure_control_settings(exposure_control_settings* exp_settings);
#endif 
