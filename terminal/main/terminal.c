#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static uint32_t reg_x = 0;

void app_main(void)
{
    // Disable buffering on stdin and stdout
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);

    char line[128];
    int idx = 0;

    while (1) {
        int c = getchar();
        if (c < 0) {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        // Handle Enter / Return (CR or LF)
        if (c == '\r' || c == '\n') {
            line[idx] = '\0';
            idx = 0; // reset for next line

            // Process command if not empty
            if (strlen(line) > 0) {
                if (strcmp(line, "?") == 0) {
                    printf("Commands:\r\n");
                    printf("  wx <hex> : Write 32-bit hex number to register x\r\n");
                    printf("  rx       : Read register x (outputs hex value)\r\n");
                    printf("  ?        : Show this help summary\r\n");
                } else if (strncmp(line, "wx ", 3) == 0) {
                    char *endptr;
                    uint32_t val = strtoul(line + 3, &endptr, 16);
                    if (endptr != line + 3) {
                        reg_x = val;
                        printf("ok\r\n");
                    } else {
                        printf("error\r\n");
                    }
                } else if (strcmp(line, "rx") == 0) {
                    printf("%08x\r\n", (unsigned int)reg_x);
                }
                fflush(stdout);
            }
        } else {
            // Store character in line buffer without echoing
            if (idx < sizeof(line) - 1) {
                line[idx++] = (char)c;
            }
        }
    }
}
