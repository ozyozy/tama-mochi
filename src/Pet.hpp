#pragma once
#include <Arduino.h>

// Hayvanın duygu durumları
enum EmotionState {
    HAPPY,
    SAD,
    SICK,
    SLEEPING
};

class Pet {
public:
    int hunger;
    int happiness;
    EmotionState emotion;

    Pet() {
        hunger = 100;
        happiness = 100;
        emotion = HAPPY;
    }

    // Parametrelerdeki değişime göre köpeğin ruh halini günceller
    void evaluateEmotion() {
        if (hunger <= 0 || happiness <= 0) {
            emotion = SICK;
        } else if (hunger < 40 || happiness < 40) {
            emotion = SAD;
        } else {
            emotion = HAPPY;
        }
    }

    // Çevrimdışı geçen zamana göre ihtiyaçları azaltan metot
    void applyTimePenalty(uint32_t secondsPassed) {
        // Örnek: Her 1 saatte (3600 saniye) açlık 5 puan düşsün
        int penalty = (secondsPassed / 3600) * 5; 
        hunger -= penalty;
        if (hunger < 0) hunger = 0;
        
        evaluateEmotion();
    }
};