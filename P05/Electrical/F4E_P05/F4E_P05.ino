// F-4E pilot simulator panel P05 solderless | Mega 2560 | DCS-BIOS v0.11.9
// Single UART with no external Arduino library. See Settings.h and the P05 field guide.
#include <Arduino.h>
#include "Settings.h"
#include "Stream.h"
#include "Selectors.h"

const uint8_t BENCH_STRAP=21, INVALID=255;
const uint8_t ledPin[21]={22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42};
const uint8_t buttonPins[8]={7,8,9,10,11,12,14,15};
const uint8_t potPins[3]={A0,A1,A2};
AnalogSelector selectors[5];
const uint8_t* const indexMaps[]={masterMap,interlockMap,multiplierMap,radarMap,
                                  fuzeMap,deliveryMap,weaponMap,jettMap,qtyPrinted};
const uint8_t sizes[]={2,2,2,3,4,13,8,8,12};
static_assert(sizeof(fuzeMap)==4 && sizeof(deliveryMap)==13 &&
              sizeof(weaponMap)==8 && sizeof(jettMap)==8 && sizeof(qtyPrinted)==12 &&
              sizeof(masterMap)==2 && sizeof(interlockMap)==2 &&
              sizeof(multiplierMap)==2 && sizeof(radarMap)==3,"Check lookup table lengths");
const char* const names[]={
 "PLT_WPN_GUN_ARM","PLT_WPN_LO_ARM","PLT_WPN_LI_ARM","PLT_WPN_CENTER_ARM",
 "PLT_WPN_RI_ARM","PLT_WPN_RO_ARM","PLT_WPN_JETTISON_PUSH","LOCAL_LAMP_TEST",
 "PLT_WPN_MASTER_ARM","PLT_WPN_INTERLOCK","PLT_WPN_BOMB_INTERVAL_MULTIPLIER",
 "PLT_WPN_RADAR_MISSILE_CW","PLT_WPN_FUZE_ARM","PLT_WPN_DELIVERY_MODE",
 "PLT_WPN_WEAPON_SELECT","PLT_WEAPON_JETTISON_SELECT","PLT_WPN_BOMB_QUANTITY",
 "PLT_INT_LIGHT_INSTRUMENT_BRIGHTNESS","PLT_WPN_PANEL_DIM","PLT_WPN_BOMB_INTERVAL"
};

struct Filter {
  uint8_t sample,stable;
  uint32_t changed;
  bool update(uint8_t val,uint32_t t,uint8_t wait) {
    if (sample!=val) {sample=val; changed=t;}
    if (val!=stable && t-changed>=wait) {stable=val; return true;}
    return false;
  }
};
struct Change {uint8_t id; uint16_t value;};
Reader rx;
Filter contacts[17];
uint8_t lastKnown[9];
Change queueBuf[32];
uint8_t first=0,next=0;
bool redBlocked=false;
bool bench=false, link=false, held[7]={}, armed[7]={}, walking=false, fading=false;
uint16_t potQ4[3],reference[3];
uint32_t scanAt=0,potAt=0,debugAt=0,walkAt=0,txAt=0;
uint32_t lastBits=0xFFFFFFFFUL;
uint8_t walkIndex=255;
const uint8_t lampBits[]={0,1,2,3,4,5,8,9,10,11,12,13,16,17,18,19,20,21,22,23,24};

bool down(uint8_t p) {return digitalRead(p)==LOW;}
uint8_t readContact(uint8_t i) {
  if (i==6) return down(14) || down(43);
  if (i==7) return down(15) || down(44);
  if (i<6) return down(buttonPins[i]);
  if (i<11) return down(16+i-8);
  if (i==11) {
    bool low=down(19),high=down(20);
    if (low && high) return INVALID;
    return low?0:(high?2:1);
  }
  return selectors[i-12].current();
}
uint8_t mapped(uint8_t i,uint8_t physical) {
  if (physical==INVALID || i<8) return physical;
  if (i==16 && qtyReverse) physical=(12-physical)%12;
  uint8_t val=indexMaps[i-8][physical];
  return val<sizes[i-8]?val:INVALID;
}
uint16_t calibrated(uint8_t p,uint16_t v) {
  long span=long(potHigh[p])-potLow[p];
  if (span==0) return 0;
  long value=(long(v)-potLow[p])*65535L/span;
  return value<0?0:(value>65535L?65535U:uint16_t(value));
}
void setLink(bool on) {
  if (on==link) return;
  link=on;
  first=next=0; redBlocked=false;
  for (uint8_t j=0;j<5;j++) selectors[j].reset(j,millis());
  // Rebase held inputs and pots without writing to a new session.
  for (uint8_t i=0;i<17;i++) {
    uint8_t raw=readContact(i);
    contacts[i].sample=contacts[i].stable=raw;
    if (i<7) {held[i]=false; armed[i]=!raw;}
    if (i>=8) lastKnown[i-8]=mapped(i,raw);
  }
  for (uint8_t p=0;p<3;p++) {
    reference[p]=analogRead(potPins[p]);
    potQ4[p]=reference[p]*16;
  }
}
void enqueue(uint8_t id,uint16_t value) {
  if (!link || !enableInputs || bench || id==7) return;
  uint8_t n=(next+1)&31;
  // Keep seven slots for outstanding releases under exceptional load.
  uint8_t freeSlots=(first-next-1)&31;
  if (!freeSlots || (freeSlots<=7 && (id>=7 || value))) return;
  queueBuf[next]={id,value}; next=n;
  if (id<7) held[id]=(value==1);
}
void transmit(uint32_t now) {
  if (!link || first==next || now-txAt<2 || Serial.availableForWrite()<46) return;
  Change e=queueBuf[first]; first=(first+1)&31; txAt=now;
  Serial.print(names[e.id]); Serial.write(' '); Serial.print(e.value); Serial.write('\n');
}
void scanContacts(uint32_t now) {
  for (uint8_t j=0;j<5;j++) selectors[j].sample(j,now);
  for (uint8_t pass=0;pass<17;pass++) {
    uint8_t i=(pass==0?7:(pass<=7?pass-1:pass)); // test key first
    uint8_t raw=readContact(i);
    // Latch inhibition from the FIRST contact sample through release.
    if (i==6) {
      if (raw) {
        uint8_t jett=selectors[3].current();
        if (jett==INVALID || mapped(15,jett)==INVALID ||
            contacts[15].stable!=jett || contacts[7].stable) redBlocked=true;
      } else if (!contacts[i].sample && now-contacts[i].changed>=20) {
        redBlocked=false;
      }
    }
    // The analog selectors already track rest time and hysteresis.
    if (i>=12) {
      if (raw==INVALID || contacts[i].stable==raw) continue;
      contacts[i].sample=contacts[i].stable=raw;
    } else if (!contacts[i].update(raw,now,i<8?20:35)) continue;
    uint8_t v=mapped(i,raw);
    if (bench) {
      Serial.print(names[i]); Serial.print(F("  index "));
      Serial.print(raw); Serial.print(F("  mapped ")); Serial.println(v);
    }
    if (i==7) {
      // Rebase after a lamp test, including a move that finished during it.
      if (!raw) for (uint8_t j=0;j<5;j++) {
        selectors[j].reset(j,now);
        contacts[12+j].stable=INVALID;
        lastKnown[4+j]=INVALID;
      }
      continue;
    }
    if (i<7) {
      if (!raw) {
        if (held[i]) enqueue(i,0);
        armed[i]=true;
      } else {
        // A red press during a sweep could select the previous simulator index.
        // Require a settled selector and re-press if it was moving.
        bool ready=i!=6 || !redBlocked;
        if (armed[i] && !contacts[7].stable && ready) enqueue(i,1);
        if (bench && !ready) Serial.println(F("JETT moving or invalid. Settle and press again."));
        armed[i]=false;
      }
    } else if (v!=INVALID) {
      // A return to the same position is silent.
      uint8_t old=lastKnown[i-8];
      lastKnown[i-8]=v;
      if (old!=INVALID && old!=v && !contacts[7].stable) enqueue(i,v);
    }
  }
}
void scanPots(uint32_t now) {
  for (uint8_t p=0;p<3;p++) {
    uint16_t raw=analogRead(potPins[p]);
    potQ4[p]=(potQ4[p]*3U+raw*16U+2U)/4U;
    uint16_t v=(potQ4[p]+8U)/16U;
    if (!link || contacts[7].stable || potLow[p]==potHigh[p]) {reference[p]=v; continue;}
    int delta=int(v)-int(reference[p]);
    if (abs(delta)>=5 || (abs(delta)>=3 && (v==0 || v==1023))) {
      reference[p]=v;
      enqueue(17+p,calibrated(p,v));
    }
  }
  if (bench && now-debugAt>=400) {
    debugAt=now; Serial.print(F("ADC A0-A2  "));
    for (uint8_t p=0;p<3;p++) {Serial.print((potQ4[p]+8U)/16U); Serial.write(' ');}
    Serial.print(F(" | RAW A3-A7  "));
    for (uint8_t j=0;j<5;j++) { Serial.print(selectors[j].raw); Serial.write(' '); }
    Serial.print(F(" | INDEX  "));
    for (uint8_t j=0;j<5;j++) { Serial.print(selectors[j].current()); Serial.write(' '); }
    Serial.println();
  }
}
// D22..42 each sink one indicator through its own 2.2k resistor.
// Nonblocking 16-level brightness. Active-low outputs, no external lamp supply.
void displayLamps(uint32_t bits,uint8_t station,uint8_t blue) {
  const uint8_t phase=(micros()>>8)&15;
  const uint8_t dutyS=(uint16_t(station)+15)/16;
  const uint8_t dutyB=(uint16_t(blue)+15)/16;
  uint32_t visible=bits & ((phase<dutyS ? 0x3F3FUL : 0UL) | (phase<dutyB ? 0x1FF0000UL : 0UL));
  uint32_t delta=visible^lastBits;
  if (!delta) return;
  for(uint8_t i=0;i<21;i++) {
    const uint32_t mask=1UL<<lampBits[i];
    if (mask&delta) digitalWrite(ledPin[i],(visible&mask)?LOW:HIGH);
  }
  lastBits=visible;
}
uint8_t brightness(uint8_t value) {
  if (!followBrightness) return 255;
  return value<minimumLitPWM?minimumLitPWM:value;
}
void lamps(uint32_t now) {
  if (bench && fading) {
    uint16_t phase=((now-walkAt)/6UL)%510;
    uint8_t v=phase>255?510-phase:phase;
    displayLamps(0x01FF3F3FUL,v,v);return;
  }
  if (contacts[7].stable==1) {displayLamps(0x01FF3F3FUL,255,255);return;}
  if (bench && walking) {
    uint8_t step=((now-walkAt)/600UL)%21;
    if (step!=walkIndex) {
      walkIndex=step;
      Serial.print(F("LAMP D"));Serial.print(ledPin[step]);
      Serial.print(F(" / resistor row "));Serial.println(step+1);
    }
    displayLamps(1UL<<lampBits[step],255,255);return;
  }
  if (!link) {displayLamps(0,0,0);return;}
  displayLamps(rx.live.outputs(),brightness(rx.live.fullStations?255:rx.live.stationPWM),
               brightness(rx.live.bluePWM));
}
void setup() {
  for (uint8_t p=22;p<=42;p++){ digitalWrite(p,HIGH); pinMode(p,OUTPUT); }
  pinMode(43,INPUT_PULLUP);pinMode(44,INPUT_PULLUP);
  pinMode(BENCH_STRAP,INPUT_PULLUP);
  for (uint8_t p=7;p<=20;p++) if (p!=13) pinMode(p,INPUT_PULLUP);
  for (uint8_t p=A0;p<=A7;p++) pinMode(p,INPUT);
  displayLamps(0,0,0);
  delay(12);
  bench=down(BENCH_STRAP);
  Serial.begin(bench?115200UL:250000UL);
  rx.reset();
  for (uint8_t i=0;i<17;i++) contacts[i].sample=contacts[i].stable=INVALID;
  for (uint8_t p=0;p<3;p++) potQ4[p]=16U*analogRead(potPins[p]);
  for (uint8_t j=0;j<5;j++) selectors[j].reset(j,millis());
  if (bench) {
    Serial.println(F("P05 BENCH   w walk, b fade, x stop, ? contacts   255 moving or invalid"));
    for (uint8_t j=0;j<5;j++) if (!selectors[j].valid) {
      Serial.print(F("Invalid ADC table on A")); Serial.println(j+3);
    }
  }
}
void loop() {
  uint32_t now=millis();
  if (!bench && now-rx.last>1800UL) {
    rx.reset(); rx.last=now; setLink(false);
  }
  while (Serial.available()) {
    uint8_t c=Serial.read();
    if (bench) {
      if (c=='w') {fading=false;walking=true;walkAt=now;walkIndex=INVALID;}
      if (c=='b') {walking=false;fading=true;walkAt=now;}
      if (c=='x') {walking=false;fading=false;}
      if (c=='?') for (uint8_t i=0;i<17;i++) {
        Serial.print(names[i]);Serial.write(' ');Serial.println(readContact(i));
      }
    } else {
      rx.push(c,now);
      if (rx.active!=link) setLink(rx.active);
    }
  }
  if (now-scanAt>=4) {scanAt=now;scanContacts(now);}
  if (now-potAt>=12) {potAt=now;scanPots(now);}
  transmit(now);
  lamps(now);
}
