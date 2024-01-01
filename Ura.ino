
 
void ura() 
{
  DateTime now =  myRTC.now();
  u8g2.clearBuffer();          // clear the internal memory
  u8g2.setFont(u8g2_font_amstrad_cpc_extended_8f);   // choose a suitable font
  u8g2.setCursor(5,23);
  u8g2.print ("Date: ");
  u8g2.setCursor(46,23);
  u8g2.print(now.day(), DEC);
  u8g2.print('/');
  u8g2.print(now.month(), DEC);
  u8g2.print('/');
  u8g2.print(now.year(), DEC);
  u8g2.setCursor(5,32);
  u8g2.print ("Time: ");
  u8g2.setCursor(57,32);
  u8g2.print(now.hour(), DEC);
  u8g2.print(':');
  u8g2.print(now.minute(), DEC);
  u8g2.print(':');
  u8g2.print(now.second(), DEC);
  u8g2.setFont(u8g2_font_profont22_tf);
  u8g2.drawStr(5,62,"KOTLOVNICA");
  u8g2.drawFrame(0, 0, 128, 64);
  u8g2.sendBuffer();          // transfer internal memory to the display
 
}