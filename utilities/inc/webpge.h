
/**
******************************************************************************
* @file   webpge.h
* @author  WIZnet Software Team
* @version V1.0
* @date    2015-xx-xx
* @brief   web服务器现在的内容
* @attention
******************************************************************************
**/

#ifndef __WEBPAGE_H
#define __WEBPAGE_H

#define CONFIG_HTML "<!DOCTYPE html>"                                                                                         \
                    "<html>"                                                                                                  \
                    "<head>"                                                                                                  \
                    "<title>4G模块网页配置</title>"                                                                           \
                    "<meta http-equiv='Content-Type' content='text/html; charset=GB2312'/>"                                   \
                    "<style type='text/css'>"                                                                                 \
                    "body {text-align:left; background-color:#c0deed;font-family:Verdana;}"                                   \
                    "#main {margin-right:auto;margin-left:auto;margin-top:30px;}"                                             \
                    "label{display:inline-block;width:150px;}"                                                                \
                    "#main h3{color:#66b3ff; text-decoration:underline;}"                                                     \
                    "</style>"                                                                                                \
                    "<script>"                                                                                                \
                    "function $(id) { return document.getElementById(id); };"                                                 \
                    "function settingsCallback(o) {"                                                                          \
                    "if ($('txtVer')) $('txtVer').value = o.ver;"                                                             \
                    "if ($('txtMac')) $('txtMac').value = o.mac;"                                                             \
                    "if ($('txtIp')) $('txtIp').value = o.ip;"                                                                \
                    "if ($('txtSub')) $('txtSub').value = o.sub;"                                                             \
                    "if ($('txtGw')) $('txtGw').value = o.gw;"                                                                \
                    "if ($('txtDns')) $('txtDns').value = o.dns;"                                                             \
                    "if ($('hidcfgpwd')) $('hidcfgpwd').value = o.cfgpwd;"                                                    \
                    "};"                                                                                                      \
                    "function submit_pwd(act) {"                                                                              \
                    "if($('txtcfgpwd').value != $('hidcfgpwd').value) {"                                                      \
                    "alert('密码错误');"                                                                                      \
                    "}else{"                                                                                                  \
                    "inset.action = act;"                                                                                     \
                    "inset.submit(); }"                                                                                       \
                    "};"                                                                                                      \
                    "</script>"                                                                                               \
                    "</head>"                                                                                                 \
                    "<body>"                                                                                                  \
                    "<div id='main'>"                                                                                         \
                    "<div style='background:snow; display:block;padding:10px 20px;'>"                                         \
                    "<h3>4G模块配置网络参数</h3>"                                                                             \
                    "<form name='inset' id='frmSetting' method='POST'>"                                                       \
                    "<p><label for='txtIp'>MCU的IP地址:</label><input type='text' id='txtIp' name='ip' size='16' /></p>"      \
                    "<p><label for='txtSub'>MCU的子网掩码:</label><input type='text' id='txtSub' name='sub' size='16' /></p>" \
                    "<p><label for='txtGw'>默认网关:</label><input type='text' id='txtGw' name='gw' size='16' /></p>"         \
                    "<p><label for='txtcfgpwd' style='width:160px;display:inline-block;'>请输入配置密码:</label>"             \
                    "<input type='password' id='txtcfgpwd' name='bms_cfgpwd' size='10' />"                                    \
                    "<input type='hidden' id='hidcfgpwd' name='bms_hidcfgpwd'>"                                               \
                    "<input type='button' value='保存并重启' onclick=\"submit_pwd('config.cgi')\" /></p>"                     \
                    "</form>"                                                                                                 \
                    "<h3>4G模块程序更新</h3>"                                                                                 \
                    "<form id='frmupdate' method='post' action='upload.cgi' enctype='multipart/form-data'>"                   \
                    "选择一个文件:"                                                                                           \
                    "<input type='file' name='uploadFile' />"                                                                 \
                    "<br/><br/>"                                                                                              \
                    "<input type='submit' value='更新' />"                                                                    \
                    "</form>"                                                                                                 \
                    "</div>"                                                                                                  \
                    "</div>"                                                                                                  \
                    "<div style='margin:5px 5px;'>"                                                                           \
                    "&copy; 2022 电控开发部"                                                                                  \
                    "</div>"                                                                                                  \
                    "<script type='text/javascript' src='lan8720.js'></script>"                                               \
                    "</body>"                                                                                                 \
                    "</html>"

#endif
