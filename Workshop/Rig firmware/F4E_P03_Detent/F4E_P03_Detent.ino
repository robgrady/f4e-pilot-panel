// F-4E pilot simulator panel P03 Detent prototype | Mega 2560 | DCS-BIOS v0.11.9
// Single UART with no external Arduino library. See Settings.h and the rotary bench guide.
#include <Arduino.h>
#include "Settings.h"
#include "Stream.h"

const uint8_t EN_S=2, EN_L=3, DATA=4, CLOCK_PIN=5, LATCH=6;
const uint8_t BACKLIGHT=13, BENCH_STRAP=21, INVALID=255;
const uint8_t buttonPins[8]={7,8,9,10,11,12,14,15};
const uint8_t potPins[3]={A0,A1,A2};
const uint8_t fuzePins[]={22,23,24,25};
const uint8_t deliveryPins[]={26,27,28,29};
const uint8_t weaponPins[]={39,40,41,42,43,44,45,46};
const uint8_t jettPins[]={47,48,49,50,51,52,53,A3};
const uint8_t qtyPins[]={A4,A5,A6,A7,A8,A9,A10,A11,A12,A13,A14,A15};
const uint8_t* const rotaryPins[]={fuzePins,deliveryPins,weaponPins,jettPins,qtyPins};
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
bool bench=false, link=false, held[7]={}, armed[7]={}, walking=false, fading=false;
uint16_t potQ4[3],reference[3];
uint32_t scanAt=0,potAt=0,debugAt=0,walkAt=0,txAt=0;
uint32_t lastBits=0xFFFFFFFFUL;
uint8_t previousS=255,previousL=255,walkIndex=255;
const uint8_t lampBits[]={0,1,2,3,4,5,8,9,10,11,12,13,16,17,18,19,20,21,22,23,24};

bool down(uint8_t p) {return digitalRead(p)==LOW;}
// Absolute real code. An open common reads zero and cannot command the sim.
uint8_t deliveryCode() {
  uint8_t v=0;
  for (uint8_t k=0;k<4;k++) if(down(deliveryPins[k])) v |= (1U<<k);
  return v;
}
uint8_t readContact(uint8_t i) {
  if (i==13) {
    uint8_t v=deliveryCode();
    if (v<1 || v>13) return INVALID;
    return deliveryDescending ? (13-v) : (v-1);
  }
  if (i<8) return down(buttonPins[i]);
  if (i<11) return down(16+i-8);
  if (i==11) {
    bool low=down(19),high=down(20);
    if (low && high) return INVALID;
    return low?0:(high?2:1);
  }
  const uint8_t* pins=rotaryPins[i-12];
  uint8_t found=INVALID;
  for (uint8_t j=0;j<sizes[i-8];j++) if (down(pins[j])) {
    if (found!=INVALID) return INVALID; // bridging
    found=j;
  }
  return found;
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
  first=next=0;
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
  for (uint8_t pass=0;pass<17;pass++) {
    uint8_t i=(pass==0?7:(pass<=7?pass-1:pass)); // test key first
    uint8_t raw=readContact(i);
    if (!contacts[i].update(raw,now,i<8?20:(i==13?60:35))) continue;
    uint8_t v=mapped(i,raw);
    if (bench) {
      Serial.print(names[i]); Serial.print(F("  index "));
      Serial.print(raw); Serial.print(F("  mapped ")); Serial.println(v);
    }
    if (i==7) continue;
    if (i<7) {
      if (!raw) {
        if (held[i]) enqueue(i,0);
        armed[i]=true;
      } else {
        if (armed[i] && !contacts[7].stable) enqueue(i,1);
        armed[i]=false;
      }
    } else if (v!=INVALID) {
      // Reject gaps and bridges. A return to the same throw is silent.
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
  if (bench && now-debugAt>=700) {
    debugAt=now; Serial.print(F("ADC  A0 A1 A2  "));
    for (uint8_t p=0;p<3;p++) {Serial.print((potQ4[p]+8U)/16U); Serial.write(' ');}
    Serial.println();
  }
}
void displayLamps(uint32_t bits,uint8_t station,uint8_t blue) {
  if (bits!=lastBits) {
    digitalWrite(LATCH,LOW);
    // Farthest register first. DRAIN0 is the least significant bit.
    for (int8_t b=3;b>=0;b--) shiftOut(DATA,CLOCK_PIN,MSBFIRST,uint8_t(bits>>(8*b)));
    digitalWrite(LATCH,HIGH);
    lastBits=bits;
  }
  if (previousS!=station) {analogWrite(EN_S,255-station);previousS=station;}
  if (previousL!=blue) {analogWrite(EN_L,255-blue);previousL=blue;}
}
uint8_t brightness(uint8_t value) {
  if (!followBrightness) return 255;
  return value<minimumLitPWM?minimumLitPWM:value;
}
void lamps(uint32_t now) {
  // Backlight is an independent active-high PWM channel.
  // D13 can pulse while the bootloader is active.
  uint8_t back=link?rx.live.panelPWM:0;
  if (bench && fading) {
    uint16_t phase=(now-walkAt)/6UL%510;
    back=phase<255?phase:510-phase;
  }
  analogWrite(BACKLIGHT,back);
  if (contacts[7].stable==1) {displayLamps(0x01FF3F3FUL,255,255);return;}
  if (bench && walking) {
    uint8_t step=((now-walkAt)/600UL)%21;
    if (step!=walkIndex) {
      walkIndex=step;
      Serial.print(F("LAMP  U")); Serial.print(1+lampBits[step]/8);
      Serial.print(F(" DRAIN")); Serial.println(lampBits[step]%8);
    }
    displayLamps(1UL<<lampBits[step],255,255);return;
  }
  if (!link) {displayLamps(0,0,0);return;}
  displayLamps(rx.live.outputs(),brightness(rx.live.fullStations?255:rx.live.stationPWM),
               brightness(rx.live.bluePWM));
}
void setup() {
  // External pull-ups keep /G high during boot. Set latch values before DDR.
  digitalWrite(EN_S,HIGH);digitalWrite(EN_L,HIGH);
  pinMode(EN_S,OUTPUT);pinMode(EN_L,OUTPUT);
  pinMode(DATA,OUTPUT); pinMode(CLOCK_PIN,OUTPUT); pinMode(LATCH,OUTPUT);
  pinMode(BACKLIGHT,OUTPUT); digitalWrite(BACKLIGHT,LOW);
  pinMode(BENCH_STRAP,INPUT_PULLUP);
  for (uint8_t p=7;p<=20;p++) if (p!=13) pinMode(p,p<=12?INPUT:INPUT_PULLUP);
  for (uint8_t p=22;p<=53;p++) pinMode(p,INPUT_PULLUP);
  for (uint8_t p=A3;p<=A15;p++) pinMode(p,INPUT_PULLUP);
  displayLamps(0,0,0);
  delay(12);
  bench=down(BENCH_STRAP);
  if (bench && selectorBench) for (uint8_t p=7;p<=12;p++) pinMode(p,INPUT_PULLUP);
  Serial.begin(bench?115200UL:250000UL);
  rx.reset();
  for (uint8_t i=0;i<17;i++) contacts[i].sample=contacts[i].stable=INVALID;
  for (uint8_t p=0;p<3;p++) potQ4[p]=16U*analogRead(potPins[p]);
  if (bench) Serial.println(F("P03 BENCH Detent   w walk, b fade, x stop, ? contacts   255 invalid"));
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
      if (c=='?') {Serial.print(F("NKK raw decimal "));Serial.println(deliveryCode());}
      if (c=='?') for (uint8_t i=0;i<17;i++) {
        Serial.print(names[i]);Serial.write(' ');Serial.println(readContact(i));
      }
    } else {
      rx.push(c,now);
      if (rx.active!=link) setLink(rx.active);
    }
  }
  if (now-scanAt>=4) {scanAt=now;scanContacts(now);}
  if (!(bench && selectorBench) && now-potAt>=12) {potAt=now;scanPots(now);}
  transmit(now);
  lamps(now);
}
