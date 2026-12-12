// Copyright 2020 Espressif Systems (Shanghai) Co. Ltd.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef __BOARD_ESP32C3_DEVKITC_H__
#define __BOARD_ESP32C3_DEVKITC_H__

#define LIGHT_BUTTON_GPIO          9    /* Nut BOOT: bam de chuyen hieu ung */
#define LIGHT_BUTTON_ACTIVE_LEVEL  0

/* BAI 8: khong dung light_driver (den RGB PWM) nen bo cac LIGHT_GPIO_RED/GREEN/BLUE/COLD/WARM,
 * LIGHT_FADE_PERIOD_MS, LIGHT_BLINK_PERIOD_MS, LIGHT_FREQ_HZ.
 * Cac chan dung: nut 9, LED 6, motor 3/4/5. Tranh GPIO2, 8, 9 (strapping) cho motor/LED. */

/**
 * @brief Day LED WS2815 12V (light_driver_final)
 */
#define XMAS_GPIO           6       /* chan data (qua 74AHCT125 -> 330R -> DI) */
#define XMAS_LED_COUNT      180     /* 30 LED/m x 6m. Day 60 LED/m: 360 */
#define XMAS_MAX_PERCENT    50      /* gioi han do sang de nguon va day do nong */
#define XMAS_RGB_ORDER      false   /* false = GRB. Neu sai mau doi thanh true */

/**
 * @brief Ban xoay L298N (motor_driver_final)
 *        Da doi tu GPIO0/1/2 sang GPIO3/4/5 (chan thuong, khong phai chan RTC/strapping)
 */
#define MOTOR_GPIO_EN       3       /* ENA (PWM). Thao jumper ENA tren module L298N */
#define MOTOR_GPIO_IN1      4
#define MOTOR_GPIO_IN2      5
#define MOTOR_PWM_FREQ_HZ   1000    /* ha xuong 1000Hz de motor co luc keo tot o toc do thap */
#define MOTOR_MIN_DUTY_PCT  40      /* duty thap nhat du de motor bat dau quay (qua L298N sut ~2V). Tang/giam khi test */
#define MOTOR_MAX_DUTY_PCT  100     /* duty toi da; ha xuong neu motor quay qua nhanh */

#endif /**< __BOARD_ESP32C3_DEVKITC_H__ */