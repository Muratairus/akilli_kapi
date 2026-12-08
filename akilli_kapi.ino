
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// RFID
#define RFID_SS 10
#define RFID_RST A0

MFRC522 rfid(RFID_SS, RFID_RST);

// Servo
Servo kapiServo;
#define SERVO_PIN 9

// LED pinleri
#define YESIL_LED A1
#define KIRMIZI_LED A2

// Keypad
const byte SATIR = 4;
const byte SUTUN = 3;
unsigned long sonTusZamani = 0;
bool sonKarakterGizli = true;
const int beklemeSuresi = 500; 


char tuslar[SATIR][SUTUN] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};

byte satirPinleri[4] = {2, 3, 4, 5};
byte sutunPinleri[3] = {6, 7, 8};

Keypad keypad = Keypad(
  makeKeymap(tuslar),
  satirPinleri,
  sutunPinleri,
  SATIR,
  SUTUN
);

// Sifre ayarlari
String dogruSifre = "1454";
String girilenSifre = "";

// RFID kart UID
// BURAYA KENDI KARTININ UID NUMARASINI YAZ
String yetkiliKart = "8A 18 5A 83";

// Servo acilma ve kilitlenme acilari
int kilitliAci = 178;
int acikAci = 90;

// LCD ana ekran
void ekraniYenile() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sifre Giriniz:");
  lcd.setCursor(0, 1);

  int uzunluk = girilenSifre.length();

  for (int i = 0; i < uzunluk; i++) {
    // Eğer son karakterse ve henüz gizlenme süresi dolmadıysa sayıyı göster
    if (i == uzunluk - 1 && !sonKarakterGizli) {
      lcd.print(girilenSifre[i]);
    } else {
      lcd.print("*");
    }
  }
}


// LED kapatma
void ledleriKapat() {
  digitalWrite(YESIL_LED, LOW);
  digitalWrite(KIRMIZI_LED, LOW);
}

// Kapıyı açma
void kapiyiAc() {

  ledleriKapat();

  digitalWrite(YESIL_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Hosgeldin Murat!");

  lcd.setCursor(0, 1);
  lcd.print("Kapi Aciliyor");

  kapiServo.write(acikAci);

  delay(3000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Kapi Kapaniyor...");

kapiServo.write(kilitliAci);

  delay(2000);

  digitalWrite(YESIL_LED, LOW);

  ekraniYenile();
}

// Yanlis giris
void hataliGiris() {

  ledleriKapat();

  digitalWrite(KIRMIZI_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HATALI GIRIS!");

  lcd.setCursor(0, 1);
  lcd.print("ERISIM REDDEDILDI");

  delay(2000);

  digitalWrite(KIRMIZI_LED, LOW);

  girilenSifre = "";

  ekraniYenile();
}

// RFID kart UID bilgisini oku
String kartUID() {

  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      uid += " ";
    }
  }

  uid.toUpperCase();

  return uid;
}

// RFID kontrolu
void rfidKontrol() {

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  String okunanKart = kartUID();

  Serial.print("Okunan Kart UID: ");
  Serial.println(okunanKart);

  if (okunanKart == yetkiliKart) {

    Serial.println("Hosgeldin Murat!");

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    kapiyiAc();
  }

  else {

    Serial.println("TANIMSIZ KART!");

    rfid.PICC_HaltA();
    rfid.PCD_StopCrypto1();

    hataliGiris();
  }
}


// Sifre kontrolu
void sifreKontrol() {

  if (girilenSifre == dogruSifre) {

    Serial.println("SIFRE DOGRU");

    girilenSifre = "";

    kapiyiAc();
  }

  else {

    Serial.println("SIFRE YANLIS");

    hataliGiris();
  }
}

void setup() {

  Serial.begin(9600);

  // LCD
  lcd.init();
  lcd.backlight();

  // LED
  pinMode(YESIL_LED, OUTPUT);
  pinMode(KIRMIZI_LED, OUTPUT);

  ledleriKapat();

  // Servo
  kapiServo.attach(SERVO_PIN);
  kapiServo.write(kilitliAci);

  // RFID
  SPI.begin();
  rfid.PCD_Init();

  lcd.setCursor(0, 0);
  lcd.print("Murat E. ");
  lcd.setCursor(0, 1);
  lcd.print("TRAKYA UNI");

  delay(3000);

  lcd.clear();
  lcd.print("RFID VEYA SIFRE");
  lcd.setCursor(0, 1);
  lcd.print("ILE GIRIS YAPIN");

  delay(3000);

  ekraniYenile();

  Serial.println("AKILLI KAPI SISTEMI MURAT EFE CETİN");
  Serial.println("RFID kartinizi okutun.");
}

void loop() {

  // RFID kontrol
  rfidKontrol();

  // Keypad kontrol
  char tus = keypad.getKey();


  if (tus) {

    if (tus >= '0' && tus <= '9') {
      girilenSifre += tus;
      sonTusZamani = millis();   
      sonKarakterGizli = false;  
      ekraniYenile();
    }

       // * = sifreyi sil
    else if (tus == '*') {

      girilenSifre = "";

      ekraniYenile();
    }

    // # = sifreyi kontrol et
    else if (tus == '#') {

      if (girilenSifre.length() == 4) {

        sifreKontrol();
      }

      else {

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("4 HANE GIRINIZ");

        delay(1500);

        ekraniYenile();
      }
    }
  }

  if (!sonKarakterGizli && (millis() - sonTusZamani >= beklemeSuresi)) {
    sonKarakterGizli = true;
    ekraniYenile();
  }
}






