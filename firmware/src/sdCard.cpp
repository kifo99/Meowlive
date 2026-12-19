#include "sdCard.h"

void sdInit()
{
  SD.begin(SD_CS_PIN);
}

void createPlaylist(const char *playlist)
{

  if (!SD.mkdir(playlist))
    Serial.println("Failed to create path");
}

void printDir(const char *dirname, uint8_t levels)
{
  File root = SD.open(dirname);
  if (!root || !root.isDirectory())
    return;

  File file = root.openNextFile();
  while (file)
  {
    for (int i = 0; i < levels; i++)
      Serial.print("  ");

    if (file.isDirectory())
    {
      Serial.printf("[%s]\n", file.name());
      printDir(file.path(), levels + 1);
    }
    else
    {
      Serial.printf("%s (%d)\n", file.name(), file.size());
    }
    file = root.openNextFile();
  }
}