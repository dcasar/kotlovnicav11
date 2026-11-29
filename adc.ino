
const char DEGREE_SYMBOL[] = { 0xB0, '\0' };

#define st_vzor 3

void temp1()
{
  time_t t = t10;  //unix timestamp
  setTime(t);
  //u8g2.clearBuffer();          // clear the internal memory
  //u8g2.setFont(u8g2_font_profont15_tf);   // choose a suitable font

  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);         
  u8g2.drawFrame(0,48,128,16); 

  u8g2.setCursor(5,13);    
  u8g2.print ("Time:"); 
  u8g2.setCursor(50,13);
  u8g2.print(hour(), DEC); 
  u8g2.print(':');
  u8g2.print(minute(), DEC);
  u8g2.print(':');
  u8g2.print(second(), DEC);

  u8g2.drawStr( 5, 29, "Kotel:");   
  u8g2.drawStr( 78, 29, kotel);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "Povr_vod:");   
  u8g2.drawStr( 78, 45,povr_vod);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");

  u8g2.drawStr( 5, 61, "Zalogov:");   
  u8g2.drawStr( 78, 61, zalogovnik);   
  u8g2.drawUTF8(110, 61, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 61, "C");
}
void temp2()
{
  time_t t = t10;  //unix timestamp
  setTime(t);
 // u8g2.clearBuffer();          // clear the internal memory
  //u8g2.setFont(u8g2_font_profont15_tf);   // choose a suitable font

  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);         
  u8g2.drawFrame(0,48,128,16);

  u8g2.setCursor(5,13);    
  u8g2.print ("Time:"); 
  u8g2.setCursor(50,13);
  u8g2.print(hour(), DEC); 
  u8g2.print(':');
  u8g2.print(minute(), DEC);
  u8g2.print(':');
  u8g2.print(second(), DEC);

  u8g2.drawStr( 5, 29, "Dviz_vod:");   
  u8g2.drawStr( 78, 29, dviz_vod);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "Sob_temp:");   
  u8g2.drawStr( 78, 45,sob_temp);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");

  u8g2.drawStr( 5, 61, "San_zg:");   
  u8g2.drawStr( 78, 61, san_zg);   
  u8g2.drawUTF8(110, 61, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 61, "C");
}
void temp3()
{ 
  time_t t = t10; //unix timestamp
  setTime(t);
  //u8g2.clearBuffer();          // clear the internal memory
  //u8g2.setFont(u8g2_font_profont15_tf);   // choose a suitable font

  u8g2.drawFrame(0,0,128,16);         
  u8g2.drawFrame(0,16,128,16); 
  u8g2.drawFrame(0,32,128,16);         
  u8g2.drawFrame(0,48,128,16); 
 
  u8g2.setCursor(5,13);    
  u8g2.print ("Time:"); 
  u8g2.setCursor(50,13);
  u8g2.print(hour(), DEC); 
  u8g2.print(':');
  u8g2.print(minute(), DEC);
  u8g2.print(':');
  u8g2.print(second(), DEC);

  u8g2.drawStr( 5, 29, "San_sp:");   
  u8g2.drawStr( 78, 29, san_sp);   
  u8g2.drawUTF8(110, 29, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 29, "C");

  u8g2.drawStr( 5, 45, "Kolektor:");   
  u8g2.drawStr( 78, 45,kolektor);   
  u8g2.drawUTF8(110, 45, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 45, "C");

  u8g2.drawStr( 5, 61, "Dimnik:");   
  u8g2.drawStr( 78, 61, dimnik);   
  u8g2.drawUTF8(110, 61, DEGREE_SYMBOL);
  u8g2.drawUTF8(115, 61, "C");
}
void formatTemp(float val, char *buf, size_t size)
{
  if (size < 8)
  {
    if (size > 0) buf[0] = '\0';
    return;
  }
  if (isnan(val) || isinf(val) || val < -999.9f || val > 999.9f)
  {
    snprintf(buf, size, "---");
    return;
  }
  dtostrf(val, 3, 1, buf);
}

void temp()
{
  formatTemp(t1, kotel, sizeof(kotel));
  formatTemp(t2, povr_vod, sizeof(povr_vod));
  formatTemp(t3, zalogovnik, sizeof(zalogovnik));
  formatTemp(t4, dviz_vod, sizeof(dviz_vod));
  formatTemp(t5, sob_temp, sizeof(sob_temp));
  formatTemp(t6, san_zg, sizeof(san_zg));
  formatTemp(t7, san_sp, sizeof(san_sp));
  formatTemp(t8, kolektor, sizeof(kolektor));
  formatTemp(t9, dimnik, sizeof(dimnik));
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
  Serial.print("Dimnik:"); 
  Serial.println(t9);
 
}
void adcinit()
{
  // AVCC (5V) referenca, kanal 0
  ADMUX = (1 << REFS0);
#ifdef MUX5
  ADCSRB &= ~(1 << MUX5);
#endif
  // Prescaler 128 -> 125 kHz ADC takt pri 16 MHz; brez ADC prekinitve (ADIE)
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

int adcread(uint8_t channel)
{
  ADMUX = (1 << REFS0) | (channel & 0x07);
#ifdef MUX5
  ADCSRB &= ~(1 << MUX5);
#endif
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC)) {}
  return ADCW;
}

float readThermistor(uint8_t channel)
{
  // Prvo branje po preklopu kanala zavržemo za stabilizacijo S/H kondenzatorja
  adcread(channel);

  uint32_t sum = 0;
  for (uint8_t i = 0; i < st_vzor; i++)
  {
    sum += adcread(channel);
  }

  float pov = (float)sum / st_vzor;
  if (pov <= 0.5f || pov >= 1022.5f)
  {
    return NAN;
  }

  float resistance = 10000.0f / (1023.0f / pov - 1.0f);
  if (resistance <= 0.0f)
  {
    return NAN;
  }

  float steinhart = log(resistance / 10000.0f);
  steinhart /= 3950.0f;
  steinhart += 1.0f / (25.0f + 273.15f);
  steinhart = 1.0f / steinhart;
  steinhart -= 273.15f;

  return steinhart;
}

void readThermistors()
{
  float * const channels[8] = { &t1, &t2, &t3, &t4, &t5, &t6, &t7, &t8 };
  for (uint8_t ch = 0; ch < 8; ch++)
  {
    *channels[ch] = readThermistor(ch);
  }
}

