
#define TRIG_PIN 25
#define ECHO_PIN 26
#define LED_PIN 23
#define BUZZER_PIN 27

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {

  // ส่งสัญญาณจากเซนเซอร์
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // อ่านค่าระยะทาง
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  float distance = duration * 0.0343 / 2;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // ตรวจจับวัตถุในระยะ 10 cm
  if (duration > 0 && distance <= 10) {

    // LED ติดค้าง
    digitalWrite(LED_PIN, HIGH);

    // Active Buzzer ดังเป็นจังหวะ
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1);
    digitalWrite(BUZZER_PIN, LOW);
    delay(1);
  } else {

    // ไม่พบวัตถุ
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(50);
}
