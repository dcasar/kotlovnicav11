//Pid1

#include <PID_v1.h>


//Define Variables we'll be connecting to
double Setpoint1, Input1, Output1;

//Specify the links and initial tuning parameters
double Kp1=2, Ki1=5, Kd1=1;
PID myPID1(&Input1, &Output1, &Setpoint1, Kp1, Ki1, Kd1,DIRECT);

int WindowSize1 = 1000;
unsigned long windowStartTime1;

void pid1_setup()
{
 mv3=1;
 mv4=1;
  Serial.begin(9600);
  windowStartTime1 = millis();
  Setpoint1 = t_dv_voda;
  myPID1.SetOutputLimits(0,WindowSize1);

  //turn the PID on
  myPID1.SetMode(AUTOMATIC);
}
void ogrevanje()
{/*
  Serial.print("Input: ");
  Serial.print (Input1);
  Serial.println();

  Serial.print ("Setpoint: ");
  Serial.print (Setpoint1);
  Serial.println();*/
  if (isnan(t4) || isinf(t4))
  {
    mv3 = 1;
    mv4 = 1;
    if (myPID1.GetMode() == AUTOMATIC)
    {
      myPID1.SetMode(MANUAL);
    }
    windowStartTime1 = millis();
    return;
  }
  if (myPID1.GetMode() == MANUAL)
  {
    Output1 = WindowSize1 / 2.0;
    Input1 = t4;
    myPID1.SetMode(AUTOMATIC);
  }

  Input1 = t4;
  Setpoint1 = t_dv_voda;
  myPID1.Compute();
  //Heating PID Relay ON/OFF
  unsigned long now = millis();
  while (now - windowStartTime1 >= (unsigned long)WindowSize1)
  { 
    windowStartTime1 += WindowSize1;//time to shift the Relay Window
  } 
  
  if (Output1 > now - windowStartTime1 && crp_rad == 0 && t4 < Setpoint1  ) mv3=0; else mv3=1;

  if (Output1 < now - windowStartTime1 && crp_rad == 0 && t4 > Setpoint1  ) mv4=0; else mv4=1;
    
}
