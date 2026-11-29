
 
void ura() 
{ 
  time_t t = t10;  //unix timestamp
  setTime(t);
  u8g2.clearBuffer();          // clear the internal memory
  u8g2.setFont(u8g2_font_profont15_tf);   // choose a suitable font
  u8g2.setCursor(5,13);
  u8g2.print ("Date ");
  u8g2.setCursor(48,13);
  u8g2.print(day(), DEC);
  u8g2.print('/');
  u8g2.print(month(), DEC);
  u8g2.print('/');
  u8g2.print(year(), DEC);
  u8g2.setCursor(5,32);
  u8g2.setFont(u8g2_font_profont17_tf);
  u8g2.print ("Time ");
  u8g2.setCursor(50,32);
  u8g2.print(hour(), DEC);
  u8g2.print(':');
  u8g2.print(minute(), DEC);
  u8g2.print(':');
  u8g2.print(second(), DEC);
  u8g2.setFont(u8g2_font_profont22_tf);
  u8g2.drawStr(5,60,"KOTLOVNICA");
  u8g2.drawFrame(0, 0, 128, 64);
  u8g2.sendBuffer();         // transfer internal memory to the display
 
}