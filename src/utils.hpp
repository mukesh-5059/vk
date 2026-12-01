#pragma once
#include <stdlib.h>

#define VK_CHECK_RESULT(res, msg){ \
    if (res != VK_SUCCESS) { \
        fprintf(stderr, "[VK ERROR] %s:%d - %s (code: %d / 0x%x)\n", __FILE__, __LINE__, msg, res, (unsigned int)res); \
        exit(1); \
    } \
}
