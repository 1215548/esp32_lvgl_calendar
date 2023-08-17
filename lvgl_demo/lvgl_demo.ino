#include <lvgl.h>
#include <TFT_eSPI.h>
#include <lv_examples.h>

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include "ArduinoJson.h"
const char* rootCACertificate =
  "-----BEGIN CERTIFICATE-----\n"
  "MIIEMjCCAxqgAwIBAgIBATANBgkqhkiG9w0BAQUFADB7MQswCQYDVQQGEwJHQjEb\n"
  "MBkGA1UECAwSR3JlYXRlciBNYW5jaGVzdGVyMRAwDgYDVQQHDAdTYWxmb3JkMRow\n"
  "GAYDVQQKDBFDb21vZG8gQ0EgTGltaXRlZDEhMB8GA1UEAwwYQUFBIENlcnRpZmlj\n"
  "YXRlIFNlcnZpY2VzMB4XDTA0MDEwMTAwMDAwMFoXDTI4MTIzMTIzNTk1OVowezEL\n"
  "MAkGA1UEBhMCR0IxGzAZBgNVBAgMEkdyZWF0ZXIgTWFuY2hlc3RlcjEQMA4GA1UE\n"
  "BwwHU2FsZm9yZDEaMBgGA1UECgwRQ29tb2RvIENBIExpbWl0ZWQxITAfBgNVBAMM\n"
  "GEFBQSBDZXJ0aWZpY2F0ZSBTZXJ2aWNlczCCASIwDQYJKoZIhvcNAQEBBQADggEP\n"
  "ADCCAQoCggEBAL5AnfRu4ep2hxxNRUSOvkbIgwadwSr+GB+O5AL686tdUIoWMQua\n"
  "BtDFcCLNSS1UY8y2bmhGC1Pqy0wkwLxyTurxFa70VJoSCsN6sjNg4tqJVfMiWPPe\n"
  "3M/vg4aijJRPn2jymJBGhCfHdr/jzDUsi14HZGWCwEiwqJH5YZ92IFCokcdmtet4\n"
  "YgNW8IoaE+oxox6gmf049vYnMlhvB/VruPsUK6+3qszWY19zjNoFmag4qMsXeDZR\n"
  "rOme9Hg6jc8P2ULimAyrL58OAd7vn5lJ8S3frHRNG5i1R8XlKdH5kBjHYpy+g8cm\n"
  "ez6KJcfA3Z3mNWgQIJ2P2N7Sw4ScDV7oL8kCAwEAAaOBwDCBvTAdBgNVHQ4EFgQU\n"
  "oBEKIz6W8Qfs4q8p74Klf9AwpLQwDgYDVR0PAQH/BAQDAgEGMA8GA1UdEwEB/wQF\n"
  "MAMBAf8wewYDVR0fBHQwcjA4oDagNIYyaHR0cDovL2NybC5jb21vZG9jYS5jb20v\n"
  "QUFBQ2VydGlmaWNhdGVTZXJ2aWNlcy5jcmwwNqA0oDKGMGh0dHA6Ly9jcmwuY29t\n"
  "b2RvLm5ldC9BQUFDZXJ0aWZpY2F0ZVNlcnZpY2VzLmNybDANBgkqhkiG9w0BAQUF\n"
  "AAOCAQEACFb8AvCb6P+k+tZ7xkSAzk/ExfYAWMymtrwUSWgEdujm7l3sAg9g1o1Q\n"
  "GE8mTgHj5rCl7r+8dFRBv/38ErjHT1r0iWAFf2C3BUrz9vHCv8S5dIa2LX1rzNLz\n"
  "Rt0vxuBqw8M0Ayx9lt1awg6nCpnBBYurDC/zXDrPbDdVCYfeU0BsWO/8tqtlbgT2\n"
  "G9w84FoVxp7Z8VlIMCFlA2zs6SFz7JsDoeA3raAVGI/6ugLOpyypEBMs1OUIJqsi\n"
  "l2D4kF501KKaU73yqWjgom7C12yxow+ev+to51byrvLjKzg6CYG1a4XXvi3tPxq3\n"
  "smPi9WIsgtRqAEFQ8TmDn5XpNpaYbg==\n"
  "-----END CERTIFICATE-----\n";
String oil_92_price="";
String oil_0_price="";
String oil_89_price="";
String oil_95_price="";
String oil_98_price="";
String ssq_num="";
String day_of_year="";
String Temp_h="",Temp_l="";
String now_time="";
String now_date="";
int wifi_connect_fla=0;
//#include "../../generated/guider_fonts/lv_font_arial_10.c"
//#include "../../generated/guider_fonts/lv_font_simsun_10.c"
// #include "../../generated/guider_fonts/guider_fonts.h"
#include "../../generated/gui_guider.h"
#include "../../generated/events_init.h"
#include "../../custom/custom.h"
lv_ui guider_ui;
TFT_eSPI tft = TFT_eSPI(); /* TFT instance */
static lv_disp_buf_t disp_buf;
static lv_color_t buf[LV_HOR_RES_MAX * 10];

#if USE_LV_LOG != 0
/* Serial debugging */
void my_print(lv_log_level_t level, const char * file, uint32_t line, const char * dsc)
{

    Serial.printf("%s@%d->%s\r\n", file, line, dsc);
    Serial.flush();
}
#endif

/* Display flushing */
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    uint32_t w = (area->x2 - area->x1 + 1);
    uint32_t h = (area->y2 - area->y1 + 1);

    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, w, h);
    tft.pushColors(&color_p->full, w * h, true);
    tft.endWrite();

    lv_disp_flush_ready(disp);
}

/***************************************************/
struct tm timeinfo;
time_t nowSecs = time(nullptr);
void setClock() {
  configTime(60*60*8, 0, "pool.ntp.org");

  Serial.print(F("Waiting for NTP time sync: "));
  
  while (nowSecs < 8 * 3600 * 2) {
    delay(500);
    Serial.print(F("."));
    yield();
    nowSecs = time(nullptr);
  }

  Serial.println();
  
  gmtime_r(&nowSecs, &timeinfo);
  Serial.print(F("Current time: "));
  Serial.print(asctime(&timeinfo));
  
}

WiFiMulti WiFiMulti;
void wifi_setup() {

  Serial.begin(115200);
  // Serial.setDebugOutput(true);

  Serial.println();
  Serial.println();
  Serial.println();

  WiFi.mode(WIFI_STA);
  WiFiMulti.addAP("CMCC-Wbw7", "f7c98ff4"); 
  // wait for WiFi connection
  
  Serial.print("Waiting for WiFi to connect...");
  
  while ((WiFiMulti.run() != WL_CONNECTED)) {
    Serial.print(".");
    wifi_connect_fla=0;
    delay(5);
  }
  Serial.println(" connected");
  lv_obj_set_hidden(guider_ui.screen_calendar_1,0);
  wifi_connect_fla=1;
  setClock();
}
StaticJsonDocument<768> ssq_doc;
void ssq_json_data(String rdata) {

  DeserializationError error = deserializeJson(ssq_doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = ssq_doc["code"];        // 1
  const char* msg = ssq_doc["msg"];  // "数据返回成功！"

  JsonObject data_0 = ssq_doc["data"][0];
  String data_0_openCode = data_0["openCode"];  // "02,08,09,18,19,21+03"
  String data_0_code = data_0["code"];          // "ssq"
  String data_0_expect = data_0["expect"];      // "2023074"
  String data_0_name = data_0["name"];          // "双色球"
  String data_0_time = data_0["time"];          // "2023-06-29 21:15:00"
  Serial.println(data_0_openCode);
  ssq_num=data_0_openCode;
}
StaticJsonDocument<1536> jieqi_doc;
void jieqi_json_data(String rdata) {
  // String input;
  DeserializationError error = deserializeJson(jieqi_doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = jieqi_doc["code"];        // 1
  const char* msg = jieqi_doc["msg"];  // "数据返回成功！"

  JsonObject data = jieqi_doc["data"];
  const char* data_date = data["date"];                        // "2023-06-29"
  int data_weekDay = data["weekDay"];                          // 4
  const char* data_yearTips = data["yearTips"];                // "癸卯"
  int data_type = data["type"];                                // 0
  const char* data_typeDes = data["typeDes"];                  // "工作日"
  const char* data_chineseZodiac = data["chineseZodiac"];      // "兔"
  const char* data_solarTerms = data["solarTerms"];            // "夏至后"
  const char* data_avoid = data["avoid"];                      // "斋醮.移徙.入宅.动土"
  const char* data_lunarCalendar = data["lunarCalendar"];      // "五月十二"
  const char* data_suit = data["suit"];                        // "祭祀.教牛马.断蚁.馀事勿取"
  int data_dayOfYear = data["dayOfYear"];                      // 180
  int data_weekOfYear = data["weekOfYear"];                    // 26
  const char* data_constellation = data["constellation"];      // "巨蟹座"
  int data_indexWorkDayOfMonth = data["indexWorkDayOfMonth"];  // 20
  Serial.printf("%d\r\n",data_dayOfYear);
  day_of_year=data_dayOfYear;
}
StaticJsonDocument<512> oil_doc;
void oil_json_data(String rdata) {

  DeserializationError error = deserializeJson(oil_doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = oil_doc["code"];        // 1
  const char* msg = oil_doc["msg"];  // "数据返回成功！"

  JsonObject data = oil_doc["data"];
  String data_province = data["province"].as<String>();  // "福建"
  String data_t0 = data["t0"].as<String>();              // "7.19"
  String data_t89 = data["t89"].as<String>();            // "6.99"
  String data_t92 = data["t92"].as<String>();            // "7.50"
  String data_t95 = data["t95"].as<String>();            // "8.01"
  String data_t98 = data["t98"].as<String>();            // "8.77"
  Serial.println(data_province);
  Serial.println(data_t0);
  Serial.println(data_t89);
  Serial.println(data_t92);
  Serial.println(data_t95);
  Serial.println(data_t98);
  oil_0_price="0#:"+data_t0;
  oil_89_price="89#:"+data_t89;
  oil_92_price="92#:"+data_t92;
  oil_95_price="95#:"+data_t95;
  oil_98_price="98#:"+data_t98;
}
StaticJsonDocument<1536> weaather_doc;
void weaather_json_data(String rdata) {
  // String input;
  DeserializationError error = deserializeJson(weaather_doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  bool success = weaather_doc["success"];   // true
  const char* city = weaather_doc["city"];  // "厦门市"

  JsonObject info = weaather_doc["info"];
  const char* info_date = info["date"];            // "2023-07-02"
  const char* info_week = info["week"];            // "星期日"
  const char* info_type = info["type"];            // "中雨"
  String info_low = info["low"];              // "26°C"
  String info_high = info["high"];            // "30°C"
  const char* info_fengxiang = info["fengxiang"];  // "东南风"
  const char* info_fengli = info["fengli"];        // "4级"

  JsonObject info_night = info["night"];
  const char* info_night_type = info_night["type"];            // "小雨"
  const char* info_night_fengxiang = info_night["fengxiang"];  // "西南风"
  const char* info_night_fengli = info_night["fengli"];        // "3级"

  JsonObject info_air = info["air"];
  int info_air_aqi = info_air["aqi"];                    // 14
  int info_air_aqi_level = info_air["aqi_level"];        // 1
  const char* info_air_aqi_name = info_air["aqi_name"];  // "优"
  const char* info_air_co = info_air["co"];              // "0"
  const char* info_air_no2 = info_air["no2"];            // "4"
  const char* info_air_o3 = info_air["o3"];              // "42"
  const char* info_air_pm10 = info_air["pm10"];          // "10"
  const char* info_air_pm2_5 = info_air["pm2.5"];        // "5"
  const char* info_air_so2 = info_air["so2"];            // "2"

  const char* info_tip = info["tip"];  // "光芒透过云缝，洒向大地~ 现在的温度比较舒适~"
  Temp_h=info_high;
  Temp_l=info_low;
  Serial.println(Temp_h);
  Serial.println(Temp_l);
}
struct _json_cb_t
{
  String str;
  void(*f)(String rdata);
};
String ssq_url="https://www.mxnzp.com/api/lottery/common/history?code=ssq&size=1&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
String oil_url = "https://www.mxnzp.com/api/oil/search?province=%E7%A6%8F%E5%BB%BA&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
String holiday_url = "https://www.mxnzp.com/api/holiday/single/20230629?ignoreHoliday=false&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
String weather_url="https://api.vvhan.com/api/weather";
struct _json_cb_t json_cb_t[10];
void json_cb_t_init(void)
{

  json_cb_t[0].str=ssq_url;
  json_cb_t[0].f=ssq_json_data;
  json_cb_t[1].str=oil_url;
  json_cb_t[1].f=oil_json_data;
  json_cb_t[2].str=holiday_url;
  json_cb_t[2].f=jieqi_json_data;
  json_cb_t[3].str=weather_url;
  json_cb_t[3].f=weaather_json_data; 
}
void wifi_loop() {
  WiFiClientSecure* client = new WiFiClientSecure;
  static int i=0;
  i++;
  i%=4;

  if (client) {
    client->setCACert(rootCACertificate);
    {
      // Add a scoping block for HTTPClient https to make sure it is destroyed before WiFiClientSecure *client is
      HTTPClient https;
      Serial.print("[HTTPS] begin...\n");
      if (https.begin(*client, json_cb_t[i].str)) {  // HTTPS
        Serial.print("[HTTPS] GET...\n");
        // start connection and send HTTP header
        int httpCode = https.GET();
        // httpCode will be negative on error
        if (httpCode > 0) {
          // HTTP header has been send and Server response header has been handled
          Serial.printf("[HTTPS] GET... code: %d\n", httpCode);

          // file found at server
          if (httpCode == HTTP_CODE_OK || httpCode == HTTP_CODE_MOVED_PERMANENTLY) {
            String payload = https.getString();
            Serial.println(payload);
            if(json_cb_t[i].f!=NULL)
            {
               json_cb_t[i].f(payload);
               
            }
            Serial.printf("i:%d\r\n",i);
            Serial.printf("json_cb_t[%d].f:%x\r\n",i,json_cb_t[i].f);
          }
        } else {
          Serial.printf("[HTTPS] GET... failed, error: %s\n", https.errorToString(httpCode).c_str());
        }

        https.end();
      } else {
        Serial.printf("[HTTPS] Unable to connect\n");
      }

      // End extra scoping block
    }

    delete client;
  } else {
    Serial.println("Unable to create client");
  }

  Serial.println();
  Serial.print("ESP.getFreeHeap():");
  Serial.println(ESP.getFreeHeap());
 
}

/***************************************************/

void smart_wifi_conf(void)
{

 if(wifi_connect_fla)
 {
   lv_obj_set_hidden(guider_ui.screen_calendar_1,0);

 }
 else
 {
   lv_obj_set_hidden(guider_ui.screen_calendar_1,1);
   
 }
}


hw_timer_t *tim1 = NULL;
int tim1_IRQ_count = 0;
void tim1Interrupt()
{//中断服务函数
  // Serial.println("haha");
  tim1_IRQ_count++;
  // Serial.println(timerAlarmEnabled(tim1));
  //smart_wifi_conf();
  lv_task_handler();
}
void tim1setup(void)//5ms
{
  tim1 = timerBegin(0, 80, true);
  timerAttachInterrupt(tim1, tim1Interrupt, true);
  timerAlarmWrite(tim1, 5000ul, true);
  timerAlarmEnable(tim1);
}
/*************************************************************************/
#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>
#include <ESPmDNS.h>   //用于设备域名 MDNS.begin("esp32")
#include <esp_wifi.h>  //用于esp_wifi_restore() 删除保存的wifi信息

#include <WiFiClientSecure.h> 
#include <HTTPClient.h>
const int baudRate = 115200;        //设置波特率
const byte DNS_PORT = 53;           //设置DNS端口号
const int webPort = 80;             //设置Web端口号
const int resetPin = 12;             //设置重置按键引脚,用于删除WiFi信息
const int LED = 2;                  //设置LED引脚
const char* AP_SSID = "ESP32";      //设置AP热点名称
const char* AP_PASS = "123456789";  //设置AP热点密码
const char* HOST_NAME = "MY_ESP";   //设置设备名
String scanNetworksID = "";         //用于储存扫描到的WiFi ID
int connectTimeOut_s = 15;          //WiFi连接超时时间，单位秒
IPAddress apIP(192, 168, 4, 1);     //设置AP的IP地址
String wifi_ssid = "";              //暂时存储wifi账号密码
String wifi_pass = "";              //暂时存储wifi账号密码

#define ROOT_HTML "<!DOCTYPE html><html><head><title>WIFI Config by ysl</title><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\"></head><style type=\"text/css\">.input{display: block; margin-top: 10px;}.input span{width: 100px; float: left; float: left; height: 36px; line-height: 36px;}.input input{height: 30px;width: 200px;}.btn{width: 120px; height: 35px; background-color: #000000; border:0px; color:#ffffff; margin-top:15px; margin-left:100px;}</style><body><form method=\"POST\" action=\"configwifi\"><label class=\"input\"><span>WiFi SSID</span><input type=\"text\" name=\"ssid\" value=\"\"></label><label class=\"input\"><span>WiFi PASS</span><input type=\"text\"  name=\"pass\"></label><input class=\"btn\" type=\"submit\" name=\"submit\" value=\"Submie\"> <p><span> Nearby wifi:</P></form>"
//定义成功页面HTML源代码
#define SUCCESS_HTML "<html><body><font size=\"10\">successd,wifi connecting...<br />Please close this page manually.</font></body></html>"

DNSServer dnsServer;        //创建dnsServer实例
WebServer server(webPort);  //开启web服务, 创建TCP SERVER,参数: 端口号,最大连接数

//初始化AP模式
void initSoftAP() {
  WiFi.mode(WIFI_AP);                                          //配置为AP模式
  WiFi.softAPConfig(apIP, apIP, IPAddress(255, 255, 255, 0));  //设置AP热点IP和子网掩码
  if (WiFi.softAP(AP_SSID, AP_PASS)) {                         //开启AP热点,如需要密码则添加第二个参数
    //打印相关信息
    Serial.println("ESP-32 SoftAP is right.");
    Serial.print("Soft-AP IP address = ");
    Serial.println(WiFi.softAPIP());
    Serial.println(String("MAC address = ") + WiFi.softAPmacAddress().c_str());
  } else {  //开启热点失败
    Serial.println("WiFiAP Failed");
    delay(1000);
    Serial.println("restart now...");
    ESP.restart();  //重启复位esp32
  }
}

//初始化DNS服务器
void initDNS() {
  //判断将所有地址映射到esp32的ip上是否成功
  if (dnsServer.start(DNS_PORT, "*", apIP)) {
    Serial.println("start dnsserver success.");
  } else {
    Serial.println("start dnsserver failed.");
  }
}

//初始化WebServer
void initWebServer() {
  //给设备设定域名esp32,完整的域名是esp32.local
  if (MDNS.begin("esp32")) {
    Serial.println("MDNS responder started");
  }
  //必须添加第二个参数HTTP_GET，以下面这种格式去写，否则无法强制门户
  server.on("/", HTTP_GET, handleRoot);                   //  当浏览器请求服务器根目录(网站首页)时调用自定义函数handleRoot处理，设置主页回调函数，必须添加第二个参数HTTP_GET，否则无法强制门户
  server.on("/configwifi", HTTP_POST, handleConfigWifi);  //  当浏览器请求服务器/configwifi(表单字段)目录时调用自定义函数handleConfigWifi处理
  server.onNotFound(handleNotFound);                      //当浏览器请求的网络资源无法在服务器找到时调用自定义函数handleNotFound处理
  //Tells the server to begin listening for incoming connections.Returns None
  server.begin();  //启动TCP SERVER
                   //server.setNoDelay(true);                                  //关闭延时发送
  Serial.println("WebServer started!");
}

//扫描WiFi
bool scanWiFi() {
  Serial.println("scan start");
  // 扫描附近WiFi
  int n = WiFi.scanNetworks();  //太多了就要五个

  Serial.println("scan done");
  if (n == 0) {
    Serial.println("no networks found");
    scanNetworksID = "no networks found";
    return false;
  } else {
    Serial.print(n);
    Serial.println(" networks found");
    for (int i = 0; i < n; ++i) {
      // Print SSID and RSSI for each network found
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? " " : "*");
      scanNetworksID += "<P>" + WiFi.SSID(i) + "</P>";
      delay(10);
    }
    return true;
  }
}

void connectToWiFi(int timeOut_s) {
  Serial.println("进入connectToWiFi()函数");
  //设置为STA模式并连接WIFI
  WiFi.mode(WIFI_STA);
  WiFi.setAutoConnect(true);  //设置自动连接
  //用字符串成员函数c_str()生成一个const char*指针，指向以空字符终止的数组,即获取该字符串的指针。
  if (wifi_ssid != "") {
    Serial.println("用web配置信息连接.");

    WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());
    wifi_ssid = "";
    wifi_pass = "";
  } else {
    Serial.println("用nvs保存的信息连接.");
    WiFi.begin();  //连接上一次连接成功的wifi
  }
  //WiFi.begin(wifi_ssid.c_str(), wifi_pass.c_str());
  int Connect_time = 0;                    //用于连接计时，如果长时间连接不成功，复位设备
  while (WiFi.status() != WL_CONNECTED) {  //等待WIFI连接成功
    Serial.print(".");
    digitalWrite(LED, !digitalRead(LED));
    delay(500);
    Connect_time++;
    if (Connect_time > 2 * timeOut_s) {  //长时间连接不上，重新进入配网页面
      digitalWrite(LED, LOW);
      Serial.println("");
      Serial.println("WIFI autoconnect fail, start AP for webconfig now...");
      wifiConfig();  //转到网页端手动配置wifi
      return;        //跳出 防止无限初始化
      //break;        //跳出 防止无限初始化
    }
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WIFI connect Success");
    Serial.printf("SSID:%s", WiFi.SSID().c_str());
    Serial.printf(", PSW:%s\r\n", WiFi.psk().c_str());
    Serial.print("LocalIP:");
    Serial.print(WiFi.localIP());
    Serial.print(" ,GateIP:");
    Serial.println(WiFi.gatewayIP());
    Serial.print("WIFI status is:");
    Serial.print(WiFi.status());
    digitalWrite(LED, HIGH);
    server.stop();
  }
}

//用于配置WiFi
void wifiConfig() {
  initSoftAP();
  initDNS();
  initWebServer();
  scanWiFi();
}

//处理网站根目录“/”(首页)的访问请求,将显示配置wifi的HTML页面
void handleRoot() {
  if (server.hasArg("selectSSID")) {
    server.send(200, "text/html", ROOT_HTML + scanNetworksID + "</body></html>");
  } else {
    server.send(200, "text/html", ROOT_HTML + scanNetworksID + "</body></html>");
  }
}
//提交数据后，返回给客户端信息函数
void handleConfigWifi() {
  //返回http状态
  //server.send(200, "text/html", SUCCESS_HTML);
  if (server.hasArg("ssid")) {  //判断是否有账号参数
    Serial.print("got ssid:");
    wifi_ssid = server.arg("ssid");  //获取html表单输入框name名为"ssid"的内容
    // strcpy(sta_ssid, server.arg("ssid").c_str());//将账号参数拷贝到sta_ssid中
    Serial.println(wifi_ssid);
  } else {  //没有参数
    Serial.println("error, not found ssid");
    server.send(200, "text/html", "<meta charset='UTF-8'>error, not found ssid");  //返回错误页面
    return;
  }
  //密码与账号同理
  if (server.hasArg("pass")) {
    Serial.print("got password:");
    wifi_pass = server.arg("pass");  //获取html表单输入框name名为"pwd"的内容
    //strcpy(sta_pass, server.arg("pass").c_str());
    Serial.println(wifi_pass);
  } else {
    Serial.println("error, not found password");
    server.send(200, "text/html", "<meta charset='UTF-8'>error, not found password");
    return;
  }
  server.send(200, "text/html", "<meta charset='UTF-8'>SSID：" + wifi_ssid + "<br />password:" + wifi_pass + "<br />已取得WiFi信息,正在尝试连接,请手动关闭此页面。");  //返回保存成功页面
  delay(2000);
  WiFi.softAPdisconnect(true);  //参数设置为true，设备将直接关闭接入点模式，即关闭设备所建立的WiFi网络。
  server.close();               //关闭web服务
  WiFi.softAPdisconnect();      //在不输入参数的情况下调用该函数,将关闭接入点模式,并将当前配置的AP热点网络名和密码设置为空值.
  Serial.println("WiFi Connect SSID:" + wifi_ssid + "  PASS:" + wifi_pass);
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("开始调用连接函数connectToWiFi()..");
    connectToWiFi(connectTimeOut_s);  //进入配网阶段
  } else {
    Serial.println("提交的配置信息自动连接成功..");
  }
}

// 设置处理404情况的函数'handleNotFound'
void handleNotFound() {  // 当浏览器请求的网络资源无法在服务器找到时通过此自定义函数处理
  handleRoot();          //访问不存在目录则返回配置页面
  //   server.send(404, "text/plain", "404: Not found");
}

//LED闪烁,led为脚号,n为次数,t为时间间隔ms
void blinkLED(int led, int n, int t) {
  for (int i = 0; i < 2 * n; i++) {
    digitalWrite(led, !digitalRead(led));
    delay(t);
  }
}

//删除保存的wifi信息,并使LED闪烁5次
void restoreWiFi() {
  delay(500);
  esp_wifi_restore();  //删除保存的wifi信息
  Serial.println("连接信息已清空,准备重启设备..");
  delay(10);
  blinkLED(LED, 5, 500);  //LED闪烁5次
  digitalWrite(LED, LOW);
}

void checkConnect(bool reConnect) {
  if (WiFi.status() != WL_CONNECTED) {
    //  Serial.println("WIFI未连接.");
    //  Serial.println(WiFi.status());
    if (digitalRead(LED) != LOW) {
      digitalWrite(LED, LOW);
    }
    if (reConnect == true && WiFi.getMode() != WIFI_AP && WiFi.getMode() != WIFI_AP_STA) {
      Serial.println("WIFI未连接.");
      Serial.println("WiFi Mode:");
      Serial.println(WiFi.getMode());
      Serial.println("正在连接WiFi...");
      connectToWiFi(connectTimeOut_s);
    }
  } else if (digitalRead(LED) != HIGH) {
    digitalWrite(LED, HIGH);
  }
}
void getntp(void)
{
  if(WiFi.status()==WL_CONNECTED)
  {
    if (!getLocalTime(&timeinfo))
    {
        Serial.println("Failed to obtain time");
        return;
    }
    
    Serial.println(&timeinfo, "%F %T %A"); // 格式化输出
  }
}








void setup()
{
     pinMode(resetPin, INPUT_PULLUP);
     lv_init();

#if USE_LV_LOG != 0
    lv_log_register_print_cb(my_print); /* register print function for debugging */
#endif

    tft.begin(); /* TFT init */
    tft.setRotation(0); /* Landscape orientation */

    uint16_t calData[5] = { 275, 3620, 264, 3532, 1 };
    // tft.setTouch(calData);

    lv_disp_buf_init(&disp_buf, buf, NULL, LV_HOR_RES_MAX * 10);

    /*Initialize the display*/
    lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = 320;
    disp_drv.ver_res = 240;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.buffer = &disp_buf;
    lv_disp_drv_register(&disp_drv);
    setup_ui(&guider_ui);
    lv_obj_set_hidden(guider_ui.screen_calendar_1,1);
    lv_task_handler();

    WiFi.hostname(HOST_NAME);  //设置设备名
    connectToWiFi(connectTimeOut_s);
    tim1setup();
    json_cb_t_init();
    //wifi_setup();
    Serial.begin(115200); /* prepare for possible serial debug */
    
    wifi_loop();
   
}
struct tm timeinfo1;
String date_ymd="";
String time_hms="";

char date_ymd_array[10];
char time_hms_array[10];
void time_update(void) {
  static uint8_t old_sec, now_sec;
  now_sec = timeinfo1.tm_sec;
  if (((now_sec+60 - old_sec)%60) >= 30) {
    old_sec = now_sec;
    setClock();
  }
  getLocalTime(&timeinfo1);

  today.year = timeinfo1.tm_year + 1900;
  today.month = timeinfo1.tm_mon + 1;
  today.day = timeinfo1.tm_mday;

  sprintf(date_ymd_array, "%02d/%02d/%02d", timeinfo1.tm_year - 100, timeinfo1.tm_mon + 1, timeinfo1.tm_mday);
  sprintf(time_hms_array, "%02d:%02d:%02d", timeinfo1.tm_hour + 0, timeinfo1.tm_min, timeinfo1.tm_sec);

  lv_label_set_text(guider_ui.screen_label_19, date_ymd_array);
  lv_label_set_text(guider_ui.screen_label_4, time_hms_array);

  // Serial.printf("%d\t%d\t%d\r\n", today.year, today.month, today.day);
  // Serial.printf("%d\t%d\t%d\r\n", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);


}
void msg_display(void)
{
  static const char* months_name[12] = { "/01  ", "/02  ", "/03  ", "/04  ", "/05  ", "/06  ", "/07  " , "/08  " , "/09  " , "/10  " , "/11  " , "/12  " };
  const char * oil_x_price[5];
  static int oil_index=0;
  oil_index++;
  oil_index%=5;
  oil_x_price[0]=oil_0_price.c_str();
  oil_x_price[1]=oil_89_price.c_str();
  oil_x_price[2]=oil_92_price.c_str();
  oil_x_price[3]=oil_95_price.c_str();
  oil_x_price[4]=oil_98_price.c_str();
  lv_calendar_set_month_names(guider_ui.screen_calendar_1, months_name);
  lv_label_set_text(guider_ui.screen_label_13,oil_x_price[oil_index]);
  lv_label_set_text(guider_ui.screen_label_16,ssq_num.c_str());
  
  lv_calendar_set_today_date(guider_ui.screen_calendar_1, &today);
	lv_calendar_set_showed_date(guider_ui.screen_calendar_1, &today);

}
int leap(int year){
	if((year%4!=0)||(year%100==0&&year%400!=0))
		return 0;
	else
		return 1;
}
void day_of_year_usage(void)
{
  char day_num_array[4];
  int day_num=0,sum=0;
  int today_is_num_day=0;
  if(leap(today.year))
    day_num=366;
  else
    day_num=365;
  sprintf(day_num_array,"%d",day_num);

  switch(today.month)
  {
    case 1:sum=0;break;
    case 2:sum=31;break;
    case 3:{sum=leap(today.year)?60:59;break;}
    case 4:sum=90;break;
    case 5:sum=120;break;
    case 6:sum=151;break;
    case 7:sum=181;break;
    case 8:sum=212;break;
    case 9:sum=243;break;
    case 10:sum=273;break;
    case 11:sum=304;break;
    case 12:sum=334;break;
  }
  today_is_num_day=sum+today.day;
  sprintf(day_num_array,"%03d",today_is_num_day);  
  lv_label_set_text(guider_ui.screen_label_7,day_num_array);
  sprintf(day_num_array,"%03d",day_num);  
  lv_label_set_text(guider_ui.screen_label_9,day_num_array);
  if(day_num!=0)
  {
    lv_bar_set_value(guider_ui.screen_bar_1,today_is_num_day*100/day_num,LV_ANIM_OFF);//atoi(day_of_year)/day_num
  }
}
void weather_display(void)
{

  lv_label_set_text(guider_ui.screen_label_5,Temp_h.c_str());
  lv_label_set_text(guider_ui.screen_label_6,Temp_l.c_str());

}

void loop()
{
  static int _10s_cnt=0;
  static int lock=0,old_hour=0;
  static int time_change_cnt=0,time_target=2;
  if(tim1_IRQ_count>=200)//1s
  {
    tim1_IRQ_count=0;
    if (WiFi.status() == WL_CONNECTED)
    {
      time_update();
      msg_display();
      day_of_year_usage();
      weather_display();
    }
    _10s_cnt++;
    Serial.printf("time_target:%d\r\n",time_target);
    Serial.printf("_10s_cnt:%d\r\n",_10s_cnt);
  }

  if(_10s_cnt>=time_target)
  {
    _10s_cnt=0;
    if (WiFi.status() == WL_CONNECTED)
    {
        time_change_cnt++;
        wifi_loop();
    }
    else
    {
      time_change_cnt=0;
    }
    // if(old_hour!=timeinfo1.tm_hour)
    // {
    //   old_hour=timeinfo1.tm_hour;
    //   lock=0;
    //   if(old_hour%2==0)
    //   {
    //     if(lock==0)
    //     {
          // wifi_loop();
      //     lock=1;
      //   }
      // }   
    // } 
  }
  if (!digitalRead(resetPin)) {
    delay(5000);
    if (!digitalRead(resetPin)) {
      Serial.println("\n按键已长按5秒,正在清空网络连保存接信息.");
      restoreWiFi();  //删除保存的wifi信息
      ESP.restart();  //重启复位esp32
      Serial.println("已重启设备.");
    }
  }
  
 // lv_task_handler(); /* let the GUI do its work */
  //delay(5);
  if (WiFi.status() == WL_CONNECTED)
  {
    lv_obj_set_hidden(guider_ui.screen_calendar_1,0);
    if(time_change_cnt<10)
    {
      time_target=2;
    }
    else
    {
      time_change_cnt=20;
      time_target=10*90;
    }
  }
  else
  {
    lv_obj_set_hidden(guider_ui.screen_calendar_1,1);

    dnsServer.processNextRequest();  //检查客户端DNS请求
    server.handleClient();           //检查客户端(浏览器)http请求
    checkConnect(true);              //检测网络连接状态，参数true表示如果断开重新连接

  }
}




