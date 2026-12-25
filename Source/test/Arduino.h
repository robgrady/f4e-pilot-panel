#include <cstdint>
#include <cassert>
#include <sstream>
#include <string>
#include <array>
using namespace std;
enum { LOW=0, HIGH=1, OUTPUT=1, INPUT=0, MSBFIRST=1 };
#define F(x) x
struct Port{
 string in; stringstream data;
 int available(){return in.size();}
 char read(){char c=in[0];in.erase(0,1);return c;}
 void begin(int speed){assert(speed==115200);}
 template<class T> void print(T i){data<<i;}
 void print(uint8_t i){data<<(int)i;}
 template<class T> void println(T i){print(i);println();}
 void println(){data<<"\n";}
} Serial;
int state[64],dir[64]; uint32_t bits=0,latched=0;int n=0;
void delay(int){}
void pinMode(int p,int val){dir[p]=val;}
int digitalRead(int p){return state[p];}
void digitalWrite(int p,int val){
 state[p]=val;
 if(p==6&&val==1){assert(n==4);n=0;latched=bits;bits=0;}
}
void shiftOut(int data,int clk,int order,int value){
 assert(data==4&&clk==5&&order==1&&state[6]==0);
 assert(state[2]==1&&state[3]==1);
 bits=bits<<8|value;n++;
}
