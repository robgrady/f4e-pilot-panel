#pragma once
// P05. Convert measured shaft marks to stable physical indices.
// Settings.h must precede this file. Index 255 means moving or uncalibrated.
static_assert(sizeof(fuzeADC)==4*sizeof(uint16_t) &&
              sizeof(deliveryADC)==13*sizeof(uint16_t) &&
              sizeof(weaponADC)==8*sizeof(uint16_t) &&
              sizeof(jettADC)==8*sizeof(uint16_t) &&
              sizeof(qtyADC)==12*sizeof(uint16_t),"Check the five ADC table lengths");
const uint8_t selectorPin[]={A3,A4,A5,A6,A7};
const uint8_t selectorCount[]={4,13,8,8,12};
const uint16_t* const centers[]={fuzeADC,deliveryADC,weaponADC,jettADC,qtyADC};

struct AnalogSelector {
  uint16_t raw,anchor;
  uint32_t since;
  uint8_t accepted;
  bool valid,settled;
  static uint16_t distance(uint16_t a,uint16_t b) {return a>b?a-b:b-a;}
  static bool check(const uint16_t* row,uint8_t n) {
    if (n<2 || row[0]>1023) return false;
    bool rising=row[0]<row[1];
    for (uint8_t k=1;k<n;k++) {
      if (row[k]>1023 || distance(row[k],row[k-1])<24 ||
          (row[k]>row[k-1])!=rising) return false;
    }
    return true;
  }
  static uint8_t choose(const uint16_t* row,uint8_t n,uint16_t value,uint8_t old) {
    uint8_t best=0;
    for (uint8_t k=1;k<n;k++)
      if (distance(value,row[k])<distance(value,row[best])) best=k;
    // A neighbor must win by more than 12 counts, or 6 beyond the midpoint.
    if (old<n && distance(value,row[old])<=distance(value,row[best])+12) return old;
    return best;
  }
  uint8_t current() const {return valid && settled ? accepted : 255;}
  void reset(uint8_t j,uint32_t now) {
    valid=check(centers[j],selectorCount[j]);
    accepted=255; settled=false;
    raw=anchor=analogRead(selectorPin[j]);
    since=now;
  }
  void sample(uint8_t j,uint32_t now) {
    raw=analogRead(selectorPin[j]);
    if (!valid) return;
    // Track physical movement even when passing through one wide sector.
    if (distance(raw,anchor)>5) {
      anchor=raw; since=now; settled=false;
    } else if (!settled && now-since>=selectorRestMs) {
      accepted=choose(centers[j],selectorCount[j],anchor,accepted);
      settled=true;
    }
  }
};
