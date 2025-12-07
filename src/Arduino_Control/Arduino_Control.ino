#include <SoftwareSerial.h>

// === Sensors ===
const int TDS_PIN = A1;
const int PH_PIN = A0;
const int TRIG_PIN = 2;
const int ECHO_PIN = 3;

// === Pumps ===
const int pump1 = 9;   // Base
const int pump2 = 10;  // Acid
const int pump3 = 11;  // Nutrient
const int pump4 = 12;  // Water

// === Serial to NodeMCU ===
SoftwareSerial nodeSerial(6, 7); // RX, TX

// === Values ===
float tdsValue, phValue, waterLevel;

void setup() {
  Serial.begin(9600);
  nodeSerial.begin(9600);

  pinMode(pump1, OUTPUT);
  pinMode(pump2, OUTPUT);
  pinMode(pump3, OUTPUT);
  pinMode(pump4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  Serial.println("✅ Hydroponic system started...");
}

void loop() {
  phValue = readPH();
  tdsValue = readTDS();
  waterLevel = readWaterLevel();

  if (phValue < 6.2) {
    Serial.println("📢 Pump1 ON (Base - pH Low)");
    digitalWrite(pump1, HIGH);
    delay(2000);
    digitalWrite(pump1, LOW);
  } else if (phValue > 6.8) {
    Serial.println("📢 Pump2 ON (Acid - pH High)");
    digitalWrite(pump2, HIGH);
    delay(2000);
    digitalWrite(pump2, LOW);
  }

  if (tdsValue < 700) {
    Serial.println("📢 Pump3 ON (Nutrient - Low TDS)");
    digitalWrite(pump3, HIGH);
    delay(2000);
    digitalWrite(pump3, LOW);
  }

  if (waterLevel > 20) {
    Serial.println("📢 Pump4 ON (Water - Low Water Level)");
    digitalWrite(pump4, HIGH);
    delay(3000);
    digitalWrite(pump4, LOW);
  }

  String data = "pH:" + String(phValue, 2) +
                ", TDS:" + String(tdsValue, 2) +
                ", Water Level:" + String(waterLevel, 2) + "cm";
  nodeSerial.println(data);
  Serial.println("🔁 " + data);

  delay(3000);
}

// === Sensor Functions ===
float readPH() {
  int raw = analogRead(PH_PIN);
  float voltage = raw * (5.0 / 1023.0);
  float ph = 7 + ((voltage - 1.35) / 0.18);  // H-101 calibrated approx
  return ph;
}

float readTDS() {
  int raw = analogRead(TDS_PIN);
  float voltage = raw * (5.0 / 1023.0);
  float tds = voltage * 500; // Simplified calibration
  return tds;
}

float readWaterLevel() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH);
  float distanceCM = duration * 0.034 / 2;
  return distanceCM;
}
