#pragma once
#include <Arduino.h>
#include "Pet.hpp"

class TimeManager {
private:
    unsigned long stageStartTime;
    unsigned long lastHungerDrop;
    unsigned long lastHappinessDrop;
    unsigned long lastRandomPoopCheck;

    // Bebeklik evresi senaryo bayrakları
    bool babyPoop1Done;
    bool babySickDone;
    bool babySleepDone;
    bool babyWakePoopDone;

    // Kontrol noktası (Checkpoint) takibi
    int poopsSinceLastCheckpoint;

    int timeMultiplier = 1; 

    unsigned long minutesToMs(int mins) {
        return (unsigned long)mins * 60000 / timeMultiplier;
    }

    unsigned long hoursToMs(int hours) {
        return (unsigned long)hours * 3600000 / timeMultiplier;
    }

public:
    TimeManager() {
        stageStartTime = millis();
        lastHungerDrop = millis();
        lastHappinessDrop = millis();
        lastRandomPoopCheck = millis();
        
        babyPoop1Done = false;
        babySickDone = false;
        babySleepDone = false;
        babyWakePoopDone = false;
        
        poopsSinceLastCheckpoint = 0;

        // ESP32'nin rastgele sayı üretecinin her açılışta farklı çalışması için
        // analog pinin anlık gürültüsünü (noise) tohum (seed) olarak kullanıyoruz.
        randomSeed(analogRead(0)); 
    }

    void update(Pet& pet) {
        unsigned long currentTime = millis();
        unsigned long timeInStage = currentTime - stageStartTime;

        // --- 1. YUMURTA EVRESİ ---
        if (pet.stage == EGG) {
            if (timeInStage >= minutesToMs(5)) {
                pet.stage = BABY;
                pet.weight = 3; 
                
                stageStartTime = currentTime;
                lastHungerDrop = currentTime;
                lastHappinessDrop = currentTime;
                lastRandomPoopCheck = currentTime;
                poopsSinceLastCheckpoint = 0;
            }
        }
        
        // --- 2. BEBEK EVRESİ (65 Dakika) ---
        else if (pet.stage == BABY) {
            
            // Dinamik Düşüşler
            if (currentTime - lastHungerDrop >= minutesToMs(3)) {
                if (pet.hunger > 0) pet.hunger--;
                lastHungerDrop = currentTime;
            }
            
            if (currentTime - lastHappinessDrop >= minutesToMs(4)) {
                if (pet.happiness > 0) pet.happiness--;
                lastHappinessDrop = currentTime;
            }

            // Rastgele Kaka Kontrolü (Uyku hariç, her 5 dakikada bir %40 ihtimal)
            if (!pet.is_sleeping && (currentTime - lastRandomPoopCheck >= minutesToMs(5))) {
                if (random(0, 100) < 40) { 
                    pet.poop_count++;
                    poopsSinceLastCheckpoint++;
                }
                lastRandomPoopCheck = currentTime;
            }

            // Senaryo 1: 15. Dakika (Kontrol Noktası 1)
            if (timeInStage >= minutesToMs(15) && !babyPoop1Done) {
                // Eğer son 15 dakikada HİÇ kaka yapmadıysa garanti olarak yap
                if (poopsSinceLastCheckpoint == 0) {
                    pet.poop_count++;
                }
                poopsSinceLastCheckpoint = 0; // Sayacı sıfırla
                babyPoop1Done = true;
            }

            // Senaryo 2: 33. Dakika (Garanti Hastalık - Sadece 1 Kez)
            if (timeInStage >= minutesToMs(33) && !babySickDone) {
                pet.is_sick = true;
                babySickDone = true;
            }

            // Senaryo 3: 40. Dakika (Uykuya Dalma)
            if (timeInStage >= minutesToMs(40) && !babySleepDone) {
                pet.is_sleeping = true;
                babySleepDone = true;
            }

            // Senaryo 4: 45. Dakika (Uyanma ve Kontrol Noktası 2)
            if (timeInStage >= minutesToMs(45) && !babyWakePoopDone) {
                pet.is_sleeping = false;
                
                // Uykudan uyandığında eğer önceki süreçte yeterli kaka yapmadıysa tetikle
                if (poopsSinceLastCheckpoint == 0) {
                    pet.poop_count++;
                }
                poopsSinceLastCheckpoint = 0; // Sayacı sıfırla
                babyWakePoopDone = true;
            }

            // Evrimleşme (Toddler Evresine Geçiş)
            if (timeInStage >= minutesToMs(65)) {
                pet.stage = TODDLER;
                pet.weight = 6; 
                stageStartTime = currentTime;
            }
        }
    }
};