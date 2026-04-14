#ifndef __QUOS_UTIL_H__
#define __QUOS_UTIL_H__
#include "qhal_type.h"

/*得到一个field在结构体(struct)中的偏移量 */
#define __GET_POS_ELEMENT(type, field) ((pointer_t) & (((type *)0)->field))
/*得到一个结构体中field所占用的字节数 */
#define __GET_SIZE_ELEMENT(type, field) sizeof(((type *)0)->field)
/*根据元素地址得到结构体 */
#define __GET_STRUCT_BY_ELEMENT(ptr, type, field) ((type *)((char *)ptr - __GET_POS_ELEMENT(type, field)))

#define _ARRAY01_U16(ARRAY) (((quint16_t)(((quint8_t *)(ARRAY))[0]) << 8) | \
                             ((quint16_t)(((quint8_t *)(ARRAY))[1]) << 0))

#define _ARRAY10_U16(ARRAY) (((quint16_t)(((quint8_t *)(ARRAY))[1]) << 8) | \
                             ((quint16_t)(((quint8_t *)(ARRAY))[0]) << 0))

#define _U16_ARRAY01(INT, ARRAY) (((quint8_t *)ARRAY)[0] = ((INT) >> 8) & 0xFF, ((quint8_t *)ARRAY)[1] = (INT)&0xFF)
#define _U16_ARRAY10(INT, ARRAY) (((quint8_t *)ARRAY)[0] = (INT)&0xFF, ((quint8_t *)ARRAY)[1] = ((INT) >> 8) & 0xFF)
#define _U32_ARRAY0123(INT, ARRAY) (((quint8_t *)ARRAY)[0] = ((INT) >> 24) & 0xFF, ((quint8_t *)ARRAY)[1] = ((INT) >> 16) & 0xFF, ((quint8_t *)ARRAY)[2] = ((INT) >> 8) & 0xFF, ((quint8_t *)ARRAY)[3] = (INT)&0xFF)
#define _U32_ARRAY3210(INT, ARRAY) (((quint8_t *)ARRAY)[0] = (INT)&0xFF, ((quint8_t *)ARRAY)[1] = ((INT) >> 8) & 0xFF, ((quint8_t *)ARRAY)[2] = ((INT) >> 16) & 0xFF, ((quint8_t *)ARRAY)[3] = ((INT) >> 24) & 0xFF)
#define _U64_ARRAY01234567(INT, ARRAY) (((quint8_t *)ARRAY)[0] = ((INT) >> 56) & 0xFF, ((quint8_t *)ARRAY)[1] = ((INT) >> 48) & 0xFF, ((quint8_t *)ARRAY)[2] = ((INT) >> 40) & 0xFF, ((quint8_t *)ARRAY)[3] = ((INT) >> 32) & 0xFF, \
                                        ((quint8_t *)ARRAY)[4] = ((INT) >> 24) & 0xFF, ((quint8_t *)ARRAY)[5] = ((INT) >> 16) & 0xFF, ((quint8_t *)ARRAY)[6] = ((INT) >> 8) & 0xFF, ((quint8_t *)ARRAY)[7] = ((INT) >> 0) & 0xFF)
#define _U64_ARRAY76543210(INT, ARRAY) (((quint8_t*)ARRAY)[0] = (INT)&0xFF,((quint8_t*)ARRAY)[1] = ((INT)>>8)&0xFF,((quint8_t*)ARRAY)[2] = ((INT)>>16)&0xFF,((quint8_t*)ARRAY)[3] = ((INT)>>24)&0xFF, \
                                (((quint8_t*)ARRAY)[4] = ((INT)>>32)&0xFF,((quint8_t*)ARRAY)[5] = ((INT)>>40)&0xFF,((quint8_t*)ARRAY)[6] = ((INT)>>48)&0xFF,((quint8_t*)ARRAY)[7] = ((INT)>>56)&0xFF)


#define __GET_MIN(x, y) (((x) < (y)) ? (x) : (y))

quint64_t Quos_u64FromU8(quint8_t *pData, quint16_t size);
quint32_t Quos_hex2Str(quint8_t hex[], quint32_t hexLen, char *retStr, qbool isUpper);
quint32_t Quos_str2Hex(void *srcStr, quint8_t retHex[]);
quint32_t Quos_stringSplit(qint8_t *src, qint8_t **words, quint32_t maxSize, qint8_t *delim, qbool keepEmptyParts);
quint32_t Quos_stringSplit_ex(qint8_t *src, qint8_t **words, quint32_t maxSize, qint8_t *delim, qbool keepEmptyParts);
quint32_t Quos_stringRemoveMarks(qint8_t *strVal);
quint32_t Quos_int32PushArray(quint32_t intValue, quint8_t *array);
qbool Quos_Getint64Memory(quint8_t *buf, quint32_t num);
quint32_t Quos_intPushArray(quint64_t intValue, quint8_t *array);
qbool Quos_strIsUInt(char *src, quint32_t len);
quint8_t  Quos_decimalDigits(double value);
double  Quos_powInt(double base, qint32_t exp);
qint64_t  Quos_round(double value);
double  Quos_fabs(double value);
#endif
