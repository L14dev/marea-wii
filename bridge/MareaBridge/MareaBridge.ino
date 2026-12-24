#include <Wiimote.h>
Wiimote remote;
volatile bool motor=false;
const wiimote_button_t keys[]={
 WIIMOTE_BUTTON_UP,WIIMOTE_BUTTON_DOWN,WIIMOTE_BUTTON_LEFT,WIIMOTE_BUTTON_RIGHT,
 WIIMOTE_BUTTON_A,WIIMOTE_BUTTON_B,WIIMOTE_BUTTON_MINUS,WIIMOTE_BUTTON_HOME,
 WIIMOTE_BUTTON_PLUS,WIIMOTE_BUTTON_ONE,WIIMOTE_BUTTON_TWO,WIIMOTE_BUTTON_NUNCHUK_C,WIIMOTE_BUTTON_NUNCHUK_Z
};
const wiimote_button_t classicKeys[]={
 WIIMOTE_BUTTON_CLASSIC_UP,WIIMOTE_BUTTON_CLASSIC_DOWN,WIIMOTE_BUTTON_CLASSIC_LEFT,WIIMOTE_BUTTON_CLASSIC_RIGHT,
 WIIMOTE_BUTTON_CLASSIC_A,WIIMOTE_BUTTON_CLASSIC_B,WIIMOTE_BUTTON_CLASSIC_MINUS,WIIMOTE_BUTTON_CLASSIC_HOME,
 WIIMOTE_BUTTON_CLASSIC_PLUS,WIIMOTE_BUTTON_CLASSIC_X,WIIMOTE_BUTTON_CLASSIC_Y,WIIMOTE_BUTTON_CLASSIC_ZL,
 WIIMOTE_BUTTON_CLASSIC_ZR,WIIMOTE_BUTTON_CLASSIC_L,WIIMOTE_BUTTON_CLASSIC_R
};
unsigned long lastFrame;
bool active=false;
int mode=0;
void applyInput(int mask,int x,int y,int lx,int ly,int rx,int ry,bool visible){
 for(int i=0;i<13;i++) remote.setButton(keys[i],mode!=2 && (mask&(1<<i)));
 for(int i=0;i<15;i++) remote.setButton(classicKeys[i],mode==2 && (mask&(1<<i)));
 remote.setAxis(WIIMOTE_AXIS_NUNCHUK_X,lx/100.f);
 remote.setAxis(WIIMOTE_AXIS_NUNCHUK_Y,-ly/100.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_LX,lx/100.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_LY,-ly/100.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_RX,rx/100.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_RY,-ry/100.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_LT,(mask&8192)?1.f:0.f);
 remote.setAxis(WIIMOTE_AXIS_CLASSIC_RT,(mask&16384)?1.f:0.f);
 int cx=512-(x-500)*7/10,cy=384+(y-500)*5/10;
 remote.setIrDot(0,cx-96,cy,visible?4:-1);
 remote.setIrDot(1,cx+96,cy,visible?4:-1);
}
void setup(){
 Serial.begin(115200);
 remote.onRumble([](bool on){motor=on;});
 if(!remote.begin(WIIMOTE_EXT_NONE)){Serial.println("INIT_ERROR");while(true)delay(100);}
 remote.sync();
}
void receiveFrame(char *line){
 int k,x,y,l,t,r,b,m,pitch,roll,yaw;char end;
 if(sscanf(line,"M %d %d %d %d %d %d %d %d %d %d %d%c",&k,&x,&y,&l,&t,&r,&b,&m,&pitch,&roll,&yaw,&end)!=11)return;
 if(k<0||k>32767||x<0||x>1000||y<0||y>1000||abs(l)>100||abs(t)>100||abs(r)>100||abs(b)>100||m<0||m>3||abs(pitch)>2000||abs(roll)>2000||abs(yaw)>2000)return;
 if(m!=mode){
   applyInput(0,500,500,0,0,0,0,false);
   if(!remote.setExtension(m==3?WIIMOTE_EXT_MOTION_PLUS:m==2?WIIMOTE_EXT_CLASSIC:m==1?WIIMOTE_EXT_NUNCHUK:WIIMOTE_EXT_NONE))return;
   mode=m;
 }
 bool connected=remote.connected();
 if(connected){remote.setGyro(pitch,roll,yaw);applyInput(k,x,y,l,t,r,b,true);active=true;lastFrame=millis();}
 Serial.printf("W %d %d\n",connected?1:0,motor?1:0);
}
void loop(){
 static char buf[80];static size_t n=0;
 while(Serial.available()){
   char c=Serial.read();
   if(c=='\n'){if(n<sizeof buf){buf[n]=0;receiveFrame(buf);}n=0;}
   else if(n<sizeof buf)buf[n++]=c;
 }
 if(active && (millis()-lastFrame>400||!remote.connected())){
   remote.setGyro(0,0,0);applyInput(0,500,500,0,0,0,0,false);active=false;
 }
 delay(1);
}
