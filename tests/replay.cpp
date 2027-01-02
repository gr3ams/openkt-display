// Feed the original capture to the firmware decoder at recorded read times.
#include "../src/kt.h"
#include <cassert>
#include <cstdio>
#include <string>
#include <iostream>

int main() {
  kt::Rx rx;
  std::string line;
  std::getline(std::cin,line);
  assert(line=="index,read_ms,hex\r" || line=="index,read_ms,hex");
  while(std::getline(std::cin,line)){
    unsigned index, time, byte;
    assert(sscanf(line.c_str(),"%u,%u,%x",&index,&time,&byte)==3);
    assert(index==rx.total && byte<=255);
    rx.push(byte,time);
    assert(!rx.fresh(time));
  }
  assert(rx.total==1187 && rx.zeros==1182 && rx.bytes41==0);
  assert(!rx.good && !rx.bad && !rx.truncated);
  printf("{\"total\":%u,\"zeros\":%u,\"bytes41\":%u,\"good\":%u,\"bad\":%u,\"cut\":%u,\"ok\":%d}\n",
         rx.total,rx.zeros,rx.bytes41,rx.good,rx.bad,rx.truncated,rx.fresh(rx.previous));
}
