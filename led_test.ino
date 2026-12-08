//YESIL KIRMIZI LED TEST KODUDUR
#define YESIL_LED A1
#define KIRMIZI_LED A2

void setup() {
  pinMode(YESIL_LED, OUTPUT);
  pinMode(KIRMIZI_LED, OUTPUT);
}

void loop() {

  // Yesil LED
  digitalWrite(YESIL_LED, HIGH);
  digitalWrite(KIRMIZI_LED, LOW);
  delay(2000);

  // Kirmizi LED
  digitalWrite(YESIL_LED, LOW);
  digitalWrite(KIRMIZI_LED, HIGH);
  delay(2000);

  // Ikisini de kapat
  digitalWrite(YESIL_LED, LOW);
  digitalWrite(KIRMIZI_LED, LOW);
  delay(1000);
}
