#pragma once
#include <stdlib.h>

#define VK_CHECK_RESULT(res, msg) \
        if(res != VK_SUCCESS){    \
            printf("Error in %s:%d - %s, code: %x\n", __FILE__, __LINE__, msg, res);\
            exit(1); \
        }
