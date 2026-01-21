#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// --- KONFIGURASI HARDWARE ---
LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo myServo;

// Pin Definitions
const int pinIRLuar = 2;
const int pinIRDalam = 3;
const int trigPin = 4;   // Pastikan di Pin 4
const int echoPin = 5;   // Pastikan di Pin 5
const int pinServo = 6;  
const int pinLED = 13;

// Variabel People Counter
int jumlahOrang = 0;
int urutanPintu = 0; 
unsigned long timerPintu = 0;

// Variabel Ultrasonic & Logika Kran
long jarak = 0;
String statusKran = "Kran Tertutup"; // Teks untuk LCD baris bawah

// Timer Global (Multitasking)
unsigned long currentMillis = 0;
unsigned long prevUltrasonicMillis = 0;
unsigned long prevLCDMillis = 0;

void setup() {
  Serial.begin(9600);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("System Ready...");

  myServo.attach(pinServo);
  myServo.write(0); // Posisi awal menutup (0 derajat)

  pinMode(pinIRLuar, INPUT);
  pinMode(pinIRDalam, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(pinLED, OUTPUT);
  
  delay(1000);
  lcd.clear();
}

void loop() {
  currentMillis = millis();

  // ==========================================
  // 1. LOGIKA IR SENSOR (PEOPLE COUNTER)
  // ==========================================
  int bacaLuar = digitalRead(pinIRLuar);
  int bacaDalam = digitalRead(pinIRDalam);

  // Orang Masuk
  if (bacaLuar == LOW && urutanPintu == 0) {
    urutanPintu = 1;
    timerPintu = currentMillis;
  }
  if (bacaDalam == LOW && urutanPintu == 1) {
    jumlahOrang++;
    urutanPintu = 0;
    delay(200); 
  }

  // Orang Keluar
  if (bacaDalam == LOW && urutanPintu == 0) {
    urutanPintu = 2;
    timerPintu = currentMillis;
  }
  if (bacaLuar == LOW && urutanPintu == 2) {
    if (jumlahOrang > 0) jumlahOrang--;
    urutanPintu = 0;
    delay(200);
  }

  // Reset timeout pintu
  if (urutanPintu != 0 && (currentMillis - timerPintu >= 2000)) {
    urutanPintu = 0;
  }

  // Indikator LED (Nyala jika ada orang di dalam)
  digitalWrite(pinLED, (jumlahOrang > 0) ? HIGH : LOW);
  Serial.print("Jumlah Orang: ");
  Serial.println(jumlahOrang);

  // ==========================================
  // 2. BACA ULTRASONIC (TIAP 100ms)
  // ==========================================
  if (currentMillis - prevUltrasonicMillis >= 100) {
    prevUltrasonicMillis = currentMillis;
    
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    // Timeout 15ms (Cukup untuk jarak dekat, mencegah hang)
    long duration = pulseIn(echoPin, HIGH, 15000); 
    
  
      jarak = duration * 0.034 / 2;
    

    // --- LOGIKA KRAN OTOMATIS ---
    if (jarak > 0 && jarak < 10) {
      myServo.write(90); // Servo NAIK (Posisi 90 derajat)
      statusKran = "Kran Terbuka   "; // Spasi untuk menghapus sisa huruf
    } else {
      myServo.write(0);  // Servo TURUN (Posisi 0 derajat)
      statusKran = "Kran Tertutup  ";
    }
  }

  Serial.print("Ultrasonik: ");
  Serial.println(jarak);

  // ==========================================
  // 3. UPDATE LCD (TIAP 500ms)
  // ==========================================
  if (currentMillis - prevLCDMillis >= 500) {
    prevLCDMillis = currentMillis;
    
    // Baris Atas: Jumlah Orang
    lcd.setCursor(0, 0);
    lcd.print("Jumlah Orang: ");
    lcd.print(jumlahOrang);

    // Baris Bawah: Status Kran (Terbuka/Tertutup)
    lcd.setCursor(0, 1);
    lcd.print(statusKran);
  }
}