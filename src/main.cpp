#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <driver/uart.h>
#include "kt.h"
#include "config.h"
#include "ui.h"

static constexpr auto PORT=UART_NUM_2;
static constexpr uint32_t N=8192;
static WebServer web(80);
static kt::Rx rx, demo;
static bool ready=false;
static uint32_t stamps[N], head=0, count=0, runId;
static uint8_t bytesIn[N];
static char ssid[24];

bool initUART(){
  pinMode(17,INPUT); // no TX, including during normal UART2 use
  pinMode(16,INPUT_PULLUP);
  uart_config_t cfg={};
  cfg.baud_rate=9600;
  cfg.data_bits=UART_DATA_8_BITS; cfg.parity=UART_PARITY_DISABLE;
  cfg.stop_bits=UART_STOP_BITS_1; cfg.flow_ctrl=UART_HW_FLOWCTRL_DISABLE;
  cfg.source_clk=UART_SCLK_APB;
  return uart_param_config(PORT,&cfg)==ESP_OK &&
    uart_set_pin(PORT,UART_PIN_NO_CHANGE,16,UART_PIN_NO_CHANGE,UART_PIN_NO_CHANGE)==ESP_OK &&
    uart_driver_install(PORT,4096,0,0,nullptr,0)==ESP_OK;
}
void sample(){
  uint8_t chunk[128];
  if(ready) {
    int n=uart_read_bytes(PORT,chunk,sizeof(chunk),0);
    uint32_t t=millis();
    for(int i=0;i<n;++i){
      stamps[head]=t;bytesIn[head]=chunk[i];head=(head+1)%N;
      if(count<N)++count;
      rx.push(chunk[i],t);
    }
    rx.tick(t);
  }
  static uint32_t lastDemo=0;
  uint32_t t=millis();
  if(t-lastDemo>=100){
    lastDemo=t;
    kt::demoFrame(chunk,t);
    for(int i=0;i<12;i++)demo.push(chunk[i],t);
  }
}
void status(){
  bool sim=web.arg("demo")=="1";
  const kt::Rx& d=sim?demo:rx;
  uint32_t now=millis();
  char b[720],hex[40]={},raw[80]={};
  if(d.good) for(int i=0;i<12;i++) snprintf(hex+3*i,4,"%02X ",d.frame[i]);
  int len=sim?0:(count>24?24:int(count));
  for(int i=0;i<len;i++) snprintf(raw+3*i,4,"%02X ",bytesIn[(head+N-len+i)%N]);
  snprintf(b,sizeof b,
   "{\"sim\":%d,\"ready\":%d,\"ok\":%d,\"up\":%lu,\"age\":%lu,\"ms\":%u,"
   "\"err\":%u,\"brake\":%d,\"power\":%u,\"bars\":%u,\"sum\":%u,"
   "\"zeros\":%lu,\"bytes41\":%lu,"
   "\"total\":%lu,\"good\":%lu,\"bad\":%lu,\"cut\":%lu,\"flash\":%lu,\"heap\":%lu,"
   "\"hex\":\"%s\",\"raw\":\"%s\",\"ssid\":\"%s\",\"run\":%lu}",
   sim,ready,d.fresh(now),(unsigned long)now,(unsigned long)(now-d.last),d.period(),
   d.frame[5],!!(d.frame[7]&32),d.frame[8],d.frame[1],d.variant,
   (unsigned long)d.zeros,(unsigned long)d.bytes41,
   (unsigned long)d.total,(unsigned long)d.good,(unsigned long)d.bad,(unsigned long)d.truncated,
   (unsigned long)ESP.getFlashChipSize(),(unsigned long)ESP.getFreeHeap(),
   hex,raw,ssid,(unsigned long)runId);
  web.sendHeader("Cache-Control","no-store");
  web.send(200,"application/json",b);
}
void capture(){
  // Frozen snapshot. UART driver buffers data during this synchronous response.
  web.sendHeader("Content-Disposition","attachment; filename=KT-RX.csv");
  web.sendHeader("Cache-Control","no-store");
  web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  web.send(200,"text/csv","");web.sendContent("index,read_ms,hex\r\n");
  char buf[1024]; size_t pos=0;
  for(uint32_t i=0;i<count && web.client().connected();i++){
    uint32_t j=(head+N-count+i)%N;
    pos+=snprintf(buf+pos,sizeof(buf)-pos,"%lu,%lu,%02X\r\n",
     (unsigned long)(rx.total-count+i),(unsigned long)stamps[j],bytesIn[j]);
    if(pos>sizeof(buf)-40){web.sendContent(buf,pos);pos=0;}
  }
  if(pos)web.sendContent(buf,pos);
  web.sendContent("");
}
void setup(){
  Serial.begin(115200);
  ready=initUART();
  WiFi.persistent(false);
  WiFi.mode(WIFI_AP);
  snprintf(ssid,sizeof ssid,"KT-Display-%04X",(unsigned)(ESP.getEfuseMac()>>32)&65535u);
  bool ap=WiFi.softAP(ssid,KT_PASSWORD,6,0,2);
  runId=esp_random();
  Serial.printf("\nKT Display 0.1.1-dev / ESP32 / flash=%u / heap=%u\n",ESP.getFlashChipSize(),ESP.getFreeHeap());
  Serial.printf("RX16 9600 8N1: %s / TX OFF / AP: %s / %s / http://%s/\n",ready?"ready":"failed",ap?"ready":"failed",ssid,WiFi.softAPIP().toString().c_str());
  web.on("/",HTTP_GET,[]{web.send_P(200,"text/html; charset=utf-8",PAGE);});
  web.on("/data",HTTP_GET,status);
  web.on("/rx.csv",HTTP_GET,capture);
  web.onNotFound([]{web.send(404,"text/plain","404");});
  web.begin();
}
void loop(){sample();web.handleClient();delay(1);}
