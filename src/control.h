#pragma once
#include <stdint.h>
#include <math.h>
struct Calibration {
    uint16_t low[6],high[6];
    bool valid() const {
        for(int i=0;i<6;i++)
            if(high[i]>1023 || low[i]>1023 || high[i]<low[i]+120) return false;
        return true;
    }
};
inline float limit(float x,float bound){
    return x>bound?bound:x<-bound?-bound:x;
}
// Dark line produces larger ADC codes. Coordinates in sensor pitches.
inline bool position(const Calibration& c,const uint16_t *raw,float &x){
    float sum=0,moment=0;
    if(!c.valid()) return false;
    for(int i=0;i<6;i++){
        float v=(raw[i]-float(c.low[i]))/(c.high[i]-c.low[i]);
        if(v<0.15f) continue;
        if(v>1) v=1;
        moment+=(i-2.5f)*v;
        sum+=v;
    }
    if(sum<0.5f || sum>4.5f) return false;
    x=moment/sum;
    return true;
}
struct Drive {int left,right;};
struct Controller {
    float prev=0, integral=0, slope=0;
    int direction=1;
    bool tracking=false, locked=false, seen=false;
    uint32_t last=0;
    Drive step(bool visible,float x,uint32_t now){
        if(locked) return {0,0};
        // A late valid sample must not restart a timed-out recovery.
        if(seen && !tracking && now-last>=700){locked=true;return {0,0};}
        if(!visible){
            tracking=false;
            integral=slope=0;
            if(!seen) return {0,0};
            if(now-last>=700){locked=true;return {0,0};}
            return {90*direction,-90*direction};
        }
        float dt=(now-last)*0.001f;
        if(!tracking || dt>0.03f || dt<=0){
            prev=x; slope=integral=0; dt=0.01f;
        }
        last=now; tracking=seen=true;
        if(fabsf(x)>0.12f) direction=x>0?1:-1;
        slope+=dt/(0.03f+dt)*((x-prev)/dt-slope);
        prev=x;
        float p=68*x+1.15f*slope;
        float next=limit(integral+9*x*dt,32);
        if(fabsf(p+next)<170 || x*(p+next)<0) integral=next;
        float steer=limit(p+integral,170);
        float speed=150-0.45f*fabsf(steer);
        return {int(limit(speed+steer,255)),int(limit(speed-steer,255))};
    }
};
