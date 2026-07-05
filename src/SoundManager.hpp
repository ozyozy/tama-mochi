#pragma once
#include <Arduino.h>

class SoundManager {
private:
    int buzzerPin;

public:
    SoundManager(int pin) {
        buzzerPin = pin;
        pinMode(buzzerPin, OUTPUT);
    }

    // Menüde gezinme sesi (Kısa ve ince)
    void playClick() { 
        tone(buzzerPin, 1047, 50); // C6 notası
    }

    // Seçim yapma sesi
    void playAction() { 
        tone(buzzerPin, 1319, 100); // E6 notası
    }

    // Başarı / Mutluluk sesi (Mini oyun kazanma veya yemek yeme)
    void playSuccess() {
        tone(buzzerPin, 1047, 100); delay(100);
        tone(buzzerPin, 1319, 100); delay(100);
        tone(buzzerPin, 1568, 200); // G6
    }

    // Hata / Ceza sesi (Disiplin cezası veya oyun kaybetme)
    void playError() {
        tone(buzzerPin, 330, 200); delay(200); // E4
        tone(buzzerPin, 262, 300); // C4
    }

    // Uyarı sesi (Hastalık, Kaka veya İlgi isteme)
    void playAlert() {
        tone(buzzerPin, 2093, 200); delay(200);
        tone(buzzerPin, 2093, 200);
    }
};