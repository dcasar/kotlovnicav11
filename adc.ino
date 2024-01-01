#define st_vzor 5
int vzor[st_vzor];
int vzor1[st_vzor];
int vzor2[st_vzor];
int vzor3[st_vzor];
int vzor4[st_vzor];
int vzor5[st_vzor];
int vzor6[st_vzor];
int vzor7[st_vzor];
const char DEGREE_SYMBOL[] = { 0xB0, '\0' };

void temp1()
{ 
  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);                   
  
  u8g2.drawStr( 5, 13, "Kotel:");   
  u8g2.drawStr( 80, 13, kotel);   
  u8g2.drawUTF8(110, 13, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 13, "C");

  u8g2.drawStr( 5, 29, "Povr-vod:");   
  u8g2.drawStr( 80, 29, povr_vod);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "Zalogovnik:");   
  u8g2.drawStr( 80, 45, zalogovnik);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");

}
void temp2()
{ 
  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);         
            
  u8g2.drawStr( 5, 13, "Dviz_vod:");   
  u8g2.drawStr( 80, 13, dviz_vod);   
  u8g2.drawUTF8(110, 13, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 13, "C");

  u8g2.drawStr( 5, 29, "Sob_temp:");   
  u8g2.drawStr( 80, 29, sob_temp);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "San_zg:");   
  u8g2.drawStr( 80, 45, san_zg);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");  

}
void temp3()
{ 

  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);                   
  
  u8g2.drawStr( 5, 13, " San_sp:");   
  u8g2.drawStr( 80, 13,  san_sp);   
  u8g2.drawUTF8(110, 13, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 13, "C");

  u8g2.drawStr( 5, 29, " Kolektor:");   
  u8g2.drawStr( 80, 29, kolektor);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "Dimnik:");   
  u8g2.drawStr( 80, 45, dimnik);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");

}
void temp()
{
  float t = t1;
  dtostrf(t, 3, 1, kotel);

  float h = t2;
  dtostrf(h, 3, 1, povr_vod);

  float c = t3;
  dtostrf(c, 3, 1, zalogovnik);

  float d = t4;
  dtostrf(d, 3, 1, dviz_vod);

  float e = t5;
  dtostrf(e, 3, 1, sob_temp);

  float f = t6;
  dtostrf(f, 3, 1, san_zg);

  float j = t7;
  dtostrf(j, 3, 1, san_sp);

  float i = t8;
  dtostrf(i, 3, 1, kolektor);

}
void print_temp()
{ 
  Serial.print("Kotel:"); 
  Serial.println(t1);
  Serial.print("Povr_vod:"); 
  Serial.println(t2);
  Serial.print("Zalogovnik:"); 
  Serial.println(t3);
  Serial.print("Dviz_vod:"); 
  Serial.println(t4);
  Serial.print("Sob_temp:"); 
  Serial.println(t5);
  Serial.print("San_zg:"); 
  Serial.println(t6);
  Serial.print("San_sp:"); 
  Serial.println(t7);
  Serial.print("Kolektor:"); 
  Serial.println(t8);
  delay(800);
}
void adcinit()
{
	ADCSRA |= (1<<ADPS2);
	ADMUX |= (1<<REFS0) | (1<<REFS1);
	ADCSRA |= (1<<ADIE);
	ADCSRA |= (1<<ADEN);
}

int adcread(char channel)
{
	/* set input channel to read */
	ADMUX = 0x40 | (channel & 0x07);   // 0100 0000 | (channel & 0000 0100)
	/* Start ADC conversion */
	ADCSRA |= (1<<ADSC);
	/* Wait until end of conversion by polling ADC interrupt flag */
	while (!(ADCSRA & (1<<ADIF)));
	/* Clear interrupt flag */
	ADCSRA |= (1<<ADIF);
	//_delay_ms(1);                      /* Wait a little bit */
	/* Return ADC word */
  return ADCW;
}

float getT1()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor[i] =adcread(0);	
  
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   

	return steinhart;
}
float getT2()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor1[i] =adcread(1);	
   
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor1[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}
float getT3()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor2[i] =adcread(2);	
   
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor2[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}
float getT4()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor3[i] =adcread(3);	
 
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor3[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart ;
}
double getT5()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor4[i] =adcread(4);	
  
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor4[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}
float getT6()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor5[i] =adcread(5);	
  
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor5[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}
float getT7()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor6[i] =adcread(6);	
 
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor6[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}
float getT8()
{
  uint8_t i;
  float pov;

  // take N samples in a row, with a slight delay
  for (i=0; i< st_vzor; i++) 
  {
  vzor7[i] =adcread(7);	
  
  }
  
  // average all the samples out
  pov = 0;
  for (i=0; i< st_vzor; i++) {
  pov += vzor7[i];
  }
  pov /= st_vzor;

  pov = 1023 / pov - 1;
  pov = 10000 / pov;

  float steinhart;
  steinhart = pov / 10000;     // (R/Ro)
  steinhart = log(steinhart);                  // ln(R/Ro)
  steinhart /= 3950;                   // 1/B * ln(R/Ro)
  steinhart += 1.0 / (25 + 273.15); // + (1/To)
  steinhart = 1.0 / steinhart;                 // Invert
  steinhart -= 273.15;   
	
	return steinhart;
}

ISR(ADC_vect)
{
  switch (ADMUX)
 {
   case 0xC0:
   t1=getT1();
 
   ADMUX = 0xC1;
   break;
   
   case 0xC1:
   t2=getT2();
  
   ADMUX = 0xC2;
   break;
   
   case 0xC2:
   t3=getT3();
   
   ADMUX = 0xC3;
   break;
   
   case 0xC3:
   t4=getT4();
    
   ADMUX = 0xC4;
   break;
   
   case 0xC4:
   t5=getT5();
   
   ADMUX = 0xC5;
   break;
   
   case 0xC5:
   t6=getT6();
   
   ADMUX = 0xC6;
   break;
   
   case 0xC6:
   t7= getT7();
   
   ADMUX = 0xC7;
   break;
   
   case 0xC7:
   t8=getT8();

   ADMUX = 0xC0;
   break;

   default:
   //Default code
    break;
  }
 ADCSRA |=( 1<<ADSC);
}
 




