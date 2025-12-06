#ifndef BAMS_VAR_FUNC_IMPL
#define BAMS_VAR_FUNC_IMPL
#endif

#include "lan8720_wnet.h"
#include "FreeRTOS.h"
#include "gd32f4xx_crc.h"
#include "hello_gigadevice.h"
#include "stmflash.h"
#include "string.h"
#include "task.h"
#include "webpge.h"

uint32     wnet_up_len      = 0;
uint32     wnet_up_iap_addr = IAP_DOWNLOAD_ADDR;
CONFIG_MSG dp83848_msg      = {{0x12, 0x32, 0x6C, 0xA2, 0x44, 0x6E},
                               {192, 168, 1, 87},
                               {255, 255, 255, 0},
                               {192, 168, 1, 1},
                               {114, 114, 114, 114},
                               {0, 0, 0, 0},
                               {1, 0, 0, 0}};

char wnet_recvbuf[2050] = {0}; // 接收缓存
char wnet_sendbuf[1460] = {0};

void process_wnet_update (unsigned char s, unsigned char *buf, unsigned short len)
{
    uint8 *up_temp  = NULL;
    uint32 left_len = bams_get_up_len() - wnet_up_len;
    uint32 rec_len = 0, iap_crc = 0, real_len = 0;
    uint32 crc_value = 0;

    if (left_len == bams_get_up_len())
    {
        up_temp = (uint8 *) strstr ((char *) buf, IAP_FILE_NAME);
        if (up_temp == NULL)
        {
            bams_set_up_flag (0);
            reboot();
        }
        up_temp = (uint8 *) strstr ((char *) buf, "Content-Disposition");
        rec_len = up_temp - buf + 4;
        bams_set_up_left_len ((uint16) rec_len);

        up_temp = (uint8 *) strstr ((char *) buf, "octet-stream");
        up_temp += strlen ("octet-stream");
        up_temp += 4;
        rec_len = len - (up_temp - buf);
        //        stm_flash_write_Byte(wnet_up_iap_addr, up_temp, rec_len);
        wnet_up_iap_addr += rec_len;
        wnet_up_len += len;
        bams_set_real_up_len (rec_len);
    }
    else if (left_len > len)
    {
        if (left_len - len <= bams_get_up_left_len())
        {
            rec_len = left_len - bams_get_up_left_len();
            bams_set_up_flag (0);
            wnet_up_len = 0;
        }
        else
        {
            rec_len = len;
            wnet_up_len += rec_len;
        }

        //        stm_flash_write_Byte(wnet_up_iap_addr, buf, rec_len);
        wnet_up_iap_addr += rec_len;

        real_len = bams_get_real_up_len() + rec_len;
        bams_set_real_up_len (real_len);
    }
    else
    {
        rec_len = left_len - bams_get_up_left_len();
        //        stm_flash_write_Byte(wnet_up_iap_addr, buf, rec_len);
        wnet_up_iap_addr += rec_len;
        real_len = bams_get_real_up_len() + rec_len;
        bams_set_real_up_len (real_len);
        bams_set_up_flag (0);
        wnet_up_len = 0;
    }
    if (bams_get_up_flag() == 0)
    {
        crc_value = get_GD32_crc ((uint32 *) IAP_DOWNLOAD_ADDR, (bams_get_real_up_len() - 4));
        iap_crc   = *(uint32 *) (wnet_up_iap_addr - 4);
        if (iap_crc == crc_value)
        {
            //            stm_flash_write_word(IAP_DOWNLOAD_LEN, (bams_get_real_up_len() - 4));
        }
        //        reboot();
    }
}

void process_wnet_http (SOCKET s, uint8 *buf, uint16 len)
{
    int8 req_name[32] = {
        0x00,
    };
    uint16 send_len = 0, rec_len = 0;
    char   tmp_buf[10] = {
        0x00,
    };
    uint8           *http_response; /*定义一个http响应报文的指针*/
    int8            *name = NULL, *up_temp = NULL, *up_name = NULL;
    st_http_request *http_request; /*定义http请求报文头的结构体指针*/
    unsigned long    file_len = 0;
    memset (wnet_sendbuf, 0x00, MAX_URI_SIZE);
    http_response = (uint8 *) wnet_recvbuf;
    http_request  = (st_http_request *) wnet_sendbuf;
    parse_http_request (http_request, buf);
    switch (http_request->METHOD)
    {
        case METHOD_ERR: /*请求报文头错误*/
            memcpy (http_response, ERROR_REQUEST_PAGE, sizeof (ERROR_REQUEST_PAGE));
            tcp_server_send (s, (const char *) http_response, strlen ((const char *) http_response), 0);
            break;

        case METHOD_HEAD: /*HEAD请求方式*/

        case METHOD_GET: /*GET请求方式*/
            name = http_request->URI;

            if (strcmp (name, "/update.htm") == 0 || (strcmp (name, "/update.html") == 0))
            {
                file_len = strlen (CONFIG_HTML);
                make_http_response_head ((uint8 *) http_response, PTYPE_HTML, file_len);
                tcp_server_send (s, (const char *) http_response, strlen ((char const *) http_response), 0);
                send_len = 0;
                while (file_len)
                {
                    if (file_len > 1024)
                    {
                        tcp_server_send (s, (const char *) CONFIG_HTML + send_len, 1024, 0);
                        send_len += 1024;
                        file_len -= 1024;
                    }
                    else
                    {
                        tcp_server_send (s, (const char *) CONFIG_HTML + send_len, file_len, 0);
                        send_len += file_len;
                        file_len -= file_len;
                    }
                }
            }
            else if (strcmp (name, "/lan8720.js") == 0)
            {
                memset (wnet_sendbuf, 0, MAX_URI_SIZE);
                make_basic_config_setting_json_callback (wnet_sendbuf, dp83848_msg);
                sprintf ((char *) http_response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length:%d\r\n\r\n%s", strlen (wnet_sendbuf), wnet_sendbuf);
                tcp_server_send (s, (const char *) http_response, strlen ((char const *) http_response), 0);
            }
            break;

        case METHOD_POST:                                /*POST请求*/
            mid (http_request->URI, "/", " ", req_name); /*获取该请求的文件名*/
            if (strcmp (req_name, "config.cgi") == 0)
            {
                //                cgi_ipconfig(http_request, &dp83848_msg);												/*将配置信息写进单片机eeprom*/
                make_update_cgi_response (8, (int8 *) dp83848_msg.lip, WNET_PORT, wnet_sendbuf);                                                                    /*生成响应的文本部分*/
                sprintf ((char *) http_response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length:%d\r\n\r\n%s", strlen (wnet_sendbuf), wnet_sendbuf); /*发送http响应*/
                tcp_server_send (s, (const char *) http_response, strlen ((char *) http_response), 0);
                vTaskDelay (1000);
                reboot(); /*重启标志位置1*/
                return;
            }
            else if (strcmp (req_name, "upload.cgi") == 0)
            {
                bams_set_up_flag (1);
                bams_set_real_up_len (0);
                // CRC_ResetDR();
                crc_data_register_reset();

                mid (http_request->URI, "Content-Length: ", "\r\n", tmp_buf);
                bams_set_up_len (atoi32 (tmp_buf, 10));

                up_temp = strstr (http_request->URI, IAP_FILE_NAME);
                if (up_temp != 0x0)
                {
                    up_name = strstr (http_request->URI, "octet-stream");
                    if (up_name == NULL)
                    {
                        bams_set_up_flag (0);
                        // closesocket(s);
                        reboot();
                    }
                    up_temp += strlen ("octet-stream");
                    up_temp += 4;
                    rec_len = len - (up_temp - http_request->URI);

                    //                    stm_flash_write_Byte(wnet_up_iap_addr, (uint8 *)up_temp, rec_len);
                    wnet_up_iap_addr += rec_len;
                    wnet_up_len += len; // MAX_BAX_SIZE;

                    up_temp = strstr ((char *) http_request->URI, "Content-Disposition");
                    up_name = strstr ((char *) http_request->URI, "Keep-Alive");
                    up_name += 4;
                    rec_len = up_temp - up_name;
                    bams_set_up_left_len ((uint16) rec_len);
                }
                make_update_cgi_response (40, (int8 *) dp83848_msg.lip, WNET_PORT, wnet_sendbuf);                                                                   /*生成响应的文本部分*/
                sprintf ((char *) http_response, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length:%d\r\n\r\n%s", strlen (wnet_sendbuf), wnet_sendbuf); /*发送http响应*/
                tcp_server_send (s, (const char *) http_response, strlen ((char *) http_response), 0);
            }
            break;

        default:
            break;
    }
}

/**
 *@brief		  解析每一个http响应
 *@param		  request： 定义一个指针
 *@return	  无
 */
void parse_http_request (st_http_request *request, u_char *buf)
{
    char *nexttok;
    nexttok = strtok ((char *) buf, " ");
    if (!nexttok)
    {
        request->METHOD = METHOD_ERR;
        return;
    }
    if (!strcmp (nexttok, "GET") || !strcmp (nexttok, "get"))
    {
        request->METHOD = METHOD_GET;
        nexttok         = strtok (NULL, " ");
    }
    else if (!strcmp (nexttok, "HEAD") || !strcmp (nexttok, "head"))
    {
        request->METHOD = METHOD_HEAD;
        nexttok         = strtok (NULL, " ");
    }
    else if (!strcmp (nexttok, "POST") || !strcmp (nexttok, "post"))
    {
        nexttok = strtok (NULL, "\0"); // 20120316
        // nexttok = strtok(NULL," ");
        request->METHOD = METHOD_POST;
    }
    else
    {
        request->METHOD = METHOD_ERR;
    }
    if (!nexttok)
    {
        request->METHOD = METHOD_ERR;
        return;
    }
    strcpy (request->URI, nexttok);
}

/**
 *@brief		  执行一个答复，如 html, gif, jpeg,etc.
 *@param		  buf- 答复数据
 *@param			type- 答复数据类型
 *@param			len-  答复数据长度
 *@return	  无
 */
void make_http_response_head (unsigned char *buf, char type, uint32 len)
{
    char *head;
    char  tmp[10];
    memset (buf, 0x00, MAX_URI_SIZE);
    /* 文件类型*/
    if (type == PTYPE_HTML)
        head = RES_HTMLHEAD_OK;
    else if (type == PTYPE_GIF)
        head = RES_GIFHEAD_OK;
    else if (type == PTYPE_TEXT)
        head = RES_TEXTHEAD_OK;
    else if (type == PTYPE_JPEG)
        head = RES_JPEGHEAD_OK;
    else if (type == PTYPE_FLASH)
        head = RES_FLASHHEAD_OK;
    else if (type == PTYPE_MPEG)
        head = RES_MPEGHEAD_OK;
    else if (type == PTYPE_PDF)
        head = RES_PDFHEAD_OK;

    sprintf (tmp, "%ld", len);
    strcpy ((char *) buf, head);
    strcat ((char *) buf, tmp);
    strcat ((char *) buf, "\r\n\r\n");
    // printf("%s\r\n", buf);
}

/**
 *@brief	 	字符串处理
 *@param		src目标字符串 s1 s2操作字符串
 *@return	无
 */
void mid (char *src, char *s1, char *s2, char *sub)
{
    char *sub1 = NULL;
    char *sub2 = NULL;
    u16   n    = 0;

    sub1 = strstr (src, s1);
    if (sub1 != NULL)
    {
        sub1 += strlen (s1);
    }
    sub2 = strstr (sub1, s2);
    if (sub2 != NULL)
    {
        n = sub2 - sub1;
        strncpy (sub, sub1, n);
    }
    sub[n] = 0;
}

/**
 *@brief	 	把十进制数转化为字符型
 *@param		c:要转化十进制数据
 *@return	返回一个字符型数据
 */
char c2d (u8 c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return 10 + c - 'a';
    if (c >= 'A' && c <= 'F')
        return 10 + c - 'A';

    return (char) c;
}

/**
 *@brief	 	字符转转化为32位整型函数
 *@param		str:要转化字符串， base:
 *@return	num:返回转化后的整型数
 */
u32 atoi32 (char *str, u16 base)
{
    u32 num = 0;
    while (*str != 0)
        num = num * base + c2d (*str++);
    return num;
}

/**
 *@brief		将基本的配置信息设置到json_callback
 *@param		无
 *@return	无
 */
void make_basic_config_setting_json_callback (int8 *buf, CONFIG_MSG msg)
{
    sprintf (buf,
             "settingsCallback({\"ver\":\"%d.%d.%d.%d\", \"mac\":\"%02X:%02X:%02X:%02X:%02X:%02X\", \"ip\":\"%d.%d.%d.%d\",\
							\"gw\":\"%d.%d.%d.%d\", \"sub\":\"%d.%d.%d.%d\", \"dns\":\"%d.%d.%d.%d\", \"cfgpwd\":\"happy234\", \"uppwd\":\"happy345\",});",
             msg.sw_ver[0], msg.sw_ver[1], msg.sw_ver[2], msg.sw_ver[3],
             msg.mac[0], msg.mac[1], msg.mac[2], msg.mac[3], msg.mac[4], msg.mac[5],
             msg.lip[0], msg.lip[1], msg.lip[2], msg.lip[3],
             msg.gw[0], msg.gw[1], msg.gw[2], msg.gw[3],
             msg.sub[0], msg.sub[1], msg.sub[2], msg.sub[3],
             msg.dns[0], msg.dns[1], msg.dns[2], msg.dns[3]);
}

void reboot (void)
{
    /*
  pFunction Jump_To_Application;
  uint32 JumpAddress;
//  DEBUG(" 系统重启中……\r\n");
  JumpAddress = *(vu32*) (0x00000004);
  Jump_To_Application = (pFunction) JumpAddress;
  Jump_To_Application();*/
    __set_FAULTMASK (1); //  关闭所有中断
    NVIC_SystemReset();  //  复位
}

void make_update_cgi_response (uint16 delay, int8 *url, uint16 port, int8 *cgi_response_buf)
{
    sprintf (cgi_response_buf, "<html><head><title>iWeb - Configuration</title><script language=javascript>j=%d;function func(){document.getElementById('delay').innerText=' '+j + ' ';j--;setTimeout('func()',1000);if(j==0)location.href='http://%d.%d.%d.%d:%d/update.html';}</script></head><body onload='func()'>please wait for a while, the module will refresh in<span style='color:red;' id='delay'></span> seconds.</body></html>", delay, url[0], url[1], url[2], url[3], port);
    return;
}

bams_info g_bams_info = {0};

bams_info *bams_get_info (void)
{
    return &g_bams_info;
}

uint32 gd32_crc_i = 0, gd32_crc_j = 0;

uint32 get_GD32_crc (uint32 *start_addr, uint32 length)
{
    gd32_crc_j = length / 4U;
    for (gd32_crc_i = 0U; gd32_crc_i < gd32_crc_j; gd32_crc_i++)
    {
        CRC_DATA = (*((uint32_t *) start_addr + gd32_crc_i));
    }
    return CRC_DATA;
}
