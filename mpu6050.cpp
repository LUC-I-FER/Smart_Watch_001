#include <Arduino.h>
#include<Wire.h>

#define I2C_SDA 22
#define I2C_SCL 23

#define MPU6050_ADDR 0x68

#define MPU6050_ACCEL_XOUT_H 0x3B  // Fixed the define name
#define MPU6050_PWR_MGMT_1 0x6B
#define MPU6050_WHO_AM_I 0x75

int16_t accelX, accelY, accelZ;
int16_t gyro_X, gyro_Y, gyro_Z;
int16_t temp;

int16_t accelOffsetX = 0, accelOffsetY = 0, accelOffsetZ = 0;
int16_t gyroOffsetX = 0, gyroOffsetY = 0, gyroOffsetZ = 0;

void clearSerial(void);
void readMPU6050(void);
void displayMPU6050(void);
void autoCalibrate(void);
void applyCalibration(void);
void displayTableHeader(void);

void setup() {
  Serial.begin(115200);
  clearSerial();
  Wire.begin(I2C_SDA, I2C_SCL);

  Serial.println("Initializing MPU6050...");
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(MPU6050_PWR_MGMT_1);
  Wire.write(0x00);
  Wire.endTransmission(true);

  delay(100);

  Serial.println("Verifying the connection...");
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(MPU6050_WHO_AM_I);
  Wire.endTransmission(false);
  
  uint8_t byteR = Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)1, (bool)true);

  if (byteR == 1) {
    byte whoAmI = Wire.read();
    Serial.print("WHO_AM_I register: 0x");
    Serial.println(whoAmI, HEX);
    
    if (whoAmI == 0x68 || whoAmI == 0x71) {
      Serial.println("MPU6050 connection successful!");
    } else {
      Serial.println("MPU6050 connection failed - wrong device ID");
      while(1);
    }
  } else {
    Serial.println("Failed to read from MPU6050");
    while(1);
  }

  Serial.println("Place sensor flat and still for calibration...");
  delay(3000);
  autoCalibrate();

  clearSerial();
  Serial.println("Starting MPU6050 readings...");
  Serial.println("=================================");
  displayTableHeader();
}

void loop() {
    readMPU6050();
    applyCalibration();
    displayMPU6050();
    delay(100);  // Increased delay for better readability
}

void clearSerial() {
  Serial.write(27);       // ESC
  Serial.print("[2J");    // Clear screen
  Serial.write(27);       // ESC
  Serial.print("[H");     // Cursor home
}

void readMPU6050(){
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(MPU6050_ACCEL_XOUT_H);
  Wire.endTransmission(false);

  uint8_t bytesReceived = Wire.requestFrom((uint8_t)MPU6050_ADDR, (uint8_t)14, (bool)true);

  if (bytesReceived == 14) {
    accelX = Wire.read() << 8 | Wire.read();
    accelY = Wire.read() << 8 | Wire.read();
    accelZ = Wire.read() << 8 | Wire.read();
    temp = Wire.read() << 8 | Wire.read();
    gyro_X = Wire.read() << 8 | Wire.read();
    gyro_Y = Wire.read() << 8 | Wire.read();
    gyro_Z = Wire.read() << 8 | Wire.read();
  }
}

void displayTableHeader(void) {
  Serial.println("+=================+============+============+============+============+");
  Serial.println("|     Sensor      |     X      |     Y      |     Z      |   Temp     |");
  Serial.println("+=================+============+============+============+============+");
}

void displayMPU6050(){
  // Convert temperature to Celsius
  float tempC = temp / 340.0 + 36.53;
  
  // Display accelerometer data
  Serial.print("| Accelerometer   ");
  Serial.print("| ");
  Serial.print(accelX); Serial.print("     ");
  Serial.print("| ");
  Serial.print(accelY); Serial.print("     ");
  Serial.print("| ");
  Serial.print(accelZ); Serial.print("     ");
  Serial.print("|            |");
  Serial.println();
  
  // Display gyroscope data
  Serial.print("| Gyroscope       ");
  Serial.print("| ");
  Serial.print(gyro_X); Serial.print("     ");
  Serial.print("| ");
  Serial.print(gyro_Y); Serial.print("     ");
  Serial.print("| ");
  Serial.print(gyro_Z); Serial.print("     ");
  Serial.print("| ");
  Serial.print(tempC, 1); Serial.print(" C      |");
  Serial.println();
  
  // Display separator line
  Serial.println("+-----------------+------------+------------+------------+------------+");
}

void applyCalibration(void) {
  // Apply calibration directly to raw variables
  accelX -= accelOffsetX;
  accelY -= accelOffsetY;
  accelZ -= accelOffsetZ;
  
  gyro_X -= gyroOffsetX;
  gyro_Y -= gyroOffsetY;
  gyro_Z -= gyroOffsetZ;
}

void autoCalibrate(void) {
  Serial.println("Auto-calibrating... DO NOT MOVE SENSOR!");
  
  int32_t accelSumX = 0, accelSumY = 0, accelSumZ = 0;
  int32_t gyroSumX = 0, gyroSumY = 0, gyroSumZ = 0;
  const int samples = 100;
  
  for(int i = 0; i < samples; i++) {
    readMPU6050();
    
    accelSumX += accelX;
    accelSumY += accelY;
    accelSumZ += accelZ;
    
    gyroSumX += gyro_X;
    gyroSumY += gyro_Y;
    gyroSumZ += gyro_Z;
    
    delay(10);
  }
  
  // Calculate average offsets
  accelOffsetX = accelSumX / samples;
  accelOffsetY = accelSumY / samples;
  accelOffsetZ = (accelSumZ / samples) - 16384;  // Subtract 1g for Z-axis
  
  gyroOffsetX = gyroSumX / samples;
  gyroOffsetY = gyroSumY / samples;
  gyroOffsetZ = gyroSumZ / samples;
  
  Serial.println("Calibration complete!");
  Serial.print("Accel Offsets - X:"); Serial.print(accelOffsetX);
  Serial.print(" Y:"); Serial.print(accelOffsetY);
  Serial.print(" Z:"); Serial.println(accelOffsetZ);
  
  Serial.print("Gyro Offsets - X:"); Serial.print(gyroOffsetX);
  Serial.print(" Y:"); Serial.print(gyroOffsetY);
  Serial.print(" Z:"); Serial.println(gyroOffsetZ);
  Serial.println();
}