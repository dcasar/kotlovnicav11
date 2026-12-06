#include <EEPROM.h>

#define RTC_BUILD_MAGIC 0x52544331UL
#define EEPROM_RTC_ADDR 0

struct RtcBuildStamp {
  uint32_t magic;
  uint32_t buildUnixTime;
};

char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

void auto_setup() {
  Wire.begin(); 

#ifndef ESP8266
  // Počakaj max 3 sekunde na serijski monitor (native USB); na Mega brez USB ni potrebno
  unsigned long _serialWait = millis();
  while (!Serial && millis() - _serialWait < 3000);
#endif

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }

  DateTime compiled(F(__DATE__), F(__TIME__));
  uint32_t buildTime = compiled.unixtime();

  RtcBuildStamp stamp;
  EEPROM.get(EEPROM_RTC_ADDR, stamp);

  bool isNewBuild = (stamp.magic != RTC_BUILD_MAGIC) || (stamp.buildUnixTime != buildTime);

  if (rtc.lostPower() || isNewBuild) {
    if (rtc.lostPower()) {
      Serial.println("RTC lost power, let's set the time!");
    } else {
      Serial.println("New upload detected, updating RTC time!");
    }
    // Nastavi RTC na datum in uro prevajanja kode
    rtc.adjust(compiled);
    stamp.magic = RTC_BUILD_MAGIC;
    stamp.buildUnixTime = buildTime;
    EEPROM.put(EEPROM_RTC_ADDR, stamp);
  }

  // Za ročno nastavitev točno določene ure odkomentiraj spodnjo vrstico:
  // rtc.adjust(DateTime(2026, 12, 6, 8, 12, 0));
}

void dateTime() 
{
    static unsigned long lastRtcRead = 0;
    static bool rtcInitialized = false;
    unsigned long nowMs = millis();
    if (rtcInitialized && (nowMs - lastRtcRead < 250)) {
        return;
    }
    lastRtcRead = nowMs;
    rtcInitialized = true;

    DateTime now = rtc.now();
    t10=now.unixtime();
   /*
    Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(" (");
    Serial.print(daysOfTheWeek[now.dayOfTheWeek()]);
    Serial.print(") ");
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.println(); */
    
  
   /*  
    Serial.print(" since midnight 1/1/1970 = ");
    Serial.print(now.unixtime());
    Serial.print("s = ");
    Serial.print(now.unixtime() / 86400L);
    Serial.println("d");

    // calculate a date which is 7 days, 12 hours, 30 minutes, 6 seconds into the future
    DateTime future (now + TimeSpan(7,12,30,6));

    Serial.print(" now + 7d + 12h + 30m + 6s: ");
    Serial.print(future.year(), DEC);
    Serial.print('/');
    Serial.print(future.month(), DEC);
    Serial.print('/');
    Serial.print(future.day(), DEC);
    Serial.print(' ');
    Serial.print(future.hour(), DEC);
    Serial.print(':');
    Serial.print(future.minute(), DEC);
    Serial.print(':');
    Serial.print(future.second(), DEC);
    Serial.println();

    Serial.print("Temperature: ");
    Serial.print(rtc.getTemperature());
    Serial.println(" C");

    Serial.println();
 */
}

