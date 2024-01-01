

#include <Adafruit_MAX31865.h>
#include <Arduino.h>
#include <U8g2lib.h>
#include <MUIU8g2.h>
#include <Bounce2.h>
U8G2_ST7920_128X64_1_8080 u8g2(U8G2_R0, 8, 9, 10, 11, 4, 5, 6, 7, /*enable=*/ 22 /* 22 */, /*cs=*/ U8X8_PIN_NONE, /*dc/rs=*/ 23 /* 24 */, /*reset=*/ 24 /* 25 */);	// Remember to set R/W to 0
// End of constructor list

#include <PID_v1.h>
#include <DS3231.h>
#include <DS1307.h>
#include <Wire.h>

float t9;
volatile int stevec = 1;
int backLight = 12; // LCD Panel Backlight LED connected to digital pin 10
int lightLevel = 168;// Initialise light quite dull

float t1,t2,t3,t4,t5,t6,t7,t8;

//DS1307 rtc(SDA, SCL);
RTClib myRTC;
//double prejsna_t_dimnika=0; 
/*
  global variables which form the communication gateway between the user interface and the rest of the code
*/
char kotel [5];
char povr_vod [5];
char zalogovnik [5];
char dviz_vod [5];
char sob_temp [5];
char san_zg [5];
char san_sp [5];
char kolektor [5];
char dimnik [5];
unsigned long previousMillis = 0;
unsigned long prevsecond=0;
uint16_t au16data[16];
uint8_t setTemp;
//nastavitve
uint8_t sobna = 23;
uint8_t povrat = 67;
uint8_t dov_t_dim =250;                    
uint8_t sanitarna = 45;

uint8_t t_dv_voda = 55;                    
uint8_t nocna = 20;
//crpalke ventilator
uint8_t crp_zal=1;
uint8_t crp_tal_g=1;
uint8_t crp_rad=1;
uint8_t crp_san=1;

uint8_t mv_dim_tulj=1;
uint8_t crp_obt=1;
uint8_t zrac_lop=1;
uint8_t ventilator=255;
//motorni pogon
uint8_t P1=0;
uint8_t P2=0;
uint8_t HUPA=1;
uint8_t crp_kol=1;

/*mesalni venti*/
uint8_t mv1=1;
uint8_t mv2=1;
uint8_t mv3=1;
uint8_t mv4=1;
 MUIU8G2 mui;
void setup(void) 
{
Serial.begin(9600);
pinMode(18,INPUT); 
pinMode(19,INPUT);
pinMode(12,OUTPUT);
attachInterrupt(digitalPinToInterrupt(18),gumbGorRis,RISING);
attachInterrupt(digitalPinToInterrupt(19),gumbDolRis,RISING);
btn_setup();
mui.leaveForm();
rs_setup();
pid_setup();
pid1_setup();
adcinit();
rtd_setup();
analogReference(EXTERNAL);
//rtc.begin();
// Set the clock to run-mode
//rtc.halt(false);
  
// The following lines can be uncommented to set the time
//rtc.setDOW(THURSDAY);        // Set Day-of-Week to SUNDAY
//rtc.setTime(9, 16, 0);     // Set the time to 12:00:00 (24hr format)
//rtc.setDate(12,12, 2023);   // Set the date to October 3th, 2010
Wire.begin();
//prejsna_t_dimnika=T7;
} 
void loop() 
{ 
  //Serial.println(t8);
 // delay(500);
  rs_mod(); 
  ris();
  analogWrite(backLight, lightLevel);
  //RTD(); 
  //komande();
  //print_temp();
 // kotlovnica();
  sei();
  ADCSRA |=( 1<<ADSC);

}
void gumbGorRis()
{
if (stevec < 5)
  {
  stevec++;
  }
else
  {
  stevec = 0;
  } 
} 
void gumbDolRis()
{
if (stevec > 0)
  {
  stevec--; 
  } 
else
  { 
  stevec = 5; 
  }
}






