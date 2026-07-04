#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h> // ST7789 için donanım hızlandırmalı grafik kütüphanesi
#include "Pet.hpp"

class DisplayManager {
private:
    TFT_eSPI tft = TFT_eSPI();
    
    // Menü İndeksleri (0-7 arası)
    // 0: Ölçü, 1: Yemek, 2: Işık, 3: Oyun
    // 4: Temizlik, 5: İlaç, 6: Disiplin, 7: İlgi
    int currentMenuIndex = 0;
    bool isMenuOpen = false;

    // Renk Paleti (Geçici retro renkler)
    const uint16_t COLOR_BG = TFT_WHITE;
    const uint16_t COLOR_UI = TFT_BLACK;
    const uint16_t COLOR_HIGHLIGHT = TFT_RED;
    const uint16_t COLOR_PET = TFT_BROWN;

public:
    DisplayManager() {}

    void begin() {
        tft.init();
        tft.setRotation(1); // Ekran yönünü ayarla (kasa tasarımına göre 0-3 arası değişebilir)
        tft.fillScreen(COLOR_BG);
        tft.setTextColor(COLOR_UI, COLOR_BG);
        tft.setTextSize(2);
    }

    // Menüde gezinme
    void nextMenu() {
        currentMenuIndex++;
        if (currentMenuIndex > 7) currentMenuIndex = 0;
        drawScreen(nullptr); // Şimdilik pet referansı olmadan sadece UI çizmek için
    }

    void selectMenu() {
        isMenuOpen = !isMenuOpen; // Menüyü aç/kapat
        // Menü aksiyonları main.cpp içinden yönetilecek
    }

    int getCurrentMenu() {
        return currentMenuIndex;
    }

    bool getMenuState() {
        return isMenuOpen;
    }

    // Ana Çizim Fonksiyonu
    void drawScreen(Pet* pet) {
        tft.fillScreen(COLOR_BG); // Ekranı temizle
        
        drawIcons();
        
        if (pet != nullptr) {
            drawPetStatus(pet);
        }
    }

    TFT_eSPI* getTFT() {
        return &tft;
    }

private:
    void drawIcons() {
        // Üst 4 İkon (0, 1, 2, 3)
        for (int i = 0; i < 4; i++) {
            int x = 10 + (i * 60);
            int y = 10;
            if (currentMenuIndex == i && !isMenuOpen) {
                tft.drawRect(x, y, 40, 40, COLOR_HIGHLIGHT); // Seçili olanı vurgula
            } else {
                tft.drawRect(x, y, 40, 40, COLOR_UI);
            }
            // Geçici ikon numaraları
            tft.setCursor(x + 15, y + 15);
            tft.print(i + 1);
        }

        // Alt 4 İkon (4, 5, 6, 7)
        for (int i = 4; i < 8; i++) {
            int x = 10 + ((i - 4) * 60);
            int y = 190; // Ekranın alt kısmı
            if (currentMenuIndex == i && !isMenuOpen) {
                tft.drawRect(x, y, 40, 40, COLOR_HIGHLIGHT);
            } else {
                tft.drawRect(x, y, 40, 40, COLOR_UI);
            }
            tft.setCursor(x + 15, y + 15);
            tft.print(i + 1);
        }
    }

    void drawPetStatus(Pet* pet) {
        // Ekranın tam ortası
        int centerX = 120;
        int centerY = 120;

        if (pet->stage == EGG) {
            tft.fillEllipse(centerX, centerY, 30, 40, COLOR_PET); // Yumurta çizimi
        } else if (pet->stage == GONE) {
            tft.setCursor(60, 110);
            tft.print("GAME OVER");
        } else {
            // Evreye göre büyüyen geçici bir kare (Köpek temsili)
            int size = 20 + (pet->weight * 2);
            if (size > 100) size = 100; // Ekrana sığması için sınır
            
            tft.fillRect(centerX - (size/2), centerY - (size/2), size, size, COLOR_PET);

            // Hastalık kontrolü
            if (pet->is_sick) {
                tft.fillCircle(centerX + (size/2) + 10, centerY - (size/2) - 10, 10, TFT_RED); // Kafatası temsili
            }

            // Kaka kontrolü
            if (pet->poop_count > 0) {
                for (int p = 0; p < pet->poop_count; p++) {
                    tft.fillTriangle(
                        30 + (p * 20), 160, 
                        20 + (p * 20), 180, 
                        40 + (p * 20), 180, TFT_MAROON);
                }
            }
        }
    }
};