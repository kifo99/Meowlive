#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

#define SD_CS 5
#define SD_SCK 18
#define SD_MISO 19
#define SD_MOSI 23

void setup()
{
  Serial.begin(115200);
  delay(1500);

  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);

  const uint32_t speeds[] = {400000, 1000000, 4000000};
  for (uint32_t hz : speeds)
  {
    Serial.printf("Trying %u Hz... ", (unsigned)hz);
    if (SD.begin(SD_CS, SPI, hz))
    {
      Serial.println("OK");
      Serial.printf("Type: %d (1=MMC 2=SD 3=SDHC)\n", SD.cardType());
      Serial.printf("Size: %llu MB\n", SD.cardSize() / (1024 * 1024));
      return;
    }
    Serial.println("failed");
    SD.end();
    delay(200);
  }
}

void loop() {}