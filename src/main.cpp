#include <Arduino.h>
#include <DHT.h>

// ========== CẤU HÌNH DHT11 ==========
#define DHTPIN D2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ========== CẤU HÌNH CẢM BIẾN ĐẤT ==========
const int soilPin = A0;   // Chân analog duy nhất trên ESP8266

void setup() {
    Serial.begin(9600);
    Serial.println("Khoi dong he thong cam bien...");
    dht.begin();
}

void loop() {
    delay(2000);  // DHT11 cần ít nhất 2s giữa 2 lần đọc

    // ===== ĐỌC DHT11 =====
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    // ===== ĐỌC ĐỘ ẨM ĐẤT =====
    int soilRaw = analogRead(soilPin);
    // ESP8266: ADC range 0-1023, ướt = thấp, khô = cao
    int soilPercent = map(soilRaw, 1023, 400, 0, 100);
    soilPercent = constrain(soilPercent, 0, 100);

    // ===== IN KẾT QUẢ =====
    if (isnan(h) || isnan(t)) {
        Serial.println("Loi doc DHT11!");
    } else {
        Serial.print("Nhiet do: "); Serial.print(t); Serial.print(" C  |  ");
        Serial.print("Do am KK: "); Serial.print(h); Serial.print(" %  |  ");
        Serial.print("Do am dat (raw): "); Serial.print(soilRaw); Serial.print("  |  ");
        Serial.print("Do am dat: "); Serial.print(soilPercent); Serial.println(" %");
    }
}