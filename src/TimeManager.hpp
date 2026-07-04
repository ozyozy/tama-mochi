#pragma once
#include <Arduino.h>
#include "Pet.hpp"

class TimeManager {
private:
    // Zaman Takip Sayaçları
    unsigned long stageStartTime;
    unsigned long lastHungerDrop;
    unsigned long lastHappinessDrop;
    unsigned long lastRandomPoopCheck;
    unsigned long lastVirtualMinuteTick;
    unsigned long lastCareMistakeCheck;

    // Sanal Saat Değişkenleri
    int virtualMinute;
    int virtualHour;
    int virtualDay;

    // Evre Süreleri Takibi (Sanal Gün Cinsinden)
    int toddlerDaysCounter;
    int teenDaysCounter;
    int adultDaysCounter;
    int maxAdultLifeSpan;

    // Bebeklik Evresi Senaryo Bayrakları
    bool babyPoop1Done;
    bool babySickDone;
    bool babySleepDone;
    bool babyWakePoopDone;
    int poopsSinceLastCheckpoint;

    // Işık Hatası Bayrağı
    bool lightMistakeRecorded;

    // --- TEST VE GELİŞTİRME ÇARPANI ---
    // 1 yaparsan gerçek zamanlı çalışır (Örn: 48 saat bekletir).
    // Test aşamasında 60 yaparsan: 1 gerçek saniye = 1 sanal dakika olur. 
    // Böylece tüm evrimleri dakikalar içinde test edebilirsin.
    int timeMultiplier = 60; 

    // Milisaniye Hesaplayıcılar
    unsigned long minutesToMs(int mins) {
        return (unsigned long)mins * 60000 / timeMultiplier;
    }

public:
    TimeManager() {
        stageStartTime = millis();
        lastHungerDrop = millis();
        lastHappinessDrop = millis();
        lastRandomPoopCheck = millis();
        lastVirtualMinuteTick = millis();
        lastCareMistakeCheck = millis();

        // Bebek yumurtadan 09:00'da uyanarak başlar
        virtualMinute = 0;
        virtualHour = 9;
        virtualDay = 0;

        toddlerDaysCounter = 0;
        teenDaysCounter = 0;
        adultDaysCounter = 0;
        maxAdultLifeSpan = 15; // Dinamik belirlenecek

        babyPoop1Done = false;
        babySickDone = false;
        babySleepDone = false;
        babyWakePoopDone = false;
        poopsSinceLastCheckpoint = 0;
        lightMistakeRecorded = false;

        randomSeed(analogRead(0));
    }

    void update(Pet& pet) {
        unsigned long currentTime = millis();
        
        // --- SANAL SAAT MOTORU ---
        // Her 60 saniyede bir (veya çarpan oranında) sanal saati ilerlet
        if (currentTime - lastVirtualMinuteTick >= (60000 / timeMultiplier)) {
            virtualMinute++;
            lastVirtualMinuteTick = currentTime;

            if (virtualMinute >= 60) {
                virtualMinute = 0;
                virtualHour++;
                
                // Kaka temizlenmediyse hijyen eksikliğinden hastalık riski (%10)
                if (pet.poop_count > 2 && !pet.is_sick && pet.stage != EGG) {
                    if (random(0, 100) < 10) pet.is_sick = true;
                }
            }
            if (virtualHour >= 24) {
                virtualHour = 0;
                virtualDay++;
                pet.age_days = virtualDay; // Yaş güncelleme
                
                // Günlük evre gün sayaçlarını artır
                if (pet.stage == TODDLER) toddlerDaysCounter++;
                if (pet.stage == TEEN) teenDaysCounter++;
                if (pet.stage == ADULT) adultDaysCounter++;
            }
        }

        // --- GENEL BAKIM HATASI (CARE MISTAKE) KONTROLLERİ ---
        // Her 5 sanal dakikada bir petin durumunu kontrol et
        if (currentTime - lastCareMistakeCheck >= minutesToMs(5)) {
            if (pet.stage != EGG && pet.stage != GONE) {
                // Aç veya mutsuz bırakılırsa hata yaz
                if (pet.hunger == 0 || pet.happiness == 0) {
                    pet.care_mistakes++;
                }
                // Uyurken ışık açık bırakılırsa hata yaz
                if (pet.is_sleeping && pet.light_on && !lightMistakeRecorded) {
                    pet.care_mistakes++;
                    lightMistakeRecorded = true;
                }
            }
            lastCareMistakeCheck = currentTime;
        }

        unsigned long timeInStage = currentTime - stageStartTime;

        // ==========================================
        // EVRE 0: YUMURTA EVRESİ (5 Real/Sanal Dakika)
        // ==========================================
        if (pet.stage == EGG) {
            if (timeInStage >= minutesToMs(5)) {
                pet.stage = BABY;
                pet.weight = 3; // Lagotto Bebek Kilosu
                stageStartTime = currentTime;
                lastHungerDrop = currentTime;
                lastHappinessDrop = currentTime;
            }
            return; 
        }

        // ==========================================
        // EVRE 1: BEBEK EVRESİ (65 Dakika Cehennemi)
        // ==========================================
        if (pet.stage == BABY) {
            // Hızlı Tüketim: 3 dk'da bir açlık, 4 dk'da bir mutluluk gider
            if (currentTime - lastHungerDrop >= minutesToMs(3)) {
                if (pet.hunger > 0) pet.hunger--;
                lastHungerDrop = currentTime;
            }
            if (currentTime - lastHappinessDrop >= minutesToMs(4)) {
                if (pet.happiness > 0) pet.happiness--;
                lastHappinessDrop = currentTime;
            }

            // Rastgele Kaka (%40 ihtimal - her 5 dakikada bir)
            if (!pet.is_sleeping && (currentTime - lastRandomPoopCheck >= minutesToMs(5))) {
                if (random(0, 100) < 40) { pet.poop_count++; poopsSinceLastCheckpoint++; }
                lastRandomPoopCheck = currentTime;
            }

            // Kontrol Noktası 1: 15. Dakika Kakası
            if (timeInStage >= minutesToMs(15) && !babyPoop1Done) {
                if (poopsSinceLastCheckpoint == 0) pet.poop_count++;
                poopsSinceLastCheckpoint = 0;
                babyPoop1Done = true;
            }

            // Senaryo: 33. Dakika Garanti Hastalık
            if (timeInStage >= minutesToMs(33) && !babySickDone) {
                pet.is_sick = true;
                babySickDone = true;
            }

            // Senaryo: 40. Dakika Uyku
            if (timeInStage >= minutesToMs(40) && !babySleepDone) {
                pet.is_sleeping = true;
                babySleepDone = true;
            }

            // Kontrol Noktası 2: 45. Dakika Uyanış + Kaka
            if (timeInStage >= minutesToMs(45) && !babyWakePoopDone) {
                pet.is_sleeping = false;
                lightMistakeRecorded = false; // Işık kontrolünü sıfırla
                if (poopsSinceLastCheckpoint == 0) pet.poop_count++;
                babyWakePoopDone = true;
            }

            // TODDLER EVRİMİ (65. Dakika Sonu)
            if (timeInStage >= minutesToMs(65)) {
                pet.stage = TODDLER;
                pet.weight = 6; // Minimum 6kg sınır başlangıcı
                toddlerDaysCounter = 0;
                stageStartTime = currentTime;
            }
        }

        // ==========================================
        // EVRE 2: TODDLER EVRESİ (48 Sanal Saat / 2 Gün)
        // ==========================================
        else if (pet.stage == TODDLER) {
            // Standart Tüketim: 1 sanal saatte bir (veya çarpanla) değerler düşer
            if (currentTime - lastHungerDrop >= minutesToMs(60)) {
                if (pet.hunger > 0) pet.hunger--;
                lastHungerDrop = currentTime;
            }

            // Uyku Rutini: 20:00'de uyu, 09:00'da uyan
            if (virtualHour >= 20 || virtualHour < 9) {
                pet.is_sleeping = true;
            } else {
                if (pet.is_sleeping) lightMistakeRecorded = false; // Uyanınca sıfırla
                pet.is_sleeping = false;
            }

            // TEEN EVRİMİ (2 sanal gün tamamlandığında)
            if (toddlerDaysCounter >= 2) {
                pet.stage = TEEN;
                pet.weight = 12; // Teen taban kilosu (Lagotto romagnolo standardı)
                teenDaysCounter = 0;
                stageStartTime = currentTime;
            }
        }

        // ==========================================
        // EVRE 3: TEEN EVRESİ (72 Sanal Saat / 3 Gün)
        // ==========================================
        else if (pet.stage == TEEN) {
            // Uyku Rutini: 21:00'de uyu, 09:00'da uyan
            if (virtualHour >= 21 || virtualHour < 9) {
                pet.is_sleeping = true;
            } else {
                if (pet.is_sleeping) lightMistakeRecorded = false;
                pet.is_sleeping = false;
            }

            // ADULT EVRİM DALLANMASI (3 sanal gün bittiğinde)
            if (teenDaysCounter >= 3) {
                pet.stage = ADULT;
                pet.weight = 24; // Yetişkin Lagotto başlangıç kilosu
                adultDaysCounter = 0;
                stageStartTime = currentTime;

                // GDD Kurallarına Göre Karakter Kararı:
                if (pet.discipline <= 50) {
                    // 1. Kötü Adult: Az disiplinli, geç yatar, ömrü kısa
                    pet.adult_type = 1;
                    maxAdultLifeSpan = 15; 
                } 
                else if (pet.discipline >= 75 && pet.discipline < 100) {
                    // 2. Ortalama/İyi Adult: Erken kalkar, uzun yaşar
                    pet.adult_type = 2;
                    maxAdultLifeSpan = 20;
                } 
                else if (pet.discipline == 100 && pet.care_mistakes < 3) {
                    // 3. Mükemmel Adult: Kusursuz disiplin ve bakım, en uzun ömür
                    pet.adult_type = 3;
                    maxAdultLifeSpan = 26;
                } else {
                    pet.adult_type = 2; // Default ortalama koruma
                    maxAdultLifeSpan = 18;
                }
            }
        }

        // ==========================================
        // EVRE 4: ADULT EVRESİ (Yaşlanma ve Veda)
        // ==========================================
        else if (pet.stage == ADULT) {
            // Karakter formuna göre uyku rutinleri
            if (pet.adult_type == 1) {
                // Kötü Adult: 11:00 - 23:00 arası uyanık (23:00'de uyur)
                if (virtualHour >= 23 || virtualHour < 11) pet.is_sleeping = true;
                else { if (pet.is_sleeping) lightMistakeRecorded = false; pet.is_sleeping = false; }
            } else {
                // İyi ve Mükemmel Adult: 09:00 - 22:00 arası uyanık
                if (virtualHour >= 22 || virtualHour < 9) pet.is_sleeping = true;
                else { if (pet.is_sleeping) lightMistakeRecorded = false; pet.is_sleeping = false; }
            }

            // Aşırı kilo/obezite kontrolü (Çok kiloluysa ömrü kısalır)
            if (pet.weight > 40 && maxAdultLifeSpan > 10) {
                maxAdultLifeSpan = 12; // Kilo cezası
            }

            // OYUN SONU: VEDA ETME ZAMANI
            if (adultDaysCounter >= maxAdultLifeSpan) {
                pet.stage = GONE;
                stageStartTime = currentTime;
            }
        }
    }

    // Arayüzde saat bilgisini basabilmek için getter metotları
    int getHour() { return virtualHour; }
    int getMinute() { return virtualMinute; }
    int getDay() { return virtualDay; }
};