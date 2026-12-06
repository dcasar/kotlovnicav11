
 // data array for modbus network sharing



int m=0;
int k=0;

void izracunajP1()
{
  const float P1_DEADBAND = 1.5f;             // mrtvi pas [°C]
  const unsigned long P1_MOVE_INTERVAL = 10000UL; // premor med premiki [ms]

  static uint8_t lastMode = 255; // 0 = zaprto, 1 = dimnik (t9), 2 = kotel (t1)
  static float lastRefTemp = NAN;
  static unsigned long lastMoveMs = 0;

  uint8_t mode = 0;
  float curTemp = NAN;
  float minT = 0.0f;
  float maxT = 1.0f;

  if (stktOn == true && zrac_lop == 0 && !isnan(t9))
  {
    mode = 1;
    curTemp = t9;
    minT = 100.0f;
    maxT = 150.0f;
  }
  else if (stktOn == false && zrac_lop == 0 && !isnan(t1))
  {
    mode = 2;
    curTemp = t1;
    minT = 70.0f;
    maxT = 80.0f;
  }

  if (mode == 0)
  {
    P1 = 0;
    lastMode = 0;
    lastRefTemp = NAN;
    return;
  }

  unsigned long nowMs = millis();
  bool modeChanged = (mode != lastMode);
  bool deadbandExceeded = isnan(lastRefTemp) || (fabs(curTemp - lastRefTemp) >= P1_DEADBAND);
  bool atEdgeAndNotTarget = (curTemp <= minT && P1 != 250) || (curTemp >= maxT && P1 != 0);
  bool timeElapsed = (nowMs - lastMoveMs) >= P1_MOVE_INTERVAL;

  if (modeChanged || (timeElapsed && (deadbandExceeded || atEdgeAndNotTarget)))
  {
    float clamped = constrain(curTemp, minT, maxT);
    float ratio = (maxT - clamped) / (maxT - minT);
    P1 = (uint8_t)(ratio * 250.0f + 0.5f);
    lastRefTemp = clamped;
    lastMoveMs = nowMs;
    lastMode = mode;
  }
}

void kotlovnica()
{ 
  time_t t = t10;  //unix timestamp
  setTime(t);

 
  //ventilator pin 46  
  /*if (stktOn==true)
  {
  ventilator=150;
 
  }
  else if(stktOn==false && zrac_lop==0 )
  {
  d = (-20.5) * (t1) + 1895;  //80C - max(200) , 90C - min(70)
  if(d<100)   { d=100;}
  if(d>200) { d=200;}
  ventilator=d;
  //Serial.print("brez predgretja:");
  //Serial.println(a);
  } 
  else
  {
  ventilator=100;
  }*/
  
 //crpalka zalogovnika  pin 31
 if (stktOn==true && t1 >30 )
  {
   crp_zal=0;
  }
  else if (stktOn == false && zrac_lop == 0 )
  {
   crp_zal=0; 
  }
  else 
  {
   crp_zal=1;
  }
      
      //crpalka dviznega voda pin 27
  if (( crp_san ==1 && zrac_lop == 0 && t2 > 65 && setTemp > t5  )||(t1>90))
  {
   crp_rad=0;
  }
  else if (zrac_lop == 1 && t3 > 25 && setTemp > t5 )
  { 
  crp_rad=0;
  }
  else 
  {
   crp_rad=1;
  }

  //crpalka talnega gretja pin 29
  /*if (( zrac_lop == 0 &&  t2 > 66 && setTemp > t5)||(t1>90))
  { 
   crp_tal_g=0;
  }
   else if (zrac_lop == 1 && t3 > 25 && setTemp > t5 )
  {
   crp_tal_g=0;
  }
  else
  {
   crp_tal_g=1;
  } */   
     //pretocna crpalka pin 35
  if(hour()> 5 && hour() < 22 )
  {
    //Serial.println("crp-ON");
    crp_obt=0;
  }
  else
  {
    //Serial.println("crp-OFF");
   crp_obt=1;
  }
        // dnevna nocna temperatura
  if (hour()> 5 && hour() < 22)
  {
  setTemp=sobna;
  }
  else
  { 
  setTemp=nocna;
  }
      //sanitarna voda pin 37
  if((zrac_lop == 0 && t2 >63 && t6 < sanitarna )||(t1>90))
  {
   crp_san=0;
  }
  else if(zrac_lop == 1 && t6 < sanitarna && t3 > 25 )
  {
  crp_san=0;
  }
  else 
  {
  crp_san=1;
  }
  //Motorni pogon peč1
  izracunajP1();
  //Mešalni ventil dimniške tuljave pin 42
  if(zrac_lop == 0 && t1>70 )
  {
   mv_dim_tulj=0;
  }
  else
  {
   mv_dim_tulj=1;
  }
  //solarno 
   if ((t8-t7)>6)
   {
    crp_kol=0;
   }
    else
  {
   crp_kol=1;
  }

}

void krmiljenje()
{
  static uint8_t prevRocni = 0;

  if (rocniNacin == 0)
  {
    // Ob vrnitvi iz rocnega v avtomatski nacin osvezimo zacetek casovnih oken PID
    if (prevRocni != 0)
    {
      unsigned long now = millis();
      windowStartTime = now;
      windowStartTime1 = now;
      windowStartTime2 = now;
    }

    // stikalo predgretja (pin 44, aktivno LOW)
    if (digitalRead(44) == LOW)
    {
      stktOn = true;
    }
    else
    {
      stktOn = false;
    }

    // zracna loputa (aktivno LOW = 0)
    if (stktOn == true || t9 > 60)
    {
      zrac_lop = 0;
    }
    else
    {
      zrac_lop = 1;
    }

    kotlovnica();
    MesalniVentil();
    ogrevanje();
    Motpogsek();
  }
  else
  {
    // Rocni nacin: PID regulatorje postavimo v MANUAL, da ob vrnitvi na AVTO ne skocijo
    if (myPID.GetMode() == AUTOMATIC)
    {
      myPID.SetMode(MANUAL);
    }
    if (myPID1.GetMode() == AUTOMATIC)
    {
      myPID1.SetMode(MANUAL);
    }
    if (myPID2.GetMode() == AUTOMATIC)
    {
      myPID2.SetMode(MANUAL);
    }

    // Varnostna zascita pred pregretjem kotla tudi v rocnem nacinu
    if (!isnan(t1) && t1 > 90.0f)
    {
      crp_rad = 0;
      crp_san = 0;
    }
  }

  prevRocni = rocniNacin;

  // varnostna blokada nasprotnih smeri pogonov (vedno aktivna)
  Mv1();
  Mv2();
  motpog();
}