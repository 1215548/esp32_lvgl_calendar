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
String ssq_num="";
String day_of_year="";
String Temp_h="",Temp_l="";
String now_time="";
String now_date="";

void setClock() {
  configTime(0, 0, "pool.ntp.org");

  Serial.print(F("Waiting for NTP time sync: "));
  time_t nowSecs = time(nullptr);
  while (nowSecs < 8 * 3600 * 2) {
    delay(500);
    Serial.print(F("."));
    yield();
    nowSecs = time(nullptr);
  }

  Serial.println();
  struct tm timeinfo;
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
  }
  Serial.println(" connected");

  setClock();
}
void ssq_json_data(String rdata) {

  StaticJsonDocument<384> doc;

  DeserializationError error = deserializeJson(doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = doc["code"];        // 1
  const char* msg = doc["msg"];  // "数据返回成功！"

  JsonObject data_0 = doc["data"][0];
  String data_0_openCode = data_0["openCode"];  // "02,08,09,18,19,21+03"
  String data_0_code = data_0["code"];          // "ssq"
  String data_0_expect = data_0["expect"];      // "2023074"
  String data_0_name = data_0["name"];          // "双色球"
  String data_0_time = data_0["time"];          // "2023-06-29 21:15:00"
  Serial.println(data_0_openCode);

}
void jieqi_json_data(String rdata) {
  // String input;

  StaticJsonDocument<768> doc;

  DeserializationError error = deserializeJson(doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = doc["code"];        // 1
  const char* msg = doc["msg"];  // "数据返回成功！"

  JsonObject data = doc["data"];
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
}
void oil_json_data(String rdata) {

  StaticJsonDocument<256> doc;

  DeserializationError error = deserializeJson(doc, rdata);

  if (error) {
    Serial.print("deserializeJson() failed: ");
    Serial.println(error.c_str());
    return;
  }

  int code = doc["code"];        // 1
  const char* msg = doc["msg"];  // "数据返回成功！"

  JsonObject data = doc["data"];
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
}
struct _json_cb_t
{
  String str;
  void(*f)(String rdata);
};
String ssq_url="https://www.mxnzp.com/api/lottery/common/history?code=ssq&size=1&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
String oil_url = "https://www.mxnzp.com/api/oil/search?province=%E7%A6%8F%E5%BB%BA&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
String holiday_url = "https://www.mxnzp.com/api/holiday/single/20230629?ignoreHoliday=false&app_id=muttahhdpjotunfi&app_secret=WG91YlNSRkYxU0JXbWJUV0NGYnlxdz09";
struct _json_cb_t json_cb_t[3];
void json_cb_t_init(void)
{

  json_cb_t[0].str=ssq_url;
  json_cb_t[0].f=ssq_json_data;
  json_cb_t[1].str=oil_url;
  json_cb_t[1].f=oil_json_data;
  json_cb_t[2].str=holiday_url;
  json_cb_t[2].f=jieqi_json_data;

}
void wifi_loop() {
  WiFiClientSecure* client = new WiFiClientSecure;
  static int i=0;
  i++;
  i%=3;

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
               json_cb_t[i].f(payload);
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
  Serial.println("Waiting 10s before the next round...");
  delay(10000);
}
void setup()
{
  wifi_setup();
}
void loop()
{
  wifi_loop();

}