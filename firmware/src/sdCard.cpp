#include "sdCard.h"

void sdInit()
{
  SD.begin(SD_CS_PIN);
}
