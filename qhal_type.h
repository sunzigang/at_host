#ifndef __QHAL_TYPES_H__
#define __QHAL_TYPES_H__

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <float.h>
#include <limits.h>
#include <stdarg.h>
#include <string.h>

//#define UNUSED(x) (void)(x)

typedef char                   qint8_t;
typedef unsigned char          quint8_t;
typedef short                  qint16_t;
typedef unsigned short         quint16_t;
typedef int                    qint32_t;
typedef unsigned int           quint32_t;
typedef long long int          qint64_t;
typedef unsigned long long int quint64_t;
typedef unsigned long int      pointer_t;
typedef enum
{
    FALSE = 0,
    TRUE  = 1
} qbool;

#define SOCKET_FD_INVALID ((pointer_t)-1)

#define PRINTF_LU "%lu"
#define PRINTF_LD "%ld"
#define PRINTF_FD "%ld"

#define FUNCTION_ATTR_ROM
#define FUNCTION_ATTR_RAM

#define HAL_MEMCPY(a, b, l)      memcpy((quint8_t *)(a), (quint8_t *)(b), l)
#define HAL_MEMCMP(a, b, l)      memcmp((quint8_t *)(a), (quint8_t *)(b), l)
#define HAL_MEMSET               memset
#define HAL_MEMMOVE              memmove
#define HAL_SPRINTF              sprintf
#define HAL_SNPRINTF             snprintf
#define HAL_STRCHR(X, Y)         strchr(X, Y)
#define HAL_STRCPY(a, b)         strcpy((char *)a, (char *)b)
#define HAL_STRNCPY(a, b, l)     strncpy((char *)a, (char *)b, l)
#define HAL_STRCMP(a, b)         strcmp((char *)a, (char *)b)
#define HAL_STRNCMP(a, b, l)     strncmp((char *)a, (char *)b, l)
#define HAL_STRSTR(a, b)         strstr((char *)a, (char *)b)
#define HAL_STRLEN(a)            ((NULL == a) ? 0 : strlen((char *)a))
#define HAL_STRTOK               strtok
#define HAL_STRCASECMP(a, b)     strcasecmp((char *)a, (char *)b)
#define HAL_STRNCASECMP(a, b, l) strncasecmp((char *)a, (char *)b, l)
#define HAL_PRINTF(format, ...)  printf(format, ##__VA_ARGS__)
#define HAL_ATOI                 atoi
#define HAL_STRTOL               strtol
#define HAL_STRTOF               strtof
#define HAL_STRTOD               strtod
#define HAL_POW(X, Y)            pow(X, Y)
#ifdef MCU_ENABLE_MALLOC
#define HAL_MALLOC malloc
#define HAL_FREE   free
#endif

#define HAL_PRINTF_HEX(data, len)                        \
    {                                                    \
        int _iPrintf;                                    \
        for (_iPrintf = 0; _iPrintf < len; _iPrintf++) { \
            HAL_PRINTF("%02X ", data[_iPrintf]);         \
        }                                                \
    }                                                    \
    HAL_PRINTF("\r\n");

#endif
    