//Pid1

#include <PID_v1.h>


//Define Variables we'll be connecting to
double Setpoint, Input, Output;

//Specify the links and initial tuning parameters
double Kp=2, Ki=5, Kd=1;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd,DIRECT);

int WindowSize = 1000;
unsigned long windowStartTime;

void pid_setup()
{
  mv1=1;
  mv2=1;
  Serial.begin(9600);
  windowStartTime = millis();
  Setpoint = povrat;
  myPID.SetOutputLimits(0,WindowSize);

  //turn the PID on
  myPID.SetMode(AUTOMATIC);
}

void MesalniVentil()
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
  
 Input = t2;
 if(zrac_lop == 0){Setpoint = povrat;}
 else if(zrac_lop == 1){Setpoint = 20;}
 myPID.Compute();
  //Heating PID Relay ON/OFF
  if (millis() - windowStartTime > WindowSize)
  { 
  windowStartTime += WindowSize;//time to shift the Relay Window
  } 
  
  if (Output < millis() - windowStartTime)
  {
    if(t2>Setpoint)
    {
   // Serial.println("MV1 Heat Off");
     mv1=0;
     mv2=1; 
    }
    else if(t2<Setpoint)
    {
    //Serial.println("MV1 Heat On");
     mv1=1;
     mv2=0;
    }

    
  }
  else 
  { 
    if(Output == WindowSize)
    {
     mv1=0;
     mv2=1;
    }
    else
    {
     mv1=1;
     mv2=1;
    }
   
  }
 
}