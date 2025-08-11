#include "Arduino_SensorKit.h"
#include <SPI.h>
#include <SD.h>

File myFile;

const int chipSelect = 10;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  while(!Serial);
  
  Accelerometer.begin();

   Serial.print("Initializing SD card...");
 
   pinMode(SS, OUTPUT);
   
  if (!SD.begin(chipSelect)) {
    Serial.println("initialization failed!");
    return;
  }
  Serial.println("initialization done.");
    // Xóa file cũ nếu muốn
  if (SD.exists("test.txt")) {
    SD.remove("test.txt");
    Serial.println("Old file removed.");
  }
  myFile = SD.open("test.txt", FILE_WRITE);
  
  if (myFile) {
    // Serial.print("Writing to test.txt...");
    // myFile.println("testing 1, 2, 3.");
	// close the file:
    myFile.close();
    Serial.println("New file created.");
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  // 3 axis
  Serial.print("x:"); 
  Serial.print(Accelerometer.readX()); 
  Serial.print("  ");
  Serial.print("y:"); 
  Serial.print(Accelerometer.readY());        
  Serial.print("  ");
  Serial.print("z:"); 
  Serial.println(Accelerometer.readZ());
float x = Accelerometer.readX();
float y = Accelerometer.readY();
float z = Accelerometer.readZ();

 myFile = SD.open("test.txt", FILE_WRITE);
  
  if (myFile) {
    Serial.print("Writing to test.txt...");
    myFile.println(String(x) + "," + String(y)  + "," + String(z));
	// close the file:
    myFile.close();
    Serial.println("done.");
  } else {
    // if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
  
  // re-open the file for reading:
  myFile = SD.open("test.txt");
  if (myFile) {
    Serial.println("test.txt:");
    
    // read from the file until there's nothing else in it:
    while (myFile.available()) {
    	Serial.write(myFile.read());
    }
    // close the file:
    myFile.close();
  } else {
  	// if the file didn't open, print an error:
    Serial.println("error opening test.txt");
  }
  delay(1000);
	// nothing happens after setup
  delay(500);
}
