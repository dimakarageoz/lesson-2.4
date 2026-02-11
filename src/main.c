#include <stdio.h>
#include <driver/gpio.h>
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_task_wdt.h"

#include "logs.h"

#define millis() esp_timer_get_time() / 1000

// Case 1

// static volatile bool button_pressed = false;
// static volatile int button_pressed_counter = 0;

// static void IRAM_ATTR button_isr_handler(void* arg) {
//     button_pressed = true; 
//     button_pressed_counter++;
// }

// void setup() {
//     gpio_config_t io_conf = {
//         .intr_type = GPIO_INTR_POSEDGE,
//         .mode = GPIO_MODE_INPUT,
//         .pin_bit_mask = (1ULL << GPIO_NUM_11),
//         .pull_up_en = GPIO_PULLUP_ENABLE,
//     };
//     gpio_config(&io_conf);

//     gpio_install_isr_service(0);

//     gpio_isr_handler_add(GPIO_NUM_11, button_isr_handler, NULL);
// }

// void app_main() {
//     setup();

//     writeLog("System started.");

//     while (1) {
//         if (button_pressed) {
//             writeLog("Hello! Button pressed %d times.", button_pressed_counter); // 25 pressed = 25 logs count.
            
//             button_pressed = false;
//         }

//         vTaskDelay(pdMS_TO_TICKS(10)); 
//     }
// }






// CASE 2, debounce time-based

// static volatile bool button_pressed = false;
// static volatile int button_pressed_counter = 0;
// static volatile int last_press = 0;

// static void IRAM_ATTR button_isr_handler(void* arg) {
//     button_pressed = true; 
//     last_press = millis();
// }

// void setup() {
//     gpio_config_t io_conf = {
//         .intr_type = GPIO_INTR_POSEDGE,
//         .mode = GPIO_MODE_INPUT,
//         .pin_bit_mask = (1ULL << GPIO_NUM_11),
//         .pull_up_en = GPIO_PULLUP_ENABLE,
//     };
//     gpio_config(&io_conf);

//     gpio_install_isr_service(0);

//     gpio_isr_handler_add(GPIO_NUM_11, button_isr_handler, NULL);
// }

// void app_main() {
//     setup();

//     writeLog("System started.");

//     while (1) {
//         if (button_pressed && millis() - last_press > 50) {
//             button_pressed_counter++;
        
//             writeLog("Hello! Button pressed %d times.", button_pressed_counter); // 29 pressed = 33 logs count.
            
//             button_pressed = false;
//         }

//         vTaskDelay(pdMS_TO_TICKS(10)); 
//     }
// }



// CASE 3, state-based 

// static volatile bool button_pressed = false;
// static volatile int button_pressed_counter = 0;
// static volatile int last_press = 0;

// static void IRAM_ATTR button_isr_handler(void* arg) {
//     button_pressed = true; 
//     last_press = millis();
// }

// void setup() {
    // vTaskPrioritySet(NULL, 0);
    
//     gpio_config_t io_conf = {
//         .intr_type = GPIO_INTR_POSEDGE,
//         .mode = GPIO_MODE_INPUT,
//         .pin_bit_mask = (1ULL << GPIO_NUM_11),
//         .pull_up_en = GPIO_PULLUP_ENABLE,
//     };
//     gpio_config(&io_conf);

//     gpio_install_isr_service(0);

//     gpio_isr_handler_add(GPIO_NUM_11, button_isr_handler, NULL);
// }

// void app_main() {
//     esp_task_wdt_add(NULL);

//     setup();

//     writeLog("System started.");

//     while (1) {
//         if (button_pressed && millis() - last_press > 50) {
//             if (gpio_get_level(GPIO_NUM_11) == 1) {
//                 button_pressed_counter++;
            
//                 writeLog("Hello! Button pressed %d times.", button_pressed_counter); // 40 pressed = 40 logs count.
                
//                 button_pressed = false;
//             }
//         }

        // taskYIELD();
//     }
// }





// CASE 4, Polling + debounce (без interrupts)

static volatile int button_state = 0;
static volatile int prev_button_state = 0;
static volatile int delayStart = 0;
static volatile int changeTime = 0;


static volatile int button_pressed_counter = 0;

void setup() {
    vTaskPrioritySet(NULL, 0);
    
    gpio_config_t gpio_leds_config = {
        .pin_bit_mask = (1 << GPIO_NUM_11),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&gpio_leds_config);
}

void app_main() {
    setup();

    writeLog("System started.");

    while (1) {
        button_state = gpio_get_level(GPIO_NUM_11);

        if (button_state != prev_button_state) {
            prev_button_state = button_state;
            changeTime = millis();
            delayStart = 1;
        }
        
        if (delayStart && millis() - changeTime > 50) {
            delayStart = 0;

            if (button_state) {
                button_pressed_counter++;
            
                writeLog("Hello! Button pressed %d times.", button_pressed_counter); // 46 pressed = 46 logs count.
            }
        }

        taskYIELD();
    }
}