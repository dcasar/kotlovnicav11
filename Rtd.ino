/*************************************************** 
  This is a library for the Adafruit PT100/P1000 RTD Sensor w/MAX31865

  Designed specifically to work with the Adafruit RTD Sensor
  ----> https://www.adafruit.com/products/3328

  This sensor uses SPI to communicate, 4 pins are required to  
  interface
  Adafruit invests time and resources providing this open source code, 
  please support Adafruit and open-source hardware by purchasing 
  products from Adafruit!

  Written by Limor Fried/Ladyada for Adafruit Industries.  
  BSD license, all text above must be included in any redistribution
 ****************************************************/



// Use software SPI: CS, DI, DO, CLK
Adafruit_MAX31865 max = Adafruit_MAX31865(50, 51, 52, 53);
// use hardware SPI, just pass in the CS pin
//Adafruit_MAX31865 max = Adafruit_MAX31865(10);

// The value of the Rref resistor. Use 430.0 for PT100 and 4300.0 for PT1000
#define RREF      430.0
// The 'nominal' 0-degrees-C resistance of the sensor
// 100.0 for PT100, 1000.0 for PT1000
#define RNOMINAL  100.0

void rtd_setup()
{
  max.begin(MAX31865_3WIRE);  // set to 2WIRE or 4WIRE as necessary
}


void RTD() 
{
  float C = max.temperature(RNOMINAL, RREF);
  uint8_t fault = max.readFault();
  if (fault || isnan(C) || isinf(C) || C < -50.0f || C > 850.0f)
  {
    if (fault)
    {
      max.clearFault();
    }
    t9 = NAN;
    return;
  }
  t9 = C;
}