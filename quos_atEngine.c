#include "quos_atEngine.h"
#include "quos_util.h"

extern atEngine_ATCMDList_t ql_ATCMDList[];
extern atEngine_URCList_t   ql_URCList[];
extern quint32_t            ql_ATCMDListCount;
extern quint32_t            ql_URCListCount;
extern qbool                ql_at_echo_enable;

/* 未开启回显时，将发送的AT命令入栈 */
// static char at_cmd_stack[QIOT_AT_CMD_STACK_SIZE][QIOT_AT_CMD_MAX_LEN];
// static quint8_t at_cmd_stack_top = 0;
// static quint8_t at_cmd_stack_bottom = 0;

/* 可更改串口发送适配函数 */

#include "main.h"
#include "usart.h"

qint32_t atEngine_uart_send(qint8_t *data, qint32_t len) {
    //printf("huart4 send : ");
    //HAL_UART_Transmit(&huart1, data, len,1000);
    HAL_UART_Transmit_DMA(&huart4, data, len);
  return 0;
}

static qint32_t FUNCTION_ATTR_ROM atEngine_atcmdSendHexData();
/**************************************************************************
** 功能	@brief : AT参数打印
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
static void FUNCTION_ATTR_ROM atEngine_argPrintf(atEngine_cmdType_e type, atEngine_result_e result, quint8_t sendCnt,
                                                 atEngine_arg_t sendArg[], quint8_t recvCnt, atEngine_arg_t recvArg[])
{
    // HAL_PRINTF("type:%d,result:%d\r\n",type,result);
    int i;
    for (i = 0; i < sendCnt; i++) {
        switch (sendArg[i].type) {
            case AT_ARG_NUM:
                // HAL_PRINTF("tx index:%d,num:%d\r\n",i,sendArg[i].value.num);
                break;
            case AT_ARG_STR:
                // HAL_PRINTF("tx index:%d,str:%s\r\n",i,sendArg[i].value.vbytes.val);
                break;
            case AT_ARG_HEX:
                // HAL_PRINTF("tx index:%d,hex:",i);
                // HAL_PRINTF_HEX(sendArg[i].value.vbytes.val,sendArg[i].value.vbytes.len);
                break;
            default: break;
        }
    }
    for (i = 0; i < recvCnt; i++) {
        switch (recvArg[i].type) {
            case AT_ARG_NUM:
                // HAL_PRINTF("rx index:%d,num:%d\r\n",i,recvArg[i].value.num);
                break;
            case AT_ARG_STR:
                // HAL_PRINTF("rx index:%d,str:%s,len:%d\r\n",i,recvArg[i].value.vbytes.val,recvArg[i].value.vbytes.len);
                break;
            case AT_ARG_HEX:
                // HAL_PRINTF("rx index:%d,hex:",i);
                // HAL_PRINTF_HEX(recvArg[i].value.vbytes.val,recvArg[i].value.vbytes.len);
                break;
            default: break;
        }
    }
}

/**************************************************************************
** 功能	@brief : AT字符串参数提取
** 输入	@param : 
** 输出	@retval: 参数的数量
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_argExtract(quint8_t *data, quint32_t dataLen, qint8_t *word, quint32_t count,
                                                      atEngine_arg_t *args)
{
    qint8_t  *argList[AT_ENGINE_ARGS_SIZE];
    qint8_t  *paraPos = HAL_STRSTR(data, word);
    quint32_t i;
    if (paraPos == NULL) {
        // HAL_PRINTF("word[%s] not found\r\n",word);
        return 0;
    }
    paraPos += HAL_STRLEN(word);
    count = Quos_stringSplit_ex(paraPos, argList, count, ",", TRUE);
    for (i = 0; i < count; i++) {
        if (Quos_strIsUInt(argList[i], HAL_STRLEN(argList[i]))) {
            args[i].value.num = HAL_STRTOL(argList[i], NULL, 10);
            args[i].type      = AT_ARG_NUM;
        } else {
            args[i].value.vbytes.len = Quos_stringRemoveMarks(argList[i]);
            args[i].value.vbytes.val = (quint8_t *)argList[i];
            args[i].type             = AT_ARG_STR;
        }
    }
    return count;
}

/**************************************************************************
** 功能	@brief : AT字节流参数提取
** 输入	@param : 
** 输出	@retval: 字节流参数所占长度
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_hexDataExtract(quint8_t *data, quint32_t dataLen, quint32_t hexDataLen, atEngine_arg_t *args)
{
    if (hexDataLen + AT_ENGINE_CRLF_LEN > dataLen) {
        return 0;
    }
    if (data[hexDataLen] != AT_ENGINE_CR || data[hexDataLen + 1] != AT_ENGINE_LF) {
        return 0;
    }
    HAL_MEMSET(&data[hexDataLen], 0, AT_ENGINE_CRLF_LEN);
    (*args).type             = AT_ARG_HEX;
    (*args).value.vbytes.val = data;
    (*args).value.vbytes.len = hexDataLen;
    return hexDataLen + AT_ENGINE_CRLF_LEN;
}

/**************************************************************************
** 功能	@brief : 截取一行数据,data内容将会改变
** 输入	@param : 
** 输出	@retval: 当前行数据长度
***************************************************************************/
static quint32_t FUNCTION_ATTR_ROM atEngine_LineExtract(quint8_t *data)
{
    quint8_t *pEnd = (quint8_t *)HAL_STRSTR(data, AT_ENGINE_CRLF);
    quint32_t pLen = 0;
    if (pEnd == NULL) {
        return 0;
    }
    pEnd += AT_ENGINE_CRLF_LEN;
    pLen = (pEnd - data);
    
    //printf("pEnd addr = %p data addr =%p \n", pEnd, data);
    
    if(pLen == AT_ENGINE_CRLF_LEN) return AT_ENGINE_CRLF_LEN;
    
    while (*(pEnd - 1) == AT_ENGINE_CR || *(pEnd - 1) == AT_ENGINE_LF) {
        *(pEnd - 1) = AT_ENGINE_END;
        pEnd--;
    }
    return pLen;
}

/**************************************************************************
** 功能	@brief : ATCMD命令类型获取
** 输入	@param : 
** 输出	@retval: 命令类型
***************************************************************************/
static atEngine_cmdType_e FUNCTION_ATTR_ROM atEngine_ATCMDTypeGet(quint8_t *data, quint32_t dataLen, const qint8_t *cmd)
{
    quint32_t cmdLen = HAL_STRLEN(cmd);
    if (HAL_STRNCMP(&data[cmdLen], ATCMD_TEST_MARK, HAL_STRLEN(ATCMD_TEST_MARK)) == 0) {
        return ATCMD_TYPE_TEST;
    }
    if (HAL_STRNCMP(&data[cmdLen], ATCMD_SET_MARK, HAL_STRLEN(ATCMD_SET_MARK)) == 0) {
        return ATCMD_TYPE_SET;
    }
    if (HAL_STRNCMP(&data[cmdLen], ATCMD_GET_MARK, HAL_STRLEN(ATCMD_GET_MARK)) == 0) {
        return ATCMD_TYPE_GET;
    } else {
        return ATCMD_TYPE_EXEC;
    }
}

/**************************************************************************
** 功能	@brief : ATCMD命令列表查找
** 输入	@param : 
** 输出	@retval: 命令列表的索引
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_ATCMDIndexGet(quint8_t *data, quint32_t dataLen)
{
    qint32_t i;
    for (i = 0; i < ql_ATCMDListCount; i++) {
        if (HAL_STRLEN(ql_ATCMDList[i].key) && HAL_STRNCASECMP(data, ql_ATCMDList[i].key, HAL_STRLEN(ql_ATCMDList[i].key)) == 0) {
            return i;
        }
    }
    return -1;
}

/**************************************************************************
** 功能	@brief : ATCMD命令解析
** 输入	@param : 
** 输出	@retval: 已处理的数据长度
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_ATCMDAnalysis(quint8_t *data, quint32_t dataLen)
{
    qint32_t           index;
    qint32_t           readPos = 0;
    atEngine_arg_t     recvArgs[AT_ENGINE_ARGS_SIZE];
    qint32_t           recvCnt = 0;
    atEngine_arg_t     sendArgs[AT_ENGINE_ARGS_SIZE];
    qint32_t           sendCnt = 0;
    atEngine_cmdType_e type;
    do {
        quint8_t *pStart = &data[readPos];
        quint32_t pLen   = atEngine_LineExtract(pStart);
        if (pLen == 0 || pLen == 1) {
            if (HAL_STRNCMP(pStart, ATCMD_SENDPASS_MARK, HAL_STRLEN(ATCMD_SENDPASS_MARK)) == 0) {
                atEngine_atcmdSendHexData();
            }
            return 0;
        }
        readPos += pLen;
        if (HAL_STRNCASECMP(pStart, AT_ENGINE_ATCMD_HEADER, HAL_STRLEN(AT_ENGINE_ATCMD_HEADER)) == 0) {
            if ((index = atEngine_ATCMDIndexGet(pStart, pLen)) < 0) {
                break;
            }
            type = atEngine_ATCMDTypeGet(pStart, pLen, ql_ATCMDList[index].key);
            if (ATCMD_TYPE_SET == type) {
                sendCnt = atEngine_argExtract(pStart, pLen, ATCMD_SET_MARK, AT_ENGINE_ARGS_SIZE - recvCnt, &sendArgs[recvCnt]);
            }
        } else if (pStart[0] == '+') {
            recvCnt += atEngine_argExtract(pStart, pLen, AT_ENGINE_RSP_ARG_HEADER, AT_ENGINE_ARGS_SIZE - recvCnt, &recvArgs[recvCnt]);
            if (HAL_STRNCASECMP(pStart, AT_ENGINE_CME_HEADER, HAL_STRLEN(AT_ENGINE_CME_HEADER)) == 0) {
                atEngine_argPrintf(type, ATCMD_RESULT_ERROR, sendCnt, sendArgs, recvCnt, recvArgs);
                if (ql_ATCMDList[index].recvcb) {
                    ql_ATCMDList[index].recvcb(type, ATCMD_RESULT_ERROR, sendCnt, sendArgs, recvCnt, recvArgs);
                }
                break;
            }
            if (ql_ATCMDList[index].hexPos > 0 && ql_ATCMDList[index].hexPos <= recvCnt) {
                qint32_t ret = atEngine_hexDataExtract(&data[readPos], dataLen - readPos,
                                                       recvArgs[ql_ATCMDList[index].hexPos - 1].value.num, &recvArgs[recvCnt]);
                if (ret > 0) {
                    recvCnt++;
                }
                readPos += ret;
            }
        } else if (HAL_STRNCASECMP(pStart, AT_ENGINE_OK_HEADER, HAL_STRLEN(AT_ENGINE_OK_HEADER)) == 0) {
            atEngine_argPrintf(type, ATCMD_RESULT_OK, sendCnt, sendArgs, recvCnt, recvArgs);
            if (ql_ATCMDList[index].recvcb) {
                ql_ATCMDList[index].recvcb(type, ATCMD_RESULT_OK, sendCnt, sendArgs, recvCnt, recvArgs);
            }
            break;
        } else if (HAL_STRNCASECMP(pStart, AT_ENGINE_ERROR_HEADER, HAL_STRLEN(AT_ENGINE_ERROR_HEADER)) == 0) {
            atEngine_argPrintf(type, ATCMD_RESULT_ERROR, sendCnt, sendArgs, recvCnt, recvArgs);
            if (ql_ATCMDList[index].recvcb) {
                ql_ATCMDList[index].recvcb(type, ATCMD_RESULT_ERROR, sendCnt, sendArgs, recvCnt, recvArgs);
            }
            break;
        } else if (pStart[0] == AT_ENGINE_CR || pStart[0] == AT_ENGINE_LF) {
        } else if (HAL_STRNCMP(pStart, ATCMD_SENDPASS_MARK, HAL_STRLEN(ATCMD_SENDPASS_MARK)) == 0) {
        } else {
            if (ATCMD_TYPE_EXEC == type && pStart[0] != AT_ENGINE_END) {
                recvCnt += atEngine_argExtract(pStart, pLen, "", AT_ENGINE_ARGS_SIZE - recvCnt, &recvArgs[recvCnt]);
            }
        }

    } while (readPos < dataLen);
    return readPos;
}

/**************************************************************************
** 功能	@brief : URC命令列表查找
** 输入	@param : 
** 输出	@retval: 命令列表的索引
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_URCIndexGet(quint8_t *data, quint32_t dataLen)
{
    qint32_t i;
    for (i = 0; i < ql_URCListCount; i++) {
        if (HAL_STRNCASECMP(data, ql_URCList[i].key, HAL_STRLEN(ql_URCList[i].key)) == 0) {
            return i;
        }
    }
    return -1;
}

/**************************************************************************
** 功能	@brief : URC命令解析
** 输入	@param : 
** 输出	@retval: 已处理的数据长度
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_URCAnalysis(quint8_t *data, quint32_t dataLen)
{
    qint32_t readPos = 0;
    qint32_t index;

    quint8_t *pStart = &data[readPos];
    quint32_t pLen   = atEngine_LineExtract(pStart);
    if (pLen == 0) {
        return 0;
    }
    readPos += pLen;
    if ((index = atEngine_URCIndexGet(pStart, pLen)) < 0) {
        return readPos;
    }
    atEngine_arg_t recvArgs[AT_ENGINE_ARGS_SIZE];
    qint32_t       recvCnt = atEngine_argExtract(pStart, pLen, AT_ENGINE_RSP_ARG_HEADER, AT_ENGINE_ARGS_SIZE, recvArgs);
    if (ql_URCList[index].hexPos > 0 && ql_URCList[index].hexPos <= recvCnt) {
        qint32_t ret =
            atEngine_hexDataExtract(&data[readPos], dataLen - pLen, recvArgs[ql_URCList[index].hexPos - 1].value.num, &recvArgs[recvCnt]);
        if (ret > 0) {
            recvCnt++;
        }
        readPos += ret;
    }
    atEngine_argPrintf(ATCMD_TYPE_SET, ATCMD_RESULT_OK, 0, NULL, recvCnt, recvArgs);
    if (ql_URCList[index].recvcb) {
        ql_URCList[index].recvcb(recvCnt, recvArgs);
    }
    return readPos;
}

/**************************************************************************
** 功能	@brief : AT数据接收处理
** 输入	@param : 
** 输出	@retval: 已处理的数据长度
***************************************************************************/
qint32_t FUNCTION_ATTR_ROM atEngine_dataHandle(quint8_t *data, quint32_t dataLen)
{
    if (HAL_STRNCASECMP(data, AT_ENGINE_ATCMD_HEADER, HAL_STRLEN(AT_ENGINE_ATCMD_HEADER)) == 0) {
        return atEngine_ATCMDAnalysis(data, dataLen);
    } else {
        return atEngine_URCAnalysis(data, dataLen);
    }
}

/**************************************************************************
** 功能	@brief : AT数据发送处理
** 输入	@param : 
** 输出	@retval: 发送成功的数据长度
***************************************************************************/
static qint8_t             sendHexBuf[AT_ENGINE_SEND_MAXLEN];
static quint32_t           sendHexLen = 0;
qint32_t FUNCTION_ATTR_ROM atEngine_atcmdSend(atEngine_cmdType_e type, atEngine_atcmd_e cmd, const qint8_t *format, quint8_t *data,
                                              quint32_t dataLen, ...)
{
    qint8_t   sendBuf[AT_ENGINE_SEND_MAXLEN];
    quint32_t sendLen = 0;
    switch (type) {
        case ATCMD_TYPE_SET: {
            va_list vArgs;
            va_start(vArgs, dataLen);
            sendLen += HAL_SNPRINTF(sendBuf, sizeof(sendBuf), "%s%s", ql_ATCMDList[cmd].key, ATCMD_SET_MARK);
            if (format) {
                sendLen += vsnprintf(sendBuf + sendLen, sizeof(sendBuf) - sendLen, format, vArgs);
            } else if (ql_ATCMDList[cmd].format) {
                sendLen += vsnprintf(sendBuf + sendLen, sizeof(sendBuf) - sendLen, ql_ATCMDList[cmd].format, vArgs);
            }
            sendLen += HAL_SNPRINTF(sendBuf + sendLen, sizeof(sendBuf) - sendLen, AT_ENGINE_CRLF);
            va_end(vArgs);
            if (data != NULL && dataLen > 0) {
                HAL_MEMCPY(sendHexBuf, data, dataLen);
                sendHexLen = dataLen;
            }
            break;
        }
        case ATCMD_TYPE_GET: sendLen += HAL_SNPRINTF(sendBuf, sizeof(sendBuf), "%s%s\r\n", ql_ATCMDList[cmd].key, ATCMD_GET_MARK); break;
        case ATCMD_TYPE_TEST: sendLen += HAL_SNPRINTF(sendBuf, sizeof(sendBuf), "%s%s\r\n", ql_ATCMDList[cmd].key, ATCMD_TEST_MARK); break;
        case ATCMD_TYPE_EXEC: sendLen += HAL_SNPRINTF(sendBuf, sizeof(sendBuf), "%s\r\n", ql_ATCMDList[cmd].key); break;
        default: break;
    }
    return atEngine_uart_send(sendBuf, sendLen);
}

/**************************************************************************
** 功能	@brief : AT数据发送缓存的字节流数据
** 输入	@param : 
** 输出	@retval: 发送成功的数据长度
***************************************************************************/
static qint32_t FUNCTION_ATTR_ROM atEngine_atcmdSendHexData()
{
    if (sendHexLen) {
        qint32_t ret = atEngine_uart_send(sendHexBuf, sendHexLen);
        sendHexLen   = 0;
        return ret;
    }
    return 0;
}
