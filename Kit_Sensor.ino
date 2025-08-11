#include "Arduino_SensorKit.h"
#include "SD.h"
#include <SPI.h>

#define IS_SD

File myFile;
const int chipSelect = 10;  // Chân CS của module SD
int sound_sensor = A2; //assign to pin A2

void setup() {
  Serial.begin(9600);
  delay(1000);

  Environment.begin();
  Accelerometer.begin();
  Pressure.begin();

#ifdef IS_SD
  pinMode(SS, OUTPUT);  // Phải set trước khi gọi SD.begin

  Serial.print("Initializing SD card...");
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

  // Tạo file mới với header CSV
  myFile = SD.open("test.txt", FILE_WRITE);
  if (myFile) {
    myFile.println("time,temperature,humidity,pressure,x_accel,y_accel,z_accel,sound");
    myFile.close();
    Serial.println("New file created with header.");
  } else {
    Serial.println("error opening test.txt");
  }
#endif  
}

void loop() {
  // Đọc dữ liệu cảm biến
  float Temp = Environment.readTemperature();
  float Humidity = Environment.readHumidity();
  uint32_t Press = Pressure.readPressure();
  float x = Accelerometer.readX();
  float y = Accelerometer.readY();
  float z = Accelerometer.readZ();

  int soundValue = 0;
  for (int i = 0; i < 32; i++) {
    soundValue += analogRead(sound_sensor);
  }
  soundValue >>= 5;

  // In ra Serial monitor
  Serial.print("Temperature = "); Serial.print(Temp); Serial.println(" C");
  Serial.print("Humidity = "); Serial.print(Humidity); Serial.println(" %");
  Serial.print("Pressure = "); Serial.print(Press); Serial.println(" Pa");
  Serial.print("Acceleration (x,y,z) = ");
  Serial.print(x); Serial.print(", "); Serial.print(y); Serial.print(", "); Serial.println(z);
  Serial.print("Sound Value = "); Serial.println(soundValue);
  if (soundValue > 500) {
    Serial.println("!!!!!!!!!!!!!!!!!!!!!! Loud Sound !!!!!!!!!!!!!!!!!!!!!!");
  }

#ifdef IS_SD
  // Mở file và ghi dòng CSV, có xuống dòng \n
  myFile = SD.open("test.txt", FILE_WRITE);
  if (myFile) {
    myFile.print(millis()); myFile.print(",");
    myFile.print(Temp); myFile.print(",");
    myFile.print(Humidity); myFile.print(",");
    myFile.print(Press); myFile.print(",");
    myFile.print(x); myFile.print(",");
    myFile.print(y); myFile.print(",");
    myFile.print(z); myFile.print(",");
    myFile.println(soundValue); // dòng cuối ko dấu phẩy, có xuống dòng
    myFile.close();
    Serial.println("Data written to SD.");
  } else {
    Serial.println("error opening test.txt");
  }
#endif

  delay(1000);
}
