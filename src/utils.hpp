#pragma once
#include <cstdio>
#include <cstdlib>

#define LOG_INFO(tag, fmt, ...) printf("[%s] " fmt "\n", tag __VA_OPT__(,) __VA_ARGS__)
#define LOG_RAW(fmt, ...)       printf(fmt "\n" __VA_OPT__(,) __VA_ARGS__)
#define LOG_ERR(tag, fmt, ...)  fprintf(stderr, "[%s ERROR] " fmt "\n", tag __VA_OPT__(,) __VA_ARGS__)

#define VK_CHECK_RESULT(res, msg){ \
    if (res != VK_SUCCESS) { \
        fprintf(stderr, "[VK ERROR] %s:%d - %s (code: %d / 0x%x)\n", __FILE__, __LINE__, msg, res, (unsigned int)res); \
        exit(1); \
    } \
}
