#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Pet.hpp"

class DisplayManager {
private:
    TFT_eSPI tft = TFT_eSPI();
    int currentMenuIndex = 0;
    bool isMenuOpen = false;
    int scaleSubPage = 0; // Ölçü menüsünün 4 sayfası için (0,1,2,3)

    const uint16_t COLOR_BG = TFT_WHITE;
    const uint16_t COLOR_UI = TFT_BLACK;
    const uint16_t COLOR_HIGHLIGHT = TFT_RED;
    const uint16_t COLOR_PET = TFT_BROWN;

    // Basit Kalp Çizim Algoritması
    void drawHeart(int x, int y, bool filled) {
        if(filled) {
            tft.fillCircle(x - 6, y - 6, 6, TFT_RED);
            tft.fillCircle(x + 6, y - 6, 6, TFT_RED);
            tft.fillTriangle(x - 12, y - 3, x + 12, y - 3, x, y + 10, TFT_RED);
        } else {
            tft.drawCircle(x - 6, y - 6, 6, TFT_BLACK);
            tft.drawCircle(x + 6, y - 6, 6, TFT_BLACK);
            tft.drawTriangle(x - 12, y - 3, x + 12, y - 3, x, y + 10, TFT_BLACK);
        }
    }

public:
    DisplayManager() {}

    void begin() {
        tft.init();
        tft.setRotation(1); 
        tft.fillScreen(COLOR_BG);
        tft.setTextColor(COLOR_UI, COLOR_BG);
        tft.setTextSize(2);
    }

    TFT_eSPI* getTFT() { return &tft; }
    int getCurrentMenu() { return currentMenuIndex; }
    bool getMenuState() { return isMenuOpen; }

    void nextMenu() {
        if(isMenuOpen && currentMenuIndex == 0) {
            // Ölçü menüsü içindeysek sayfaları gez
            scaleSubPage++;
            if(scaleSubPage > 3) scaleSubPage = 0;
        } else if (!isMenuOpen) {
            // Ana ekrandaysak menüleri gez
            currentMenuIndex++;
            if (currentMenuIndex > 7) currentMenuIndex = 0;
        }
    }

    void selectMenu() {
        isMenuOpen = !isMenuOpen; 
        if(!isMenuOpen) scaleSubPage = 0; // Menüden çıkınca sayfayı sıfırla
    }

    void drawScreen(Pet* pet, int batteryPercent) {
        tft.fillScreen(COLOR_BG); 
        drawIcons();
        drawBattery(batteryPercent); // Batarya ikonunu çiz
        
        if (isMenuOpen && currentMenuIndex == 0) {
            drawScaleMenu(pet); 
        } else if (pet != nullptr) {
            drawPetStatus(pet); 
        }
    }

private:
    void drawIcons() {
        for (int i = 0; i < 4; i++) {
            int x = 10 + (i * 60);
            int y = 10;
            if (currentMenuIndex == i && !isMenuOpen) tft.drawRect(x, y, 40, 40, COLOR_HIGHLIGHT);
            else tft.drawRect(x, y, 40, 40, COLOR_UI);
            tft.setCursor(x + 15, y + 15);
            tft.print(i + 1);
        }
        for (int i = 4; i < 8; i++) {
            int x = 10 + ((i - 4) * 60);
            int y = 190; 
            if (currentMenuIndex == i && !isMenuOpen) tft.drawRect(x, y, 40, 40, COLOR_HIGHLIGHT);
            else tft.drawRect(x, y, 40, 40, COLOR_UI);
            tft.setCursor(x + 15, y + 15);
            tft.print(i + 1);
        }
    }

    void drawScaleMenu(Pet* pet) {
        tft.setTextColor(TFT_BLACK);
        
        if (scaleSubPage == 0) {
            // Sayfa 1: Yaş ve Kilo
            tft.setCursor(60, 80);
            tft.print("Yas: "); tft.print(pet->age_days); tft.print(" Gun");
            tft.setCursor(60, 120);
            tft.print("Kilo: "); tft.print(pet->weight); tft.print(" g");
        } 
        else if (scaleSubPage == 1) {
            // Sayfa 2: Disiplin Metresi
            tft.setCursor(60, 80);
            tft.print("Disiplin:");
            tft.drawRect(40, 110, 160, 20, TFT_BLACK); // Dış çerçeve
            int fillWidth = map(pet->discipline, 0, 100, 0, 160);
            tft.fillRect(40, 110, fillWidth, 20, TFT_BLUE); // Doluluk
        }
        else if (scaleSubPage == 2) {
            // Sayfa 3: Açlık Kalpleri
            tft.setCursor(80, 70);
            tft.print("Aclik");
            for(int i=0; i<4; i++) {
                drawHeart(60 + (i * 40), 120, (i < pet->hunger));
            }
        }
        else if (scaleSubPage == 3) {
            // Sayfa 4: Mutluluk Kalpleri
            tft.setCursor(60, 70);
            tft.print("Mutluluk");
            for(int i=0; i<4; i++) {
                drawHeart(60 + (i * 40), 120, (i < pet->happiness));
            }
        }
    }

    void drawPetStatus(Pet* pet) {
        int centerX = 120;
        int centerY = 120;

        if (pet->stage == EGG) {
            tft.fillEllipse(centerX, centerY, 30, 40, COLOR_PET); 
        } else if (pet->stage == GONE) {
            tft.setCursor(60, 110);
            tft.print("GAME OVER");
        } else {
            int size = 20 + (pet->weight * 2);
            if (size > 100) size = 100; 
            
            tft.fillRect(centerX - (size/2), centerY - (size/2), size, size, COLOR_PET);

            if (pet->is_sick) tft.fillCircle(centerX + (size/2) + 10, centerY - (size/2) - 10, 10, TFT_RED); 
            if (pet->is_sleeping) { tft.setCursor(centerX - 10, centerY - 40); tft.print("Zzz"); }

            if (pet->poop_count > 0) {
                for (int p = 0; p < pet->poop_count; p++) {
                    tft.fillTriangle(30 + (p * 20), 160, 20 + (p * 20), 180, 40 + (p * 20), 180, TFT_MAROON);
                }
            }
        }
    }

    void drawBattery(int percent) {
        int x = 200; // Sağ üst köşe
        int y = 5;
        
        tft.drawRect(x, y, 30, 12, TFT_BLACK); // Pil gövdesi
        tft.fillRect(x + 30, y + 3, 3, 6, TFT_BLACK); // Pil ucu
        
        // Doluluk oranına göre renk (Azalınca kırmızı)
        uint16_t color = (percent > 20) ? TFT_GREEN : TFT_RED;
        int fillWidth = map(percent, 0, 100, 0, 28);
        tft.fillRect(x + 1, y + 1, fillWidth, 10, color);
    }
};