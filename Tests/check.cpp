#include "../Firmware/src/control.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(){
    Calibration c={};
    uint16_t a[6]={};
    float x=0;
    assert(!position(c,a,x));
    for(auto &v:c.high) v=1000;
    assert(!position(c,a,x));
    for(int i=0;i<6;i++){
        a[i]=1000;
        assert(position(c,a,x) && x==i-2.5f);
        a[i]=0;
    }
    for(auto &v:a)v=1000;
    assert(!position(c,a,x));
    Controller q;
    assert(q.step(false,0,0).left==0);
    assert(q.step(true,0,10).right==150);
    assert(q.step(true,-2,20).right>150);
    assert(q.step(false,0,30).left==-90);
    assert(q.step(true,0,40).left==150);
    q.step(true,2,0xfffffff0u);
    assert(q.step(false,0,100).left==90);
    assert(q.step(false,0,684).right==0);
    assert(q.step(true,0,700).left==0);
    Controller late;
    late.step(true,1,100);
    late.step(false,0,110);
    assert(late.step(true,0,800).left==0 && late.locked);
    Controller just_in_time;
    just_in_time.step(true,1,100);
    just_in_time.step(false,0,110);
    assert(just_in_time.step(true,0,799).left==150);
    Controller r;
    double e=1.8, rate=0;
    puts("seconds,error_pitch,left_pwm,right_pwm");
    for(int i=0;i<500;i++){
        for(int j=0;j<6;j++)a[j]=1000*fmax(0,1-fabs(j-2.5-e));
        assert(position(c,a,x));
        Drive d=r.step(true,x,10*i);
        assert(abs(d.left)<=255 && abs(d.right)<=255);
        printf("%.2f,%.5f,%d,%d\n",i*.01,e,d.left,d.right);
        rate+=.1*(.028*(d.right-d.left)-rate);
        e+=rate*.01;
        if(i==249)e-=1.4;
    }
    assert(fabs(e)<.1);
}
