// P04  |  isolated 4-board test only. No panel, external supply or bridge.
// Fit the two 10k enable pull-ups before connecting USB.
// Serial Monitor 115200. Send 1..21, 0 or ? with a newline.
#include <Arduino.h>
const uint8_t ES=2, EB=3, DATA=4, CLOCK_PIN=5, LATCH=6;
const uint8_t walk[]={0,1,2,3,4,5,8,9,10,11,12,13,16,17,18,19,20,21,22,23,24};
uint8_t previous=255;
void showStep(uint8_t n) {
 digitalWrite(ES,HIGH); digitalWrite(EB,HIGH);
 uint32_t mask=(n>=1 && n<=21)?(1UL<<walk[n-1]):0;
 digitalWrite(LATCH,LOW);
 for(int8_t b=3;b>=0;--b) shiftOut(DATA,CLOCK_PIN,MSBFIRST,uint8_t(mask>>(8*b)));
 digitalWrite(LATCH,HIGH);
 if(mask){
  digitalWrite(n<=12?ES:EB,LOW);
  Serial.print(F("STEP "));Serial.print(n);Serial.print(F("  U"));Serial.print(1+walk[n-1]/8);
  Serial.print(F(" DRAIN"));Serial.println(walk[n-1]%8);
 }else Serial.println(F("OFF"));
}
void keys() {
 uint8_t state=0;
 for(uint8_t i=0;i<6;i++) if(digitalRead(7+i)==LOW) state|=1<<i;
 if(state==previous)return;
 previous=state; Serial.print(F("D7-D12 (1 = grounded) "));
 for(uint8_t i=0;i<6;i++)Serial.print((state>>i)&1);
 Serial.println();
}
void setup() {
 digitalWrite(ES,HIGH);digitalWrite(EB,HIGH);pinMode(ES,OUTPUT);pinMode(EB,OUTPUT);
 pinMode(DATA,OUTPUT);pinMode(CLOCK_PIN,OUTPUT);pinMode(LATCH,OUTPUT);
 for(uint8_t i=7;i<=12;i++)pinMode(i,INPUT);
 Serial.begin(115200);showStep(0);
 Serial.println(F("DRIVER CHECK  /  1..21 select  0 off  ? keys  /  use newline"));
 keys();
}
void loop(){
 static uint8_t n=0,count=0;static bool invalid=false,query=false;
 while(Serial.available()){
  char c=Serial.read();
  if(c=='\r'||c=='\n'){
   if(invalid||(query&&count)||n>21){showStep(0);Serial.println(F("Use 0..21 or ?"));}
   else if(query)previous=255;
   else if(count)showStep(n);
   n=count=0;invalid=query=false;
  }else if(c=='?'&&!query)query=true;
  else if(c>='0'&&c<='9'&&count<2){n=n*10+c-'0';count++;}
  else invalid=true;
 }
 keys();delay(15);
}
