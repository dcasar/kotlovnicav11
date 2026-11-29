//Pid1

#include <PID_v1.h>


//Define Variables we'll be connecting to
double Setpoint, Input, Output;

//Specify the links and initial tuning parameters
double Kp=5, Ki=20, Kd=1;
PID myPID(&Input, &Output, &Setpoint, Kp, Ki, Kd,REVERSE);

int WindowSize = 3000;
unsigned long windowStartTime;

void pid_setup()
{
  mv1=1;
  mv2=1;
  Serial.begin(9600);
  windowStartTime = millis();
  Setpoint =povrat;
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
  
  if (isnan(t2) || isinf(t2))
  {
    mv1 = 1;
    mv2 = 1;
    if (myPID.GetMode() == AUTOMATIC)
    {
      myPID.SetMode(MANUAL);
    }
    windowStartTime = millis();
    return;
  }
  if (myPID.GetMode() == MANUAL)
  {
    Output = WindowSize / 2.0;
    Input = t2;
    myPID.SetMode(AUTOMATIC);
  }

  Input = t2;
  if(zrac_lop == 0){Setpoint = povrat;}
  else if(zrac_lop == 1){Setpoint = 20;}
  myPID.Compute();
  //Heating PID Relay ON/OFF
  unsigned long now = millis();
  while (now - windowStartTime >= (unsigned long)WindowSize)
  { 
    windowStartTime += WindowSize;//time to shift the Relay Window
  } 

  if (Output > now - windowStartTime && Input>Setpoint) mv1=0; else mv1=1;
  if (Output < now - windowStartTime && Input<Setpoint) mv2=0; else mv2=1;
  
} 