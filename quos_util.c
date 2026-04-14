#include "quos_util.h"

/**************************************************************************
** 功能	@brief : 将64位及以下的任意位数据转化为64位无符号数
** 输入	@param :
** 输出	@retval:
***************************************************************************/
quint64_t Quos_u64FromU8(quint8_t *pData, quint16_t size)
{
	quint64_t ret = 0;
    while(size--)
    {
        ret = (ret << 8) | *pData++;
    }
    return ret;
}


/**************************************************************************
** 功能	@brief : 将字节流转为字符串
** 输入	@param :
** 输出	@retval:
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_hex2Str(quint8_t hex[], quint32_t hexLen, char *retStr, qbool isUpper)
{
	char Hex2strLBuf[] = "0123456789abcdef";
	char Hex2strUBuf[] = "0123456789ABCDEF";
	quint32_t i;
	if (isUpper)
	{
		for (i = 0; i < hexLen; i++)
		{
			retStr[i << 1] = Hex2strUBuf[hex[i] >> 4];
			retStr[(i << 1) + 1] = Hex2strUBuf[hex[i] & 0x0F];
		}
	}
	else
	{
		for (i = 0; i < hexLen; i++)
		{
			retStr[i << 1] = Hex2strLBuf[hex[i] >> 4];
			retStr[(i << 1) + 1] = Hex2strLBuf[hex[i] & 0x0F];
		}
	}
	retStr[i << 1] = 0;
	return hexLen * 2;
}

/**************************************************************************
** 功能	@brief : 将字符串转为字节流
** 输入	@param :
** 输出	@retval:
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_str2Hex(void *srcStr, quint8_t retHex[])
{
	quint16_t i;
	qint8_t *str = (qint8_t *)srcStr;
	quint16_t strLen = HAL_STRLEN(str);
	for (i = 0; i < strLen; i++)
	{
		if (str[i] >= 'A' && str[i] <= 'F')
		{
			if (i % 2)
				retHex[i >> 1] |= (str[i] - 'A' + 10);
			else
				retHex[i >> 1] = (str[i] - 'A' + 10) << 4;
		}
		else if (str[i] >= 'a' && str[i] <= 'f')
		{
			if (i % 2)
				retHex[i >> 1] |= (str[i] - 'a' + 10);
			else
				retHex[i >> 1] = (str[i] - 'a' + 10) << 4;
		}
		else if (str[i] >= '0' && str[i] <= '9')
		{
			if (i % 2)
				retHex[i >> 1] |= (str[i] - '0');
			else
				retHex[i >> 1] = (str[i] - '0') << 4;
		}
		else
		{
			return 0;
		}
	}
	return (i + 1) / 2;
}


/**************************************************************************
** 功能	@brief : 字符串分割
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_stringSplit(qint8_t *src, qint8_t **words, quint32_t maxSize, qint8_t *delim, qbool keepEmptyParts)
{
	quint32_t num = 0;
	if (NULL == delim)
	{
		return 0;
	}
	quint32_t delimLen = HAL_STRLEN(delim);
	while (maxSize > num && src)
	{
		words[num] = src;
		src = HAL_STRSTR(src, delim);
		if (src)
		{
			HAL_MEMSET(src, 0, delimLen);
			src += delimLen;
		}
		if (keepEmptyParts || HAL_STRLEN(words[num]))
		{
			num++;
		}
	}
	return num;
}

/**************************************************************************
** 功能	@brief : 字符串分割,但不分割双引号保护的部分
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_stringSplit_ex(qint8_t *src, qint8_t **words, quint32_t maxSize, qint8_t *delim, qbool keepEmptyParts)
{
	quint32_t num = 0;
	if (NULL == delim)
	{
		return 0;
	}
	char *pstart = src;
	char *pend = HAL_STRSTR(src, delim);
	qint32_t delimLen = HAL_STRLEN(delim);
	while (pend)
	{
		qbool isQuoted = FALSE;
		char *p = pstart;
		while (p < pend)
		{
			if (*p == '\"')
			{
				isQuoted = !isQuoted;
			}
			p++;
		}
		if (!isQuoted)
		{
			words[num] = pstart;
			HAL_MEMSET(pend, 0, delimLen);
			pstart = pend + delimLen;
			if (num >= maxSize)
			{
				return num;
			}
			num++;
		}
		pend = HAL_STRSTR(pend + delimLen, delim);
	}
	words[num] = pstart;
	return num + 1;
}

/**************************************************************************
** 功能	@brief : 移除引号
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_stringRemoveMarks(qint8_t *strVal)
{
	quint32_t len = HAL_STRLEN(strVal);
	if(len == 0)
	{
		return 0;
	}
	if ('"' == strVal[0] && '"' == strVal[len - 1])
	{
		quint32_t i;
		for (i = 0; i < len - 2; i++)
		{
			strVal[i] = strVal[i + 1];
		}
		strVal[len - 2] = 0;
	}
	return len - 2;
}

/**************************************************************************
** 功能	@brief : 32位数值push到数组
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_int32PushArray(quint32_t intValue, quint8_t *array)
{
	quint32_t i;
	quint8_t temp[4];
	_U32_ARRAY0123(intValue, temp);
	for (i = 0; i < sizeof(temp) - 1; i++)
	{
		if (0 != temp[i])
		{
			break;
		}
	}
	HAL_MEMCPY(array, &temp[i], sizeof(temp) - i);
	return sizeof(temp) - i;
}

/**************************************************************************
** 功能	@brief : 根据入参int数值生成64位数据，结果存放在buf中，长度4字节
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
qbool FUNCTION_ATTR_ROM Quos_Getint64Memory(quint8_t *buf, quint32_t num)
{
    if (buf == NULL)
    {
        return false;
    }
#ifdef __BIGENDIAN__
    buf[0] = (num >> 24) & 0xFF;
    buf[1] = (num >> 16) & 0xFF;
    buf[2] = (num >> 8) & 0xFF;
    buf[3] = num & 0xFF;
    return true;
#else
    buf[0] = num & 0xFF;
    buf[1] = (num >> 8) & 0xFF;
    buf[2] = (num >> 16) & 0xFF;
    buf[3] = (num >> 24) & 0xFF;
    return true;
#endif
}

/**************************************************************************
** 功能	@brief : 字符串是否正整数
** 输入	@param : 
** 输出	@retval: 
***************************************************************************/
qbool FUNCTION_ATTR_ROM Quos_strIsUInt(char *src, quint32_t len)
{
	quint32_t i = 0;
	if (NULL == src || 0 == len || (len > 1 && '0' == src[0]))
	{
		return FALSE;
	}
	if(len > 10) return FALSE;
	
	for (i = 0; i < len; i++)
	{
		if (src[i] < '0' || src[i] > '9')
		{
			return FALSE;
		}
	}
	return TRUE;
}

/**************************************************************************
** 功能	@brief : 数值压缩push到数组
** 输入	@param :
** 输出	@retval:
***************************************************************************/
quint32_t FUNCTION_ATTR_ROM Quos_intPushArray(quint64_t intValue, quint8_t *array)
{
	quint32_t i;
	quint8_t temp[8];
	_U64_ARRAY01234567(intValue, temp);
	for (i = 0; i < sizeof(temp) - 1; i++)
	{
		if (0 != temp[i])
		{
			break;
		}
	}
	HAL_MEMCPY(array, &temp[i], sizeof(temp) - i);
	return sizeof(temp) - i;
}


/**************************************************************************
** 功能	@brief : 求浮点数x的有效小数位数
** 输入	@param :
** 输出	@retval:
***************************************************************************/
quint8_t FUNCTION_ATTR_ROM Quos_decimalDigits(double value)
{
	quint8_t digitsDecimals = 15;
	quint64_t valueInt = (quint64_t)value;
	while ((valueInt = valueInt / 10))
	{
		digitsDecimals--;
	}
	return digitsDecimals;
}

/**************************************************************************
** 功能	@brief : pow
** 输入	@param :
** 输出	@retval:
***************************************************************************/
double FUNCTION_ATTR_ROM Quos_powInt(double base, qint32_t exp)
{
	qint32_t absexp = exp < 0 ? -exp : exp;
	double result = base;
	if (0 == absexp)
	{
		return 1.0;
	}
	while (--absexp)
	{
		result *= base;
	}
	if (exp < 0)
	{
		result = 1.0 / result;
	}
	return result;
}


/**************************************************************************
** 功能	@brief : 四舍五入取double的近似值整数
** 输入	@param :
** 输出	@retval:
***************************************************************************/
qint64_t FUNCTION_ATTR_ROM Quos_round(double value)
{
    if (value < 0.0)
        return (qint64_t)(value - 0.5);
    else
        return (qint64_t)(value + 0.5);
}
/**************************************************************************
** 功能	@brief : 求浮点数x的绝对值
** 输入	@param :
** 输出	@retval:
***************************************************************************/
double FUNCTION_ATTR_ROM Quos_fabs(double value)
{
    *( ( (int *) & value) + 1) &=0x7FFFFFFF;
    return value;
}
