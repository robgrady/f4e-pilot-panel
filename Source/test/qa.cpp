#include "DriverCheck.ino"
#include <iostream>
void run(string command){Serial.in=command+"\r\n";Serial.data.str("");loop();}
int main(){
 for(int i=7;i<=12;i++)state[i]=HIGH;
 setup();assert(latched==0&&state[2]&&state[3]);
 for(int j=1;j<=21;++j){
  run(to_string(j));int bit=(j<=6?j-1:j<=12?j+1:j+3);
  assert(latched==(1u<<bit));assert(state[2]==(j>12)&&state[3]==(j<=12));run("0");assert(latched==0&&state[2]&&state[3]);
 }
 for(int j=0;j<6;++j){state[7+j]=LOW;run("?");string s="000000";s[j]='1';assert(Serial.data.str().find(s)!=string::npos);state[7+j]=HIGH;run("?");assert(Serial.data.str().find("000000")!=string::npos);}
 for(string s:{"22","?1","999","3z","-1","W","??"}) {run("7");run(s);assert(!latched&&state[2]&&state[3]);}
 cout<<"PASS 21 single-channel selections, two enables, off, 6 inputs and 7 invalid sequences"<<endl;
}
