//Pid1

#include <PID_v1.h>


//Define Variables we'll be connecting to
double Setpoint1, Input1, Output1;

//Specify the links and initial tuning parameters
double Kp1=2, Ki1=5, Kd1=1;
PID myPID1(&Input1, &Output1, &Setpoint1, Kp1, Ki1, Kd1,DIRECT);

int WindowSize1 = 100;
unsigned long windowStartTime1;

void pid1_setup()
{
 mv3=1;
 mv4=1;
  Serial.begin(9600);
  windowStartTime1 = millis();
  Setpoint1 = t_dv_voda;
  myPID.SetOutputLimits(0,WindowSize1);

  //turn the PID on
  myPID.SetMode(AUTOMATIC);
}
void ogrevanje()
{/*
  Serial.print("Input: ");
  Serial.print (Input1);
  Serial.println();

  Serial.print ("Setpoint: ");
  Serial.print (Setpoint1);
  Serial.println();*/
  Input1 = t4;
  Setpoint1 = t_dv_voda;
  myPID.Compute();
  //Heating PID Relay ON/OFF
  if (millis() - windowStartTime1 > WindowSize1)
  { 
    windowStartTime1 += WindowSize1;//time to shift the Relay Window
  } 
  
  if (Output1 < millis() - windowStartTime1)
  {
    if((crp_rad == 0 && t4 < t_dv_voda )|| (crp_tal_g == 0 && t4 < t_dv_voda  ))
    {
     mv3=0;
     mv4=1;
    }
    else if((crp_rad == 0 && t4 > t_dv_voda )||(crp_tal_g == 0 && t4 > t_dv_voda  ))
    {
     mv3=1;
     mv4=0;
    }    
  }
  else 
  { 
    if((crp_rad == 0 && Output1 == WindowSize1) || (crp_tal_g == 0 && Output1 == WindowSize1  ))
    {
     mv3=0;
     mv4=1;
    }
    else
    {
     mv3=1;
     mv4=1;
    }
   
  }

}