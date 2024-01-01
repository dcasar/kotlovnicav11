
#include <ModbusRtu.h>
#define ID   1

Modbus slave(ID, 2, 2); // this is slave ID and RS-232 or USB-FTDI
boolean led;
int8_t state = 0;
unsigned long tempus;

// data array for modbus network sharing


/*
 *  Setup procedure
 */
void rs_setup()
{
  Serial2.begin(9600);
  Serial.begin(9600);
  io_setup(); // I/O settings
  
  // start communication
  slave.begin( 9600 );
  tempus = millis() + 100;
  digitalWrite(13, HIGH );
}

/**
 *  Loop procedure
 */
void rs_mod() 
{
  // poll messages
  // blink led pin on each valid message
  state = slave.poll( au16data, 16 );

  if (state > 4) 
  {
    tempus = millis() + 50;
    digitalWrite(13, HIGH);
  }
  if (millis() > tempus){digitalWrite(13, LOW );} 

  // link the Arduino pins to the Modbus array
  io_poll();
  
} 
void io_setup() 
{
  pinMode(13,OUTPUT);
  digitalWrite(13, HIGH ); // this is for the UNO led pin

}

/**
 *  Link between the Arduino pins and the Modbus array
 */
void io_poll() 
{

  
  // get digital inputs -> au16data[0]
  bitWrite( au16data[0],0, mv1);
  bitWrite( au16data[1],0, mv2);
  bitWrite( au16data[2],0, mv3);
  bitWrite( au16data[3],0, mv4);
  bitWrite( au16data[4],0, crp_zal);
  bitWrite( au16data[5],0, crp_tal_g);
  bitWrite( au16data[6],0, crp_rad);
  bitWrite( au16data[7],0, crp_san);
  bitWrite( au16data[8],0, crp_obt);
  bitWrite( au16data[9],0, zrac_lop);
  bitWrite( au16data[10],0, crp_kol);
  bitWrite( au16data[11],0, HUPA);
  bitWrite( au16data[12],0, mv_dim_tulj);
  au16data[13] = ventilator;
  au16data[14] = P1;
  au16data[15] = P2;

  // diagnose communication
  //au16data[13] = slave.getInCnt();
  //au16data[14] = slave.getOutCnt();
  //au16data[15] = slave.getErrCnt();
}
void komande()
{
    Serial.print("Mesalni ventil1:");
    Serial.print(au16data[0]);
    Serial.println(au16data[1]);
    Serial.print("Mesalni ventil2:");
    Serial.print(au16data[2]);
    Serial.println(au16data[3]);
    Serial.print("Crp-zalog:"); 
    Serial.println(au16data[4]);
    Serial.print("Crp-tal-g:");
    Serial.println(au16data[5]);
    Serial.print("Crp-rad:");
    Serial.println(au16data[6]);
    Serial.print("Crp-san-vode:");
    Serial.println(au16data[7]);
    Serial.print(" Crp_obt:");
    Serial.println(au16data[8]);
    Serial.print("Zrac-lop:");
    Serial.println(au16data[9]);
    Serial.print("Crp-kol:");
    Serial.println(au16data[10]);
    Serial.print("Hupa:");
    Serial.println(au16data[11]);
    Serial.print("Mv-dim-tulj:");
    Serial.println(au16data[12]);
    Serial.print("Ventilator:");
    Serial.println(au16data[13]);
    Serial.print("P1:");
    Serial.println(au16data[14]); 
    Serial.print("P2:");
    Serial.println(au16data[15]);
   
}
