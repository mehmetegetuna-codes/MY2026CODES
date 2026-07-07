/*
 * PIR Hareket Sensörlü Çift LED Projesi
 * Kart: Arduino UNO R4 WiFi
 * 
 * Bağlantılar:
 * - PIR OUT    -> Dijital 2
 * - Yeşil LED  -> Dijital 3 (220 Ohm direnç ile)
 * - Kırmızı LED-> Dijital 4 (220 Ohm direnç ile)
 */

// --- 1. PIN TANIMLAMALARI ---
const int pirPin = 2;       // PIR hareket sensörünün sinyal çıkışı
const int yesilLed = 3;     // Hareket yokken yanacak LED
const int kirmiziLed = 4;   // Hareket algılandığında yanacak LED

// --- 2. DEĞİŞKENLER ---
int sensorDurumu = 0;       // Sensörden okunan anlık dijital değer (HIGH/LOW)

void setup() {
  // --- 3. GİRİŞ / ÇIKIŞ AYARLARI ---
  pinMode(pirPin, INPUT);       // PIR sensöründen veri okuyacağımız için GİRİŞ
  pinMode(yesilLed, OUTPUT);     // LED'lere akım göndereceğimiz için ÇIKIŞ
  pinMode(kirmiziLed, OUTPUT);   // LED'lere akım göndereceğimiz için ÇIKIŞ
  
  // --- 4. SERİ MONİTÖR BAŞLATMA ---
  Serial.begin(9600);           // Bilgisayardan izlemek için haberleşme hızı
  
  // --- 5. KALİBRASYON SÜRESİ ---
  // PIR sensörleri ilk güç aldığında ortamdaki kızılötesi ışınları haritalandırır.
  // Bu süreçte hatalı sinyal vermemesi için sistemi 8 saniye bekletiyoruz.
  Serial.println("=========================================");
  Serial.println("🤖 SISTEM BASLATILDI...");
  Serial.println("📡 PIR Sensoru kalibre ediliyor, lutfen bekleyin...");
  Serial.println("=========================================");
  
  // Kalibrasyon sırasında LED'leri test amaçlı kısa süreli yakıp söndürelim
  digitalWrite(yesilLed, HIGH);
  digitalWrite(kirmiziLed, HIGH);
  delay(1000);
  digitalWrite(yesilLed, LOW);
  digitalWrite(kirmiziLed, LOW);
  
  // Kalan kalibrasyon süresi
  delay(7000); 
  
  Serial.println("✅ Sistem aktif! Hareket takibi basladi...");
  Serial.println("-----------------------------------------");
}

void loop() {
  // --- 6. SENSÖR OKUMA ---
  sensorDurumu = digitalRead(pirPin); // Sensör durumunu oku (1 veya 0)
  
  // --- 7. MANTIKSAL KONTROL VE EYLEM ---
  if (sensorDurumu == HIGH) { 
    // Eğer sensör 1 (HIGH) sinyali gönderiyorsa: HAREKET VAR!
    digitalWrite(kirmiziLed, HIGH); // Kırmızı LED'e enerji ver (YAK)
    digitalWrite(yesilLed, LOW);    // Yeşil LED'in enerjisini kes (SÖNDÜR)
    
    Serial.println("🚨 [UYARI] Hareket algilandi! Kirmizi LED aktif.");
  } 
  else { 
    // Eğer sensör 0 (LOW) sinyali gönderiyorsa: ORTAM SAKİN!
    digitalWrite(kirmiziLed, LOW);  // Kırmızı LED'i söndür
    digitalWrite(yesilLed, HIGH);   // Yeşil LED'i yak
    
    Serial.println("🟢 [GÜVENLİ] Ortam sakin. Yesil LED aktif.");
  }
  
  // --- 8. KARARLILIK GECİKMESİ ---
  // R4 WiFi çok hızlı bir işlemciye sahip olduğu için döngüyü milisaniyelik 
  // hızlarla döndürüp şişirmemek adına 150 milisaniye dinlendiriyoruz.
  delay(150); 
}
