#ifndef EC600N_MQTT_H
#define EC600N_MQTT_H

#ifdef cplusplus
extern "C" {
#endif

#include "gd32f4xx.h"

/************设置MQTT可选参数******************************************/
/************设置MQTT可选参数{客户端标识,接收模式，阿里云设备三元组****/
#define AT_QMTCFG_0 "AT_QMTCFG=\"recv/mode\",0,0,1\r\r\n"

/************配置阿里云设备信息****************************************/
#define AT_QMTCFG_1 "AT+QMTCFG=\"aliauth\",0,\"h1guV0Tksun\",\"ESS_device_2\",\"91fead7d5f040946c78cabac8ab8c019\"\r\r\n"

/************打开客户端************************************************/
/************MQTT客户端打开网络****************************************/
#define AT_QMTOPEN "AT+QMTOPEN=0,\"iot-as-mqtt.cn-shanghai.aliyuncs.com\",1883\r\r\n"

/************客户端连接 MQTT 服务器。**********************************/
#define AT_QMTCONN "AT+QMTCONN=0,\"h1guV0Tksun.ESS_device_2\"\r\r\n"

/************订阅主题两条，一条下行，一条上行。************************/
// AT+QMTSUB=<client_idx>,<msgid>,<topic1>,<qos1>
// topic1=co_0001
#define AT_QMTSUB_0 "AT+QMTSUB=0,1,\"/sys/h1guV0Tksun/ESS_device_2/thing/service/property/set\",0\r\r\n"
#define AT_QMTSUB_1 "AT+QMTSUB=0,1,\"/sys/h1guV0Tksun/ESS_device_2/thing/event/property/post\",0\r\r\n"

/************退订主题两条，一条下行，一条上行。************************/
#define AT_QMTUNS_0 "AT+QMTUNS=0,2,\"/sys/h1guV0Tksun/ESS_device_2/thing/service/property/set\"\r\r\n"
#define AT_QMTUNS_1 "AT+QMTUNS=0,2,\"/sys/h1guV0Tksun/ESS_device_2/thing/event/property/post\"\r\r\n"

/************上发报文到阿里云******************************************/
// #define		AT_QMTPUBEX_0												"AT+QMTPUBEX=0,0,0,0,\"/sys/h1guV0Tksun/ESS_device_2/thing/event/property/post\",103\r\r\n"

#define EC600N_AT_QMTCFG_0_COMMAND   17
#define EC600N_AT_QMTCFG_1_COMMAND   18
#define EC600N_AT_QMTOPEN_COMMAND    19
#define EC600N_AT_QMTCONN_COMMAND    20
#define EC600N_AT_QMTSUB_0_COMMAND   21
#define EC600N_AT_QMTSUB_1_COMMAND   22
#define EC600N_AT_QMTUNS_0_COMMAND   23
#define EC600N_AT_QMTUNS_1_COMMAND   24
#define EC600N_AT_QMTPUBEX_0_COMMAND 25
#define EC600N_AT_QMTPUBEX_1_COMMAND 26

#define EC600N_MQTT_CONNECT_SUCCESS  0x66
#define EC600N_MQTT_CONNECT_FAIL     0x67

void     ec600n_mqtt_control (void);
void     ec600n_handle_mqtt_data (void);
uint16_t ec600n_mqtt_data (char *data, uint16_t len);
void     ec600n_mqtt_count_task (uint8_t ec600n_status);

#endif
