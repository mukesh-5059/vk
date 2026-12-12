#pragma once
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <sstream>
#include <string>

#define LOG_INFO(tag, fmt, ...) printf("[%s] " fmt "\n", tag __VA_OPT__(,) __VA_ARGS__)
#define LOG_RAW(fmt, ...)       printf(fmt "\n" __VA_OPT__(,) __VA_ARGS__)
#define LOG_ERR(tag, fmt, ...)  fprintf(stderr, "[%s ERROR] " fmt "\n", tag __VA_OPT__(,) __VA_ARGS__)

#define VK_CHECK_RESULT(res, msg) if (res != VK_SUCCESS) { \
        fprintf(stderr, "[VK ERROR] %s:%d - %s (code: %d / 0x%x)\n", __FILE__, __LINE__, msg, res, (unsigned int)res); \
        exit(1); \
    }
inline std::string readTextFile(const std::string &filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        LOG_ERR("IO", "Failed to open file: %s", filePath.c_str());
        exit(1);
    }
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}
