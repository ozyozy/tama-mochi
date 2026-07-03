#include <Arduino.h>
#include "Config.hpp"
#include "Pet.hpp"
#include "StorageManager.hpp"
#include "DisplayManager.hpp"

// Servis ve Modülleri Başlat (Dependency Injection benzeri)
Pet myPet;
StorageManager storage;
DisplayManager display;

enum SystemState {
    AWAKE,
    PREPARE_SLEEP
};

SystemState currentState = AWAKE;
uint32_t lastInteractionTime = 0;

void setup() {
    Serial.begin(115200);

    // 1. Pin Ayarları
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_MID, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);

    // 2. Ekranı Başlat
    display.begin();

    // 3. Hafızadan Verileri Yükle
    storage.loadState(myPet);

    // 4. Çevrimdışı Geçen Zamanı Hesapla (Temsili)
    // Not: Gerçek projede RTC (Real Time Clock) sayacı kullanılmalıdır.
    uint32_t currentTime = millis() / 1000; 
    uint32_t offlineSeconds = currentTime - storage.lastSavedTime;
    
    myPet.applyTimePenalty(offlineSeconds); // Değerleri düşür ve Emotion'ı güncelle
    display.renderPet(myPet);               // Duruma göre ekrana çiz

    // 5. Uyandırma Pinini Tanımla (Orta Buton - Pin 33)
    esp_sleep_enable_ext0_wakeup((gpio_num_t)BTN_MID, 0); 
    
    lastInteractionTime = millis();
}

void loop() {
    switch (currentState) {
        case AWAKE:
            // Orta butona basılırsa sevme aksiyonu (Temsili)
            if (digitalRead(BTN_MID) == LOW) {
                myPet.happiness += 10;
                if (myPet.happiness > 100) myPet.happiness = 100;
                
                myPet.evaluateEmotion();
                display.renderPet(myPet);
                
                lastInteractionTime = millis(); // Zamanlayıcıyı sıfırla
                delay(300); // Debounce
            }

            // Hareketsizlik kontrolü
            if (millis() - lastInteractionTime > SLEEP_TIMEOUT) {
                currentState = PREPARE_SLEEP;
            }
            break;

        case PREPARE_SLEEP:
            Serial.println("Cihaz uyutuluyor...");
            
            // 1. O anki durumu kalıcı hafızaya KAYDET
            uint32_t timeToSave = millis() / 1000;
            storage.saveState(myPet, timeToSave);

            // 2. Ekranı Kapat
            display.turnOff();

            // 3. Çipi Uyut
            esp_deep_sleep_start();
            break;
    }
}