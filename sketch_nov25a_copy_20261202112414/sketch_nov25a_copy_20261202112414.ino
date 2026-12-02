
// =================================
// AUTOMATIC WATER LEVEL CONTROLLER
// ESP32 + HC-SR04 + LED + BUZZER + PUMP
// =================================

// กำหนดขาอุปกรณ์
#define TRIG_PIN 25
#define ECHO_PIN 26

#define LED_PIN 23
#define BUZZER_PIN 27
#define PUMP_PIN 32

// กำหนดระยะระดับน้ำ (เซนติเมตร)
#define WATER_HIGH 5
#define WATER_LOW 10

// สถานะปั๊มน้ำ
bool pumpState = false;

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);

  // เริ่มต้นให้ทุกอุปกรณ์ปิด
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(PUMP_PIN, LOW);

  Serial.println("================================");
  Serial.println(" WATER LEVEL SYSTEM STARTED");
  Serial.println("================================");
}

void loop() {

  // ขั้นที่ 1 ส่งคลื่นเสียง
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // ขั้นที่ 2 รับคลื่นเสียงสะท้อน
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // ขั้นที่ 3 ตรวจสอบเซนเซอร์
  if (duration == 0) {

    pumpState = false;

    digitalWrite(PUMP_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    Serial.println("SENSOR ERROR!");
    delay(500);
    return;
  }

  // ขั้นที่ 4 คำนวณระยะทาง
  float distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // ขั้นที่ 5 ตรวจสอบระดับน้ำ
  if (distance <= WATER_HIGH) {
    pumpState = true;
  }

  else if (distance >= WATER_LOW) {
    pumpState = false;
  }

  // ขั้นที่ 6 สั่งงานอุปกรณ์
  digitalWrite(PUMP_PIN, pumpState ? HIGH : LOW);
  digitalWrite(LED_PIN, pumpState ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, pumpState ? HIGH : LOW);

  // ขั้นที่ 7 แสดงสถานะ
  if (pumpState == true) {

    Serial.println("WATER LEVEL: HIGH");
    Serial.println("PUMP: ON");
    Serial.println("LED: ON");
    Serial.println("BUZZER: ON");

  } else {

    Serial.println("WATER LEVEL: NORMAL");
    Serial.println("PUMP: OFF");
    Serial.println("LED: OFF");
    Serial.println("BUZZER: OFF");

  }

  Serial.println("------------------------------");

  delay(500);
}

