
#include <Adafruit_MAX31865.h>
#include <Arduino.h>
#include <U8g2lib.h>
#include <MUIU8g2.h>
#include <Bounce2.h>
#include <RTClib.h>
RTC_DS3231 rtc;

U8G2_ST7920_128X64_1_8080 u8g2(U8G2_R0, 8, 9, 10, 11, 4, 5, 6, 7, /*enable=*/ 22 /* 22 */, /*cs=*/ U8X8_PIN_NONE, /*dc/rs=*/ 23 /* 24 */, /*reset=*/ 24 /* 25 */);	// Remember to set R/W to 0
// End of constructor list

#include <PID_v1.h>
#include <TimeLib.h>
#include <Wire.h>
#include <I2C_RTC.h>

// Timer variables
unsigned long lastTime = 0;  
unsigned long timerDelay = 3000;
float t1,t2,t3,t4,t5,t6,t7,t8,t9;
unsigned long t10;
time_t t;
volatile int stevec = 1;
int backLight = 12; // LCD Panel Backlight LED connected to digital pin 10
int lightLevel = 168;// Initialise light quite dull

char kotel[10] = "---";
char povr_vod[10] = "---";
char zalogovnik[10] = "---";
char dviz_vod[10] = "---";
char sob_temp[10] = "---";
char san_zg[10] = "---";
char san_sp[10] = "---";
char kolektor[10] = "---";
char dimnik[10] = "---";
unsigned long previousMillis = 0;
unsigned long prevsecond=0;
uint16_t au16data[16];
uint8_t setTemp;
//nastavitve
uint8_t sobna = 23;
uint8_t povrat = 67;
uint8_t dov_t_dim =230;                    
uint8_t sanitarna = 45;

uint8_t t_dv_voda = 60;                    
uint8_t nocna = 23;
//crpalke ventilator
uint8_t crp_zal=1;
uint8_t crp_tal_g=1;
uint8_t crp_rad=1;
uint8_t crp_san=1;

uint8_t mv_dim_tulj=1;
uint8_t crp_obt=1;
uint8_t zrac_lop=1;
uint8_t ventilator=100;
//stikalo predgretja
boolean stktOn = false;
//motorni pogon
uint8_t P1=0;
uint8_t S_on=1;
uint8_t S_off=1;
uint8_t crp_kol=1;

/*mesalni venti*/
uint8_t mv1=1;
uint8_t mv2=1;
uint8_t mv3=1;
uint8_t mv4=1;

 MUIU8G2 mui;
void setup() 
{
Serial.begin(9600);
pinMode(12,OUTPUT);
pinMode(44,INPUT);
attachInterrupt(digitalPinToInterrupt(3),gumbGorRis,RISING);
attachInterrupt(digitalPinToInterrupt(19),gumbDolRis,RISING);
btn_setup();
mui.leaveForm();
rs_setup();
pid_setup();
pid1_setup();
pid2_setup();
adcinit();
rtd_setup();
readThermistors();
RTD();
temp();
auto_setup();
Wire.begin();
} 
void loop(void) 
{ 
  if ((millis() - lastTime) > timerDelay)
  {
  RTD();
  readThermistors();
  temp();
  //print_temp();
  //Serial.println(stevec);
  //Serial.println(t2);
  //Serial.print(mv1);
  //Serial.println(mv2);
  lastTime = millis();
  }
 
  dateTime();
  krmiljenje();
  rs_mod(); 
  ris();
  analogWrite(backLight, lightLevel);
  
}
void gumbGorRis()
{
if (stevec < 4)stevec++; else stevec = 0; 
} 
void gumbDolRis()
{
if (stevec > 0)stevec--; else stevec = 4; 
}






