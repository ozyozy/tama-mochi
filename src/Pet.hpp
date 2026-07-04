#pragma once
#include <Arduino.h>

// Yaşam Evreleri
enum LifeStage {
    EGG,
    BABY,      // 3 kg sabit
    TODDLER,   // 6+ kg
    TEEN,      // 10-15+ kg
    ADULT,     // 30+ kg (Lagotto standartlarına uyarlanacak)
    GONE
};

class Pet {
public:
    // Temel İstatistikler
    LifeStage stage;
    int hunger;          // 0 - 4 Kalp
    int happiness;       // 0 - 4 Kalp
    int weight;          // Kilo
    int discipline;      // %0 - %100
    
    // Gizli İstatistikler ve Durumlar
    int care_mistakes;
    int poop_count;
    bool is_sick;
    bool is_sleeping;

    int age_days;        // Petin sanal gün cinsinden yaşı
    bool light_on;       // Işık açık mı kapalı mı?
    int adult_type;      // 1: Kötü, 2: Ortalama, 3: En İyi Adult

    // Kurucu Metot (Oyun Başlangıcı / Yumurta Hali)
    Pet() {
        stage = EGG;
        hunger = 4;
        happiness = 4;
        weight = 0; 
        discipline = 0;
        care_mistakes = 0;
        poop_count = 0;
        is_sick = false;
        is_sleeping = false;
    }

    // Yemek Yedirme (Meal)
    void feedMeal() {
        if (stage == EGG || stage == GONE || is_sleeping || is_sick) return;
        
        if (hunger < 4) hunger++;
        
        // Bebek evresinde kilo alınmaz, diğerlerinde 1kg artar
        if (stage != BABY) {
            weight += 1;
        }
    }

    // Atıştırmalık Verme (Snack)
    void feedSnack() {
        if (stage == EGG || stage == GONE || is_sleeping || is_sick) return;
        
        if (happiness < 4) happiness++;
        
        if (stage != BABY) {
            weight += 2;
        }
        // Not: Çok hızlı snack yeme durumunda is_sick = true yapma mantığını 
        // ana döngüye veya TimeManager'a ekleyeceğiz.
    }

    // Tuvalet Temizliği
    void clean() {
        if (stage == EGG || stage == GONE) return;
        poop_count = 0;
    }

    // İlaç Verme (İyileştirme)
    void heal() {
        if (is_sick) {
            is_sick = false;
        }
    }

    // Oyun Oynama (Minigame Kazanıldığında Çağrılacak)
    void playSuccess() {
        if (stage == EGG || stage == GONE || is_sleeping || is_sick) return;
        
        if (happiness < 4) happiness++;
        
        // Egzersiz zayıflatır (Minimum kilolar evreye göre ana döngüde korunacak)
        if (stage != BABY) {
            weight -= 1; 
        }
    }

    // Disiplin Etme
    void disciplinePet(bool isJustified) {
        if (stage == EGG || stage == GONE || is_sleeping || is_sick) return;
        
        if (isJustified) {
            // Gerçekten şımarıklık yapıyorsa
            discipline += 25;
            if (discipline > 100) discipline = 100;
        } else {
            // Haksız yere kızılırsa mutsuz olur
            if (happiness > 0) happiness--;
        }
    }

    // Şımarıklık Kontrolü (Disiplinin haklı olup olmadığını anlama)
    bool isDemandingUnnecessarily() {
        // Tamamen tok, mutlu, sağlıklı ve tuvaleti yokken ilgi istiyorsa şımarıyordur.
        return (hunger == 4 && happiness == 4 && !is_sick && poop_count == 0);
    }
};