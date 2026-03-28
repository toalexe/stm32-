#ifndef __esp_H
#define __esp_H
#include "sys.h"
int contains_substring(const u8 *main_string, const char *substring);
char esp_Init(void);
int esp_Cmd(const char *str, const char *res);
void SendData(void);
int GetOnenetData(void);

#define Send_Onenet_Light "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"light\\\":{\\\"value\\\":%d}}}\",0,0\r\n"
#define Send_Onenet_Temp "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"temp\\\":{\\\"value\\\":%d}}}\",0,0\r\n"
#define Send_Onenet_Hum  "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"hum\\\":{\\\"value\\\":%d}}}\",0,0\r\n"
#define Send_Onenet_TU "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"tr\\\":{\\\"value\\\":%d}}}\",0,0\r\n"
#define Send_Onenet_MQ135 "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"mq135\\\":{\\\"value\\\":%d}}}\",0,0\r\n"

#define Send_True "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"switch1\\\":{\\\"value\\\":true}}}\",0,0\r\n"
#define Send_False "AT+MQTTPUB=0,\"$sys/5Vqn1Znhcr/test/thing/property/post\",\"{\\\"id\\\":\\\"123\\\"\\,\\\"params\\\":{\\\"switch1\\\":{\\\"value\\\":false}}}\",0,0\r\n"

#endif
