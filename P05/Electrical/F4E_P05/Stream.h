#pragma once
// DCS-BIOS v0.11.9 little-endian word stream. The aircraft name is exported
// as a series of updates. Only completed frames may affect the panel.
struct Frame {
  char aircraft[10];
  uint16_t left, mid, right;
  uint8_t stationPWM, bluePWM, panelPWM;
  bool fullStations;
  void clear() {
    memset(aircraft,0,sizeof aircraft);
    clearLamps();
  }
  void clearLamps() {
    left=mid=right=0;
    panelPWM=0; fullStations=false;
    stationPWM=bluePWM=255; // until intensity data arrive
  }
  void writeWord(uint16_t a, uint16_t v) {
    if (a<10) {
      aircraft[a]=uint8_t(v);
      aircraft[a+1]=uint8_t(v>>8);
    }
    else if (a==0x2B66) left=v;
    else if (a==0x2B70) mid=v;
    else if (a==0x2B72) right=v;
    else if (a==0x2B62) stationPWM=v>>8;
    else if (a==0x2D5C) fullStations=(v==0);
    else if (a==0x2D8C) panelPWM=v>>8;
    else if (a==0x2D74) bluePWM=v>>8;
  }
  bool matches() const {
    return memcmp(aircraft,"F-4E-45MC",sizeof aircraft)==0;
  }
  uint32_t outputs() const {
    // U1 D0..5 selected, U2 D0..5 armed, U3/U4 status lamps.
    uint8_t selected = (left>>14) | ((mid>>6)&0x3C);
    uint8_t armed = (mid>>12) | ((right&3)<<4);
    uint8_t status = ((right>>6)&3) | ((right>>8)&0x3C) | ((right>>2)&0xC0);
    return uint32_t(selected) | (uint32_t(armed)<<8) |
           (uint32_t(status)<<16) | (uint32_t((right>>14)&1)<<24);
  }
};
struct Reader {
  enum Phase : uint8_t {WAIT, AL, AH, CL, CH, DL, DH} state;
  uint8_t sync;
  uint16_t addr,count,word;
  uint32_t last;
  Frame stage,live;
  bool active;
  void reset() {
    state=WAIT; sync=0; active=false;
    live.clear(); stage.clear();
  }
  void push(uint8_t c, uint32_t now) {
    if (c==0x55) ++sync;
    else sync=0;
    if (sync==4) {
      sync=0; state=AL; stage=live; return;
    }
    switch (state) {
      case WAIT: break;
      case AL: addr=c; state=AH; break;
      case AH:
        addr|=uint16_t(c)<<8;
        state=(addr&1)?WAIT:CL; break;
      case CL: count=c; state=CH; break;
      case CH:
        count|=uint16_t(c)<<8;
        state=(count && !(count&1) && (uint32_t(addr)+count)<=65536UL)?DL:WAIT;
        break;
      case DL: word=c; state=DH; break;
      case DH:
        word|=uint16_t(c)<<8;
        if (addr==0xFFFE) {
          active=stage.matches();
          if (!active) stage.clearLamps();
          live=stage; last=now; state=WAIT; sync=0;
        } else {
          stage.writeWord(addr,word);
          addr+=2; count-=2; state=count?DL:AL;
        }
        break;
    }
  }
};
