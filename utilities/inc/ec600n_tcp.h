#ifndef EC600N_TCP_H
#define EC600N_TCP_H

#ifdef cplusplus
extern "C" {
#endif

#include "gd32f4xx.h"

/*************ATI---模块版本号查询****************************/
#define AT_ATI "ATI\r\r\n"

/*************AT----模块运行 状态指令查询*********************/
#define AT_AT "AT\r\r\n"

/*********** 通过 AT+CGSN=?显示IMEI码 ************************/
#define AT_GSN "AT+GSN\r\r\n"

/*************AT+CPIN?---查询SIM卡状态************************/
#define AT_CPIN "AT+CPIN?\r\r\n"

/*************AT+CSQ?---查询信号量状态************************/
#define AT_CSQ "AT+CSQ\r\r\n"

/***********通过AT+CREG?命令查询CS业务的状态******************/
#define AT_CREG "AT+CREG?\r\r\n"

/***********通过AT+CGREG?/AT+CEREG?命令查询PS业务的状态*******/
#define AT_CGREG "AT+CGREG?\r\r\n"
#define AT_CEREG "AT+CEREG?\r\r\n"

/*********** 通过 AT+QICSGP 命令配置APN **********************/
#define AT_QICSGP "AT+QICSGP=<contextID>\r\r\n"

/*********** 通过 AT+QIDEACT=<contextID>反激活PDP Context ****/
#define AT_QIDEACT "AT+QIDEACT=<contextID>\r\r\n"

/*********** 通过 AT+QISTATE=1,0检查是否完全连接 *************/
#define AT_QISTATE "AT+QISTATE=1,0\r\r\n"

/*********** 通过 AT+QIOPEN打开数据透传连接 ******************/
#define AT_QIOPEN "AT+QIOPEN=1,0,\"TCP\",\"220.180.240.181\",8888,0,2\r\r\n"

/*********** 通过 ATE0关闭回显 ******************************/
#define AT_ATE0                    "ATE0\r\r\n"

#define AT_CGATT                   "AT+CGATT=?\r\r\n"
#define AT_QCFG                    "AT+QCFG=band\r\r\n"
#define AT_QNWINFO                 "AT+QNWINFO\r\r\n"

#define EC600N_ON_OFF_COMMAND      1
#define EC600N_AT_AT_COMMAND       2
#define EC600N_AT_CPIN_COMMAND     3
#define EC600N_AT_CSQ_COMMAND      4
#define EC600N_AT_CREG_COMMAND     5
#define EC600N_AT_CGREG_COMMAND    6
#define EC600N_AT_CEREG_COMMAND    7
#define EC600N_AT_QICSGP_COMMAND   8
#define EC600N_AT_QIDEACT_COMMAND  9
#define EC600N_AT_QISTATE_COMMAND  10
#define EC600N_AT_QIOPEN_COMMAND   11
#define EC600N_AT_ATE0_COMMAND     12
#define EC600N_AT_GSN_COMMAND      13
#define EC600N_AT_CGATT_COMMAND    14
#define EC600N_AT_QCFG_COMMAND     15
#define EC600N_AT_QNWINFO_COMMAND  16

#define EC600N_TCP_IDLE            0x64
#define EC600N_TCP_CONNECT         0x65
#define EC600N_TCP_CONNECT_SUCCESS 0x66
#define EC600N_TCP_CONNECT_FAIL    0x67

void ec600n_tcp_control (void);
void ec600n_handle_tcp_data (void);

#endif
