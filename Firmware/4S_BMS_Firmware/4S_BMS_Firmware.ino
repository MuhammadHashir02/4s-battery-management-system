#include <Arduino.h>
#include "OneWire.h"
#include "DallasTemperature.h"
#include <Adafruit_SSD1306.h>
#include <EEPROM.h> // Include the EEPROM library

// Define to which pin of the Arduino the 1-Wire bus is connected:
#define ONE_WIRE_BUS 12
#define OLED_RESET 4
#define TEMP_THRESHOLD 45 // Temperature threshold in degrees Celsius
#define Fan_THRESHOLD 30 // Temperature threshold in degrees Celsius
#define EEPROM_ADDR_SOH 0 // Example EEPROM address for storing SoH value

// Create a new instance of the oneWire class to communicate with any OneWire device:
OneWire oneWire(ONE_WIRE_BUS);

// Pass the oneWire reference to DallasTemperature library:
DallasTemperature sensors(&oneWire);

// Create an instance of the SSD1306 display
Adafruit_SSD1306 display(OLED_RESET);

// Define constants
const int numCells = 4;
const float cellThreshold = 0.01; // Voltage difference threshold for balancing (in volts)
const int balanceCurrent = 100; // Balancing current limit in milliamps (adjust based on resistors and safety)
const int adcResolution = 1023; // Assuming 10-bit ADC (check your Arduino model)
const float referenceVoltage = 5.0; // Reference voltage for ADC conversion (check your setup)

// Define pins
const int cellPins[numCells] = {A0, A1, A2, A3}; // pins for voltage read
const int balancePins[numCells] = {5, 6, 7, 8}; // pins for Drain resistor for cell balancing

float cellVoltages[numCells];
float cellVolt[numCells];
float tol = 0.005; // 5mV max voltage difference (tightened tolerance)
float temp_cell[4];
float cell[4];
float B[4];
float diff[4];
int BAT[4];

// Define EEPROM addresses for storing data
#define EEPROM_ADDR_SOC 0 // EEPROM address for storing SOC (State of Charge)
#define EEPROM_ADDR_CYCLE_COUNT 2 // EEPROM address for storing cycle count

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600);  //RX2 = 17, TX2 = 16
  sensors.begin();

  // Initialize the OLED display
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.display();
  delay(100);  // Pause for 1 second
  display.clearDisplay();

  BAT[0] = 5;
  BAT[1] = 6;
  BAT[2] = 7;
  BAT[3] = 8;

  pinMode(BAT[0], OUTPUT);
  pinMode(BAT[1], OUTPUT);
  pinMode(BAT[2], OUTPUT);
  pinMode(BAT[3], OUTPUT);
  digitalWrite(BAT[0], LOW);
  digitalWrite(BAT[1], LOW);
  digitalWrite(BAT[2], LOW);
  digitalWrite(BAT[3], LOW);

  pinMode(9, OUTPUT); // Set pin D9 as output for controlling external device
  pinMode(10, OUTPUT); // Set pin D10 as output for controlling external device
  pinMode(11, OUTPUT); // Set pin D11 as output for controlling external device
  pinMode(13, OUTPUT); // Set pin D13 as output for controlling the fan

  // Use default reference voltage for ADC
  analogReference(DEFAULT);
}

void loop() {
  unsigned int x = 0;
  float AcsValue = 0.0, Samples = 0.0, AvgAcs = 0.0, AcsValueF = 0.0;

  for (int x = 0; x < 150; x++) { // Get 150 samples
    AcsValue = analogRead(A4);     // Read current sensor values   
    Samples = Samples + AcsValue;  // Add samples together
    delay(2); // let ADC settle before next sample 3ms
  }
  AvgAcs = Samples / 150.0; // Taking Average of Samples

  // Convert ADC value to current (in A)
  AcsValueF = ((2.5 - (AvgAcs * (referenceVoltage / adcResolution))) / 0.185) + 0.2;

  sensors.requestTemperatures();

  // Fetch the temperature in degrees Celsius for device index 0:
  float tempC = sensors.getTempCByIndex(0);
  // Fetch the temperature in degrees Fahrenheit for device index 0:
  float tempF = sensors.getTempFByIndex(0);

  // Read cell voltages
  digitalWrite(BAT[0], LOW);
  digitalWrite(BAT[1], LOW);
  digitalWrite(BAT[2], LOW);
  digitalWrite(BAT[3], LOW);
  delay(1000);  // increase delay for readability

  // Take multiple readings and average them for stability
  const int numReadings = 2000; // Increase number of readings for better averaging
  for (int i = 0; i < numCells; i++) {
    float total = 0;
    for (int j = 0; j < numReadings; j++) {
      int adcValue = analogRead(cellPins[i]);
      total += (adcValue * referenceVoltage) / adcResolution;
      delay(2); // Small delay between readings
    }
    cellVolt[i] = total / numReadings;
  }

  // Apply calibration to correct voltage readings (adjust as needed)
  cellVolt[0] *= 11.0;
  cellVolt[1] *= 11.0;
  cellVolt[2] *= 11.0;
  cellVolt[3] *= 11.0;

  B[0] = cellVolt[0] + 0.08 ;    //precise factor
  B[1] = cellVolt[1] - cellVolt[0] - 0.15;   //precise factor
  B[2] = cellVolt[2] - cellVolt[1] - 0.15;   //precise factor
  B[3] = cellVolt[3] - cellVolt[2] - 0.15;   //precise factor

  // Calculate total voltage
  float totalVoltage = 0;
  for (int i = 0; i < numCells; i++) {
    totalVoltage += B[i];
  }

  // Calculate SOC
  float soc = ((totalVoltage - 12.0) / (16.8 - 12.0)) * 100.0;
  if (soc > 100) soc = 100; // Cap SOC at 100%
  if (soc < 0) soc = 0;     // Floor SOC at 0%
  int socInt = static_cast<int>(soc); // Convert SOC to integer

  // Control pin D10 based on SOC
  if (socInt < 100) {
    digitalWrite(10, HIGH); // Set pin D10 high if SOC is less than 100%
  } else {
    digitalWrite(10, LOW); // Set pin D10 low if SOC is 100%
  }

  // Control pin D11 based on SOC
  if (socInt > 0) {
    digitalWrite(11, HIGH); // Set pin D11 high if SOC is greater than 0%
  } else {
    digitalWrite(11, LOW); // Set pin D11 low if SOC is near 0%
  }

  // Estimate cycle count (for demonstration purposes, assuming a constant value)
  int cycleCount = 20; // Example cycle count value

  // Calculate State of Health (SoH)
  // SoH can be calculated based on various factors such as cycle count, total voltage, etc.
  // For demonstration, let's use a simple linear equation
  int SoH = 100.0 - (cycleCount * 0.02); // Example linear equation
  int SoHInt = static_cast<int>(SoH);
  // Cap SoH between 0 and 100
  if (SoH < 0) SoH = 0;
  if (SoH > 100) SoH = 100;

  // Display values on the Serial Monitor
  Serial.print("B1: ");
  Serial.print(B[0], 3);
  Serial.print("  B2: ");
  Serial.print(B[1], 3);
  Serial.print("  B3: ");
  Serial.print(B[2], 3);
  Serial.print("  B4: ");
  Serial.println(B[3], 3);

  Serial.print("Temperature: ");
  Serial.print(tempC);
  Serial.print(" \xC2\xB0"); // shows degree symbol
  Serial.print("C  |  ");
  Serial.print(tempF);
  Serial.print(" \xC2\xB0"); // shows degree symbol
  Serial.println("F");

  Serial.print("Current: ");
  Serial.print(AcsValueF); // Print the read current on Serial monitor
  Serial.println(" A");

  Serial.print("Total Voltage: ");
  Serial.print(totalVoltage, 2);
  Serial.println(" V");

  Serial.print("State of Charge: ");
  Serial.print(socInt);
    Serial.print(" %");

  Serial.print("State of Health: ");
  Serial.print(SoHInt);
  Serial.println("%");

  String data = String(AcsValueF) + "," + String(totalVoltage) + "," + String(tempC) + "," + String(socInt) + "," + String(SoHInt);
  Serial2.println(data);
  // Store SoH value in EEPROM
  int SoHValue = static_cast<int>(SoH); // Convert SoH to integer for EEPROM storage
  EEPROM.put(EEPROM_ADDR_SOH, SoHValue);

  // Update OLED display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0, 0);
  display.print("B1: ");
  display.print(B[0], 3);
  display.print("V");

  display.setCursor(0, 8);
  display.print("B2: ");
  display.print(B[1], 3);
  display.print("V");

  display.setCursor(0, 16);
  display.print("B3: ");
  display.print(B[2], 3);
  display.print("V");

  display.setCursor(0, 24);
  display.print("B4: ");
  display.print(B[3], 3);
  display.print("V");

  display.setCursor(64, 0);
  display.print("T: ");
  display.print(tempC);
  display.print("C");

  display.setCursor(64, 8);
  display.print("C: ");
  display.print(AcsValueF);
  display.print("A");

  display.setCursor(64, 16);
  display.print("SOC: ");
  display.print(socInt); // Print the SOC as integer
  display.print("%");

  display.setCursor(64, 24);
  display.print("SoH: ");
  display.print(SoHInt);
  display.print("%");

  display.display();

  // Control pin D9 based on temperature threshold
  if (tempC > TEMP_THRESHOLD) {
    digitalWrite(9, HIGH); // Set pin D9 high if temperature exceeds threshold
  } else {
    digitalWrite(9, LOW); // Set pin D9 low if temperature is below threshold
  }

  // Control Fan D13 Pin when temp is above 30
  if (tempC > Fan_THRESHOLD) {
    digitalWrite(13, HIGH); // Set pin D13 high if temperature exceeds threshold
  } else {
    digitalWrite(13, LOW); // Set pin D13 low if temperature is below threshold
  }

  // Calculate differences and balance cells
  if ((B[0] <= B[1]) && (B[0] <= B[2]) && (B[0] <= B[3])) {
    diff[0] = 0;
    diff[1] = B[1] - B[0];
    diff[2] = B[2] - B[0];
    diff[3] = B[3] - B[0];
  } else if ((B[1] <= B[0]) && (B[1] <= B[2]) && (B[1] <= B[3])) {
    diff[0] = B[0] - B[1];
    diff[1] = 0;
    diff[2] = B[2] - B[1];
    diff[3] = B[3] - B[1];
  } else if ((B[2] <= B[0]) && (B[2] <= B[1]) && (B[2] <= B[3])) {
    diff[0] = B[0] - B[2];
    diff[1] = B[1] - B[2];
    diff[2] = 0;
    diff[3] = B[3] - B[2];
  } else {
    diff[0] = B[0] - B[3];
    diff[1] = B[1] - B[3];
    diff[2] = B[2] - B[3];
    diff[3] = 0;
  }

  for (int i = 0; i < numCells; i++) {
    if (diff[i] > tol) {
      digitalWrite(BAT[i], HIGH);
      Serial.print("Balance Cell: ");
      Serial.print(i);
      Serial.println(": HIGH");
    } else {
      digitalWrite(BAT[i], LOW);
      Serial.print("Balance Cell: ");
      Serial.print(i);
      Serial.println(": LOW");
    }
  }
  delay(500); // Adjust delay based on desired monitoring frequency
}