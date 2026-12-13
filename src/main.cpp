#include <Arduino.h>
#include <EEPROM.h>
#include "control.h"

struct Record { Calibration c; uint16_t crc; } data;
Controller controller;
uint16_t crc(const Calibration &c){
    uint16_t r=0xffff;
    const uint8_t *p=(const uint8_t*)&c;
    for(unsigned i=0;i<sizeof c;i++){
        r^=p[i];
        for(int j=0;j<8;j++) r=(r>>1)^((r&1)?0xa001:0);
    }
    return r;
}
void motor(byte pwm,byte a,byte b,int v){
    analogWrite(pwm,0);
    digitalWrite(a,v>0);
    digitalWrite(b,v<0);
    analogWrite(pwm,abs(v));
}
void drive(Drive d){
    motor(5,7,8,d.left);
    motor(6,9,10,d.right);
}
bool ready=false, running=false;
void setup(){
    for(byte p=5;p<=10;p++) pinMode(p,OUTPUT);
    drive({0,0});
    Serial.begin(115200);
    EEPROM.get(0,data);
    ready=data.c.valid() && data.crc==crc(data.c);
    Serial.println(ready?F("READY"):F("CAL REQUIRED"));
}
void calibrate(){
    Calibration c={};
    for(auto &v:c.low) v=1023;
    Serial.println(F("Sweep 5s"));
    uint32_t start=millis();
    while(millis()-start<5000){
        for(int i=0;i<6;i++){
            uint16_t v=analogRead(A0+i);
            c.low[i]=min(c.low[i],v);
            c.high[i]=max(c.high[i],v);
        }
    }
    while(Serial.available()) Serial.read();
    ready=false;
    if(c.valid()){
        data={c,crc(c)};
        EEPROM.put(0,data);
        EEPROM.get(0,data);
        ready=data.c.valid() && data.crc==crc(c) && data.crc==crc(data.c);
    }
    Serial.println(ready?F("READY"):F("CAL FAILED"));
}
void loop(){
    if(Serial.available()){
        char cmd=Serial.read();
        if(cmd=='s'||cmd=='c'){
            running=false; drive({0,0});
            if(cmd=='c') calibrate();
        }else if(cmd=='g' && ready && !running){
            controller=Controller(); running=true;
        }
    }
    static uint32_t last;
    uint32_t t=millis();
    if(!running || t-last<10) return;
    last=t;
    uint16_t raw[6];
    for(int i=0;i<6;i++) raw[i]=analogRead(A0+i);
    float x=0;
    bool ok=position(data.c,raw,x);
    drive(controller.step(ok,x,t));
    if(controller.locked){running=false;Serial.println(F("LOST"));}
}
