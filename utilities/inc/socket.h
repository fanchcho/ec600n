
#ifndef _SOCKET_H_
#define _SOCKET_H_

#include "types.h"

/*Socket 端口选择，可按自己的习惯定义*/
// #define SOCK_BAMS          2

#define SOCK_HTTPS 0
#define SOCK_HMI   1 // 0
// #define SOCK_PCS1          1
// #define SOCK_PCS2          2
#define SOCK_DEBUG 3
#define SOCK_IO1   4 // 网络IO 1
#define SOCK_IO2   5 // 网络IO 2
#define SOCK_EMS   6
#define SOCK_PCS   7

// #define SOCK_HUMTEM			  0
// #define SOCK_PING			  0
// #define SOCK_TCPC             1
// #define SOCK_UDPS             2
// #define SOCK_WEIBO      	  2
// #define SOCK_DHCP             3
// #define SOCK_HTTPS            4
// #define SOCK_DNS              5
// #define SOCK_SMTP             6
// #define SOCK_NTP              7
// #define NETBIOS_SOCK    6 //在netbios.c已定义

#ifdef __MACRAW__
void   macraw_open (void);
uint16 macraw_send (const uint8 *buf, uint16 len); // Send data (MACRAW)
uint16 macraw_recv (uint8 *buf, uint16 len);       // Recv data (MACRAW)
#endif

#endif
/* _SOCKET_H_ */
