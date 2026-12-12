/*
   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

#include <stdio.h>

#include "esp_log.h"
#include "esp_pm.h"

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#include "app_priv.h"

#if CONFIG_PM_ENABLE

#define LIGHT_EXAMPLE_MAX_CPU_FREQ_MHZ (80)
#define LIGHT_EXAMPLE_MIN_CPU_FREQ_MHZ (10)

static const char *TAG = "app-pm";
static bool g_pm_lock_acquired = false;
static esp_pm_lock_handle_t g_pm_apb_lock = NULL;

/* Mutex bảo vệ g_pm_lock_acquired: acquire/release được gọi từ nhiều task
 * (effect_task, task RainMaker, nút nhấn...). Không có mutex thì 2 task có thể
 * cùng release -> esp_pm_lock_release lỗi -> abort() -> chip reboot. */
static SemaphoreHandle_t g_pm_mutex = NULL;

esp_err_t app_pm_init()
{
#if CONFIG_PM_ENABLE
    // Configure dynamic frequency scaling:
    // maximum and minimum frequencies are set in sdkconfig,
    // automatic light sleep is enabled if tickless idle support is enabled.
#if CONFIG_IDF_TARGET_ESP32
    esp_pm_config_esp32_t pm_config = {
#elif CONFIG_IDF_TARGET_ESP32S2
    esp_pm_config_esp32s2_t pm_config = {
#elif CONFIG_IDF_TARGET_ESP32C3
    esp_pm_config_esp32c3_t pm_config = {
#endif
            .max_freq_mhz = LIGHT_EXAMPLE_MAX_CPU_FREQ_MHZ,
            .min_freq_mhz = LIGHT_EXAMPLE_MIN_CPU_FREQ_MHZ,
#if CONFIG_FREERTOS_USE_TICKLESS_IDLE
            .light_sleep_enable = true
#endif
    };
    ESP_ERROR_CHECK( esp_pm_configure(&pm_config) );
#endif // CONFIG_PM_ENABLE

    if (g_pm_mutex == NULL) {
        g_pm_mutex = xSemaphoreCreateMutex();
        if (g_pm_mutex == NULL) {
            ESP_LOGE(TAG, "create pm mutex failed");
            return ESP_ERR_NO_MEM;
        }
    }

    if (g_pm_apb_lock == NULL) {
        if (esp_pm_lock_create(ESP_PM_APB_FREQ_MAX, 0, "l_apb", &g_pm_apb_lock) != ESP_OK) {
            ESP_LOGE(TAG, "esp pm lock l_apb create failed");
            g_pm_apb_lock = NULL;
            return ESP_FAIL;
        }
    }

    return ESP_OK;
}

esp_err_t app_pm_lock_acquire()
{
    if (g_pm_apb_lock == NULL || g_pm_mutex == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = ESP_OK;
    xSemaphoreTake(g_pm_mutex, portMAX_DELAY);
    if (!g_pm_lock_acquired) {
        err = esp_pm_lock_acquire(g_pm_apb_lock);
        if (err == ESP_OK) {
            g_pm_lock_acquired = true;
        } else {
            ESP_LOGW(TAG, "pm lock acquire failed: %s", esp_err_to_name(err));
        }
    }
    xSemaphoreGive(g_pm_mutex);
    return err;
}

esp_err_t app_pm_lock_release()
{
    if (g_pm_apb_lock == NULL || g_pm_mutex == NULL) {
        return ESP_ERR_INVALID_STATE;
    }

    esp_err_t err = ESP_OK;
    xSemaphoreTake(g_pm_mutex, portMAX_DELAY);
    if (g_pm_lock_acquired) {
        err = esp_pm_lock_release(g_pm_apb_lock);
        if (err == ESP_OK) {
            g_pm_lock_acquired = false;
        } else {
            ESP_LOGW(TAG, "pm lock release failed: %s", esp_err_to_name(err));
        }
    }
    xSemaphoreGive(g_pm_mutex);
    return err;
}

#else

esp_err_t app_pm_init()
{
    return ESP_FAIL;
}

esp_err_t app_pm_lock_acquire()
{
    return ESP_FAIL;
}

esp_err_t app_pm_lock_release()
{
    return ESP_FAIL;
}

#endif // CONFIG_PM_ENABLE