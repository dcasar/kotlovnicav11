//Pid-sekundar

#include <PID_v1.h>


//Define Variables we'll be connecting to
double Setpoint2, Input2, Output2;

//Specify the links and initial tuning parameters
double Kp2=2, Ki2=5, Kd2=1;
PID myPID2(&Input2, &Output2, &Setpoint2, Kp2, Ki2, Kd2,DIRECT);

int WindowSize2 = 1000;
unsigned long windowStartTime2;

void pid2_setup()
{
  S_on =1;
  S_off=1;
  Serial.begin(9600);
  windowStartTime2 = millis();
  Setpoint2 = dov_t_dim;
  myPID2.SetOutputLimits(0,WindowSize2);

  //turn the PID on
  myPID2.SetMode(AUTOMATIC);
}

void Motpogsek()
{
 /* Serial.println();
  Serial.print("Loop starting. Time: ");
  Serial.println(millis());
  //initialize the variables we're linked to

  Serial.print("Input: ");
  Serial.print (Input);
  Serial.println();

  Serial.print ("Setpoint: ");
  Serial.print (Setpoint);
  Serial.println();
  myPID.Compute();

  Serial.println();
  Serial.print("Computed.  Output: ");
  Serial.println(Output);*/
  
 Input2 = t9;
 Setpoint2 = dov_t_dim;
 myPID2.Compute();
  //Heating PID Relay ON/OFF
  if (millis() - windowStartTime2 > WindowSize2)
  { 
  windowStartTime2 += WindowSize2;//time to shift the Relay Window
  }
  if (Output2 > millis() - windowStartTime2 && t9 < Setpoint2 && zrac_lop==0) S_on =0; else S_on =1;
  if (Output2 < millis() - windowStartTime2 && t9 > Setpoint2 && zrac_lop==0) S_off=0; else S_off=1;
  
  
} 

