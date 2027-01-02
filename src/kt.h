#pragma once
#include <stdint.h>
#include <string.h>

namespace kt {
inline uint8_t sum(const uint8_t* b, size_t n) {
  uint8_t s=0;
  while(n--) s ^= *b++;
  return s;
}
struct Rx {
  uint8_t buf[12]={}, frame[12]={}, used=0, variant=0;
  uint32_t zeros=0, bytes41=0;
  uint32_t total=0, good=0, bad=0, truncated=0, last=0, previous=0;
  bool locked=false;
  bool fresh(uint32_t now) const {return locked && now-last<1000;}
  void tick(uint32_t t){
    if(t-last>=1000) locked=false;
    if(used && t-previous>40){used=0; ++truncated;}
  }
  bool push(uint8_t v,uint32_t now) {
    tick(now); previous=now; ++total;
    if(v==0) ++zeros;
    if(v==0x41) ++bytes41;
    if(!used && v!=0x41) return false;
    buf[used++]=v;
    if(used<12) return false;
    const uint8_t s=sum(buf,12);
    // Whole-frame XOR 0x41 if the header is excluded, 0 if included.
    if(s!=0x41 && s!=0){
      ++bad;
      unsigned i=1;
      while(i<12 && buf[i]!=0x41) ++i;
      used=12-i;
      memmove(buf,buf+i,used);
      return false;
    }
    locked=good && now-last<1000 && s==variant;
    variant=s; last=now; ++good; used=0;
    memcpy(frame,buf,12);
    return true;
  }
  uint16_t period() const {return uint16_t(frame[3])*256+frame[4];}
};
inline void demoFrame(uint8_t* b,uint32_t t) {
  static const uint16_t periods[]={0,900,450,300,360,450,900,0};
  uint8_t i=(t/2400)%8;
  uint16_t p=periods[i];
  memset(b,0,12); b[0]=0x41; b[1]=0x10;
  b[3]=p>>8; b[4]=p&255;
  b[7]= i==6?32:0; b[8]=p && i!=6?6+i*3:0; b[9]=17;
  b[6]=sum(b+1,11);
}
}
