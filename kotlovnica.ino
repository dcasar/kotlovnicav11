
 //stikalo predgretja
 static boolean stktOn = false;
 // data array for modbus network sharing
double prejsna_t_dimnika=0;

int b=0;
int a=0;
int k=0;
  void kotlovnica()
{ 
  DateTime now = myRTC.now();
  //STIKALO PREDGRETJA
  if (digitalRead(47) == LOW )
  {
    stktOn=true;
  }
  else
  {
    stktOn=false; 
  }

  //zracna loputa pin 33
  if ( stktOn==true)
  {
    zrac_lop=0;
  }
  else if (stktOn == false && t8>40 && t1<100 )
  {
    zrac_lop=0;
  }
  else
  {
     zrac_lop=1; 
  }

     //ventilator pin 46
    
   if (stktOn==true  )
      {
        b = (-2.05) * ( t8) + 662,5;  //250C - max(200) , 300C - min(70)
        if(b<70) { b=70;}
        if(b>=200) { b=200;}
        ventilator=b;
        //Serial.print("z predgretjem: ");
        //Serial.println(b);
      }
    else if(stktOn==false )
     {
         a = (-20.5) * (t1) + 1895;  //80C - max(200) , 90C - min(70)
         if(a<70) { a=70;}
         if(a>=200) { a=200;}
          ventilator=a;
        //Serial.print("brez predgretja");
        //Serial.println(a);
     }
    
     //crpalka zalogovnika  pin 31
 if (zrac_lop==0 && t1 >30 )
  {
   crp_zal=0;
  }
  else if ((zrac_lop == 1 && t1 > 40 )||(zrac_lop == 1 && t3 > 40))
  {
   crp_zal=0; 
  }
  else 
  {
   crp_zal=1;
  }
      
      //crpalka dviznega voda pin 27
  if (( zrac_lop == 0 && t2 > 65 && setTemp > t5)||(t1>95))
  {
   crp_rad=0;
  }
  else if ((zrac_lop == 1 && t1 > 40 )||(zrac_lop == 1 && t3 > 40))
  { 
  crp_rad=0;
  }
  else 
  {
   crp_rad=1;
  }

     //crpalka talnega gretja pin 29
  if (( zrac_lop == 0 &&  t2 > 66 && setTemp > t5)||(t1>95))
  { 
   crp_tal_g=0;
  }
   else if ((zrac_lop == 1 && t1 > 40 )||(zrac_lop == 1 && t3 > 40))
  {
   crp_tal_g=0;
  }
  else
  {
   crp_tal_g=1;
  }    
     //pretocna crpalka pin 35
  if(now.hour()> 5 && now.hour() < 22 )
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
  if (now.hour()> 5 && now.hour() < 24)
  {
  setTemp=sobna;
  }
  else
  { 
  setTemp=nocna;
  }
      //sanitarna voda pin 37
  if((zrac_lop == 0 && t2 >63 && t6 < sanitarna )||(t1>95))
  {
   crp_san=0;
  }
  else if((zrac_lop == 1 && t6<sanitarna && t1 > 40 )||(zrac_lop == 1 && t6<sanitarna && t3 > 40))
  {
  crp_san=0;
  }
  else 
  {
  crp_san=1;
  }
      //Motorni pogon peč1
  if(stktOn == true && t8 >30 )
  {
  k=t8;
  if(k<250) { k=250;}
  if(k>=300) { k=300;}
  P1=map(k,250,300,255,10);
  } 
  else if(stktOn == false && t1 >30)
  {
  k=t1;
  if(k<75) { k=75;}
  if(k>=85) { k=85;}
  P1=map(k,75,85,255,10);
  }
  else
  {
    P1 = 0;
  }
    //Motorni pogon peč2
  if(stktOn == false )
  {
   
  }
      //Mešalni ventil dimniške tuljave pin 42
  if(zrac_lop == 0&& t1>60 )
  {
   mv_dim_tulj=0;
  }
  else
  {
   mv_dim_tulj=1;
  }

     // ALARM-HUPA pin 40
  if (stktOn == true && t9>250)
  {
   HUPA =0;
  }
  else
  {
   HUPA=1;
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