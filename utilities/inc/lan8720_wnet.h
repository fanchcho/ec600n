#ifndef LAN8720_WNET_H
#define LAN8720_WNET_H

#ifdef cplusplus
extern "C" {
#endif

#include "gd32f4xx.h"
#include <stdio.h>

typedef char                   int8;
typedef volatile char          vint8;
typedef unsigned char          uint8;
typedef volatile unsigned char vuint8;
typedef int                    int16;
typedef unsigned short         uint16;
typedef long                   int32;
typedef unsigned long          uint32;
typedef uint8                  u_char; /**< 8-bit value */
typedef uint8                  SOCKET;
typedef uint16                 u_short; /**< 16-bit value */
// typedef uint16 u_int;   /**< 16-bit value */
typedef uint32        u_long; /**< 32-bit value */
typedef uint8         u8;     /**< 16-bit value */
typedef uint16        u16;    /**< 16-bit value */
typedef uint32        u32;    /**< 32-bit value */
typedef int32_t       s32;
typedef int16_t       s16;
typedef int8_t        s8;
typedef __IO uint32_t vu32;
typedef __IO uint16_t vu16;
typedef __IO uint8_t  vu8;

#define WNET_PORT        8000
#define HTTP_SERVER_PORT 80 /**< Http server well-known port number */

/* HTTP Method */
#define METHOD_ERR  0 /**< Error Method. */
#define METHOD_GET  1 /**< GET Method.   */
#define METHOD_HEAD 2 /**< HEAD Method.  */
#define METHOD_POST 3 /**< POST Method.  */

/* HTTP GET Method */
#define PTYPE_ERR   0 /**< Error file. */
#define PTYPE_HTML  1 /**< HTML	file.  */
#define PTYPE_GIF   2 /**< GIF	file.  */
#define PTYPE_TEXT  3 /**< TEXT file.  */
#define PTYPE_JPEG  4 /**< JPEG file.  */
#define PTYPE_FLASH 5 /**< FLASH file. */
#define PTYPE_MPEG  6 /**< MPEG file.  */
#define PTYPE_PDF   7 /**< PDF file.   */
#define PTYPE_CGI   8 /**< CGI */
#define PTYPE_PL    9 /**pl*/

/* HTML Doc. for ERROR */
#define ERROR_HTML_PAGE                                                    \
    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: "       \
    "78\r\n\r\n<HTML>\r\n<BODY>\r\nSorry, the page you requested was not " \
    "found.\r\n</BODY>\r\n</HTML>\r\n\0"
// static char  ERROR_HTML_PAGE[] = "HTTP/1.1 200 OK\r\nContent-Type:
// text/html\r\nContent-Length: 78\r\n\r\n<HTML>\r\n<BODY>\r\nSorry, the page
// you requested was not found.\r\n</BODY>\r\n</HTML>\r\n\0";

#define ERROR_REQUEST_PAGE                                           \
    "HTTP/1.1 400 OK\r\nContent-Type: text/html\r\nContent-Length: " \
    "50\r\n\r\n<HTML>\r\n<BODY>\r\nInvalid "                         \
    "request.\r\n</BODY>\r\n</HTML>\r\n\0"
// static char ERROR_REQUEST_PAGE[] = "HTTP/1.1 400 OK\r\nContent-Type:
// text/html\r\nContent-Length: 50\r\n\r\n<HTML>\r\n<BODY>\r\nInvalid
// request.\r\n</BODY>\r\n</HTML>\r\n\0";

#define RETURN_CGI_PAGE                                              \
    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: " \
    "59\r\n\r\n<html><head><title>iWeb - "                           \
    "Configuration</title></head><BODY>CGI command was "             \
    "executed.</BODY></HTML>\0"

/* Response header for HTML*/
#define RES_HTMLHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: "
// static PROGMEM char RES_HTMLHEAD_OK[] = "HTTP/1.1 200 OK\r\nContent-Type:
// text/html\r\nContent-Length: ";
/* Response head for TEXT */
#define RES_TEXTHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "

/* Response head for GIF */
#define RES_GIFHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: image/gif\r\nContent-Length: "

/* Response head for JPEG */
#define RES_JPEGHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\nContent-Length: "

/* Response head for FLASH */
#define RES_FLASHHEAD_OK                \
    "HTTP/1.1 200 OK\r\nContent-Type: " \
    "application/x-shockwave-flash\r\nContent-Length: "
// static PROGMEM char RES_FLASHHEAD_OK[] = "HTTP/1.1 200 OK\r\nContent-Type:
// application/x-shockwave-flash\r\nContent-Length: ";

/* Response head for MPEG */
#define RES_MPEGHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: video/mpeg\r\nContent-Length: "

/* Response head for PDF */
#define RES_PDFHEAD_OK \
    "HTTP/1.1 200 OK\r\nContent-Type: application/pdf\r\nContent-Length: "

// digital I/O out put control result response
#define DOUT_RES_1                                                    \
    "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: " \
    "1\r\n\r\n1"
#define DOUT_RES_0                                                    \
    "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: " \
    "1\r\n\r\n0"

#define IAP_DOWNLOAD_LEN  ((u32) 0x08080000) //((u32)0x080A0000)
#define IAP_DOWNLOAD_ADDR ((u32) 0x08080004) //((u32)0x080A0004)

#define IAP_FILE_NAME     "GD32407R_START.bin"

#define MAX_URI_SIZE      1460 //(TX_RX_MAX_BUF_SIZE/2 - sizeof(char)*2)

/**
 @brief 	Structure of HTTP REQUEST
 */
typedef struct _st_http_request
{
    uint8 METHOD;            /**< request method(METHOD_GET...). */
    uint8 TYPE;              /**< request type(PTYPE_HTML...).   */
    int8  URI[MAX_URI_SIZE]; /**< request file name.             */
} st_http_request;

/*此结构体定义了W5500可供配置的主要参数*/
typedef struct _CONFIG_MSG
{
    uint8 mac[6];    /*MAC地址*/
    uint8 lip[4];    /*local IP本地IP地址*/
    uint8 sub[4];    /*子网掩码*/
    uint8 gw[4];     /*网关*/
    uint8 dns[4];    /*DNS服务器地址*/
    uint8 rip[4];    /*remote IP远程IP地址*/
    uint8 sw_ver[4]; /*软件版本号*/
} CONFIG_MSG;

typedef struct
{
    u8 uart_flag; // 串口测试

    u8  fire_comm_status; // 消防通信状态
    u8  fire_work_status;
    u8  water_status;
    u8  stop_status; // 急停
    u8  water_level;
    u8  air_status;
    u8  toxic_air; // 有毒气体检测
    u8  can2_id;
    u8  up_reboot;
    u8  par_set_id;
    u8  rack_select_id;
    u8  rack_info_id;
    u8  vol_page;
    u8  temp_page;
    u8  up_flag; // 以太网升级标志
    u8  rack_up;
    u8  rack_can_up;
    u8  rack_up_step;
    u16 up_left_len;
    u16 set_soc; // 设置SOC临时存储
    u32 up_len;
    u32 real_up_len;
    u32 rack_upid;

} bams_info;

extern bams_info g_bams_info;

#ifndef BAMS_VAR_FUNC_IMPL
#define BAMS_VAR_FUNC_DEF(TYPE, VAR) \
    TYPE bams_get_##VAR (void);      \
    void bams_set_##VAR (TYPE value);
#else
#define BAMS_VAR_FUNC_DEF(TYPE, VAR)  \
    TYPE bams_get_##VAR (void)        \
    {                                 \
        TYPE value;                   \
        value = bams_get_info()->VAR; \
        return value;                 \
    }                                 \
    void bams_set_##VAR (TYPE value)  \
    {                                 \
        bams_get_info()->VAR = value; \
    }
#endif

bams_info *bams_get_info (void);
BAMS_VAR_FUNC_DEF (u8, uart_flag)
BAMS_VAR_FUNC_DEF (u8, fire_comm_status)
BAMS_VAR_FUNC_DEF (u8, fire_work_status)
BAMS_VAR_FUNC_DEF (u8, water_status)
BAMS_VAR_FUNC_DEF (u8, water_level)
BAMS_VAR_FUNC_DEF (u8, stop_status)
BAMS_VAR_FUNC_DEF (u8, air_status)
BAMS_VAR_FUNC_DEF (u8, toxic_air)
BAMS_VAR_FUNC_DEF (u8, can2_id)
BAMS_VAR_FUNC_DEF (u8, up_reboot)
BAMS_VAR_FUNC_DEF (u8, up_flag)
BAMS_VAR_FUNC_DEF (u32, up_len)
BAMS_VAR_FUNC_DEF (u16, up_left_len)
BAMS_VAR_FUNC_DEF (u8, rack_select_id)
BAMS_VAR_FUNC_DEF (u8, rack_info_id)
BAMS_VAR_FUNC_DEF (u8, par_set_id)
BAMS_VAR_FUNC_DEF (u8, vol_page)
BAMS_VAR_FUNC_DEF (u8, temp_page)
BAMS_VAR_FUNC_DEF (u16, set_soc)
BAMS_VAR_FUNC_DEF (u8, rack_up)
BAMS_VAR_FUNC_DEF (u8, rack_can_up)
BAMS_VAR_FUNC_DEF (u32, rack_upid)
BAMS_VAR_FUNC_DEF (u32, rack_up_step)
BAMS_VAR_FUNC_DEF (u32, real_up_len)

void process_wnet_update (unsigned char s, unsigned char *buf,
                          unsigned short len);
void process_rack_update (SOCKET s, uint8 *buf, uint16 len);
void process_wnet_http (SOCKET s, uint8 *buf, uint16 len);
void parse_http_request (st_http_request *request, u_char *buf);
void make_http_response_head (unsigned char *buf, char type, uint32 len);
void make_basic_config_setting_json_callback (int8 *buf, CONFIG_MSG msg);
// void make_basic_info_json_callback(int8* buf);
void   mid (char *src, char *s1, char *s2, char *sub);
u32    atoi32 (char *str, u16 base);
void   make_basic_config_setting_json_callback (int8 *buf, CONFIG_MSG msg);
void   reboot (void);
void   make_update_cgi_response (uint16 delay, int8 *url, uint16 port,
                                 int8 *cgi_response_buf);
uint32 get_GD32_crc (uint32 *start_addr, uint32 length);

extern char wnet_recvbuf[2050]; // 接收缓存
extern char wnet_sendbuf[1460];

////////////////////////////////////////////////////////////////////////////////////////////////////

#endif
