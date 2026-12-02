#define RAIN_PIN 34
#define TRIG_PIN 5
#define ECHO_PIN 18

// กำหนดความสูงจากเซนเซอร์ถึงก้นภาชนะ (cm)
const float TANK_HEIGHT = 100.0;

int rainValue;
float distance;
float waterLevel;

void setup() {
Serial.begin(115200);

pinMode(RAIN_PIN, INPUT);
pinMode(TRIG_PIN, OUTPUT);
pinMode(ECHO_PIN, INPUT);

digitalWrite(TRIG_PIN, LOW);

Serial.println("ESP32 Rain & Water Level Monitor");
}

float readDistance() {

digitalWrite(TRIG_PIN, LOW);
delayMicroseconds(2);

digitalWrite(TRIG_PIN, HIGH);
delayMicroseconds(10);
digitalWrite(TRIG_PIN, LOW);

long duration = pulseIn(ECHO_PIN, HIGH, 30000);

if (duration == 0) {
return -1;
}

float cm = duration * 0.0343 / 2;

return cm;
}

void loop() {

// อ่านค่าฝน
rainValue = analogRead(RAIN_PIN);

// อ่านระดับน้ำ
distance = readDistance();

Serial.println("----------------------");

// ตรวจจับฝน
Serial.print("Rain Sensor: ");
Serial.println(rainValue);

if (rainValue < 2000) {
Serial.println("สถานะฝน: มีฝน");
} else {
Serial.println("สถานะฝน: ไม่มีฝน");
}

// คำนวณระดับน้ำ
if (distance >= 0 && distance <= TANK_HEIGHT) {

waterLevel = TANK_HEIGHT - distance;

Serial.print("ระยะผิวน้ำ: ");
Serial.print(distance);
Serial.println(" cm");

Serial.print("ระดับน้ำ: ");
Serial.print(waterLevel);
Serial.println(" cm");

if (waterLevel >= 80) {
Serial.println("WARNING: ระดับน้ำสูง!");
}
else if (waterLevel >= 50) {
Serial.println("สถานะน้ำ: ระดับปานกลาง");
}
else {
Serial.println("สถานะน้ำ: ปกติ");
}

} else {
Serial.println("ไม่สามารถอ่านค่าระดับน้ำได้");
}

delay(2000);
}
