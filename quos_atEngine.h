#ifndef _QUOS_ATENGINE_
#define _QUOS_ATENGINE_

#include "qhal_type.h"
#include "ql_atcmd.h"


#define AT_ENGINE_END      '\0'
#define AT_ENGINE_CR       '\r'
#define AT_ENGINE_LF       '\n'
#define AT_ENGINE_CRLF     "\r\n"
#define AT_ENGINE_CRLF_LEN 2

#define AT_ENGINE_ATCMD_HEADER   "AT"
#define AT_ENGINE_CME_HEADER     "+CME ERROR"
#define AT_ENGINE_OK_HEADER      "OK"
#define AT_ENGINE_ERROR_HEADER   "ERROR"
#define AT_ENGINE_RSP_ARG_HEADER ": "

#define ATCMD_SET_MARK  "="
#define ATCMD_GET_MARK  "?"
#define ATCMD_TEST_MARK "=?"

#define ATCMD_RSP_ARG_HEADER ": "

#define ATCMD_SENDPASS_MARK "> "

#define AT_ENGINE_ARGS_SIZE    30
#define AT_ENGINE_SEND_MAXLEN  1024
#define QIOT_AT_CMD_STACK_SIZE 2
#define QIOT_AT_CMD_MAX_LEN    20

typedef enum
{
    ATCMD_RESULT_OK = 0,
    ATCMD_RESULT_ERROR,
} atEngine_result_e;

typedef enum
{
    ATCMD_TYPE_SET,  /* 设置命令 */
    ATCMD_TYPE_GET,  /* 查询命令 */
    ATCMD_TYPE_TEST, /* 测试命令 */
    ATCMD_TYPE_EXEC, /* 执行命令 */
} atEngine_cmdType_e;

typedef enum
{
    AT_ARG_NUM, /* 整形参数 */
    AT_ARG_STR, /* 字符串参数 */
    AT_ARG_HEX, /* 字节流参数 */
} atEngine_argType_e;

typedef struct _atEngine_arg_t {
    atEngine_argType_e type;
    union {
        quint32_t num;
        struct {
            quint8_t *val;
            quint16_t len;
        } vbytes;
    } value;
} atEngine_arg_t;

enum atEngine_atcmd_e;

typedef void (*atEngine_ATCMDRecvcb)(atEngine_cmdType_e type, atEngine_result_e result, quint8_t sendCnt, atEngine_arg_t sendArg[],
                                     quint8_t recvCnt, atEngine_arg_t recvArg[]);
typedef void (*atEngine_URCRecvcb)(quint8_t recvCnt, atEngine_arg_t recvArg[]);

typedef struct {
    const qint8_t *key;    /* AT命令关键词,不包含AT+/:/=等 */
    const qint8_t *format; /* AT设置命令的默认格式 */
    quint8_t hexPos; /* 如果命令的参数中含有字节流数据,则填表示该字节流数据长度的参数位置，如果不含有字节流数据，则填0即可 */
    atEngine_ATCMDRecvcb recvcb; /* 接收回调函数 */
} atEngine_ATCMDList_t;

typedef struct {
    const qint8_t *key; /* AT命令关键词,不包含AT+/:/=等 */
    quint8_t hexPos; /* 如果命令的参数中含有字节流数据,则填表示该字节流数据长度的参数位置，如果不含有字节流数据，则填0即可 */
    atEngine_URCRecvcb recvcb; /* 接收回调函数 */
} atEngine_URCList_t;

qint32_t atEngine_dataHandle(quint8_t *data, quint32_t dataLen);
qint32_t atEngine_atcmdSend(atEngine_cmdType_e type, atEngine_atcmd_e cmd, const qint8_t *format, quint8_t *data, quint32_t dataLen, ...);

/* 发送包含字节流数据的自定义格式的设置命令 */
#define atEngine_atcmdSet_formatHex(cmd, buf, len, format, ...) atEngine_atcmdSend(ATCMD_TYPE_SET, cmd, format, buf, len, ##__VA_ARGS__)
/* 发送包含字节流数据的设置命令 */
#define atEngine_atcmdSet_hex(cmd, buf, len, ...) atEngine_atcmdSend(ATCMD_TYPE_SET, cmd, NULL, buf, len, ##__VA_ARGS__)
/* 发送自定义格式的设置命令 */
#define atEngine_atcmdSet_format(cmd, format, ...) atEngine_atcmdSend(ATCMD_TYPE_SET, cmd, format, NULL, 0, ##__VA_ARGS__)
/* 发送设置命令 */
#define atEngine_atcmdSet(cmd, ...) atEngine_atcmdSend(ATCMD_TYPE_SET, cmd, NULL, NULL, 0, ##__VA_ARGS__)
/* 发送查询命令 */
#define atEngine_atcmdGet(cmd) atEngine_atcmdSend(ATCMD_TYPE_GET, cmd, NULL, NULL, 0)
/* 发送测试命令 */
#define atEngine_atcmdTest(cmd) atEngine_atcmdSend(ATCMD_TYPE_TEST, cmd, NULL, NULL, 0)
/* 发送执行命令 */
#define atEngine_atcmdExec(cmd) atEngine_atcmdSend(ATCMD_TYPE_EXEC, cmd, NULL, NULL, 0)
#endif
