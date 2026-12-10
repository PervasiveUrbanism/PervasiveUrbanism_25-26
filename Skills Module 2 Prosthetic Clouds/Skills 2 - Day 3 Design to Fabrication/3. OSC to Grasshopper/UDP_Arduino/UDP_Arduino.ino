#include <SPI.h>
#include <SD.h>

const int CHIP_SELECT = 4;  // Confirm this for your shield
int recordNumber = 0;

void setup() {
  Serial.begin(9600);

  if (!SD.begin(CHIP_SELECT)) {
    Serial.println("SD initialisation failed.");
    while (true) {
      delay(100);
    }
  }

  // Remove the previous test file so this example starts fresh.
  // Do NOT do this if you need to preserve earlier measurements.
  SD.remove("TEST.CSV");

  File file = SD.open("TEST.CSV", FILE_WRITE);
  if (file) {
    file.println("index,value");
    file.close();
  } else {
    Serial.println("Could not create TEST.CSV");
  }
}

void loop() {
  File file = SD.open("TEST.CSV", FILE_WRITE);

  if (file) {
    file.print(recordNumber);
    file.print(",");
    file.println(recordNumber * 10);
    file.close();

    Serial.println("Saved one record.");
  } else {
    Serial.println("Could not open TEST.CSV");
  }

  recordNumber++;
  delay(1000);
}