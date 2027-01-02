#include "../src/kt.h"
#include <assert.h>
#include <stdio.h>
int main(){
 kt::Rx r; uint32_t t=10;
 auto send=[&](const uint8_t*b){ for(int i=0;i<12;i++)r.push(b[i],t++); };
 uint8_t b[]={0x41,0x10,0,1,0xc2,0,0,0x20,0x0c,0x11,0,0};
 b[6]=0xee; // 10 ^ 01 ^ c2 ^ 20 ^ 0c ^ 11
 assert(kt::sum(b,12)==0x41);
 r.push(1,t++);send(b);assert(!r.fresh(t)); send(b);assert(r.fresh(t)&&r.period()==450);
 uint32_t before=r.last;
 b[7]^=1;send(b);assert(r.bad==1 && r.last==before && r.frame[7]==32);b[7]^=1;
 r.push(0x41,t++);r.push(0,t++);send(b);assert(r.good==3);
 r.push(0x41,t++);t+=50;send(b);assert(r.truncated==1 && r.good==4);
 t=r.last+1000;r.tick(t);assert(!r.fresh(t));
 b[6]^=0x41;send(b);send(b);assert(r.fresh(t)&&r.variant==0);
 b[6]^=0x41;send(b);assert(!r.fresh(t));
 uint8_t wiki[]={65,16,0,0,139,0,164,2,13,0,0,0};
 // The published example disagrees with both checksum rules.
 assert(kt::sum(wiki,12)==0x71);
 auto rejected=r.bad;
 send(wiki);assert(r.good==7 && r.bad==rejected+1);
 t=UINT32_MAX-16;send(b);send(b);assert(r.fresh(t));t+=1000;assert(!r.fresh(t));
 for(int i=0;i<8;i++){kt::demoFrame(b,i*2400);send(b);send(b);assert(r.fresh(t));}
 puts("OK: 2 checksums, lock, bad checksum, header recovery, pauses, expiry, wraparound, demo");
}
