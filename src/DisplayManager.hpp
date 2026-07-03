#pragma once
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include "Config.hpp"
#include "Pet.hpp"

class DisplayManager {
private:
    Adafruit_ST7789 tft;

public:
    DisplayManager() : tft(TFT_CS, TFT_DC, TFT_RST) {}

    void begin() {
        pinMode(TFT_BL, OUTPUT);
        digitalWrite(TFT_BL, HIGH); // Işığı aç
        tft.init(240, 240);         // 1.3 inç IPS ayarı
        tft.setRotation(2);         // Kasanın yönüne göre 0-3 arası ayarlanabilir
    }

    void turnOff() {
        digitalWrite(TFT_BL, LOW);
    }

    // Hayvanın durumuna göre ekranı çizer
    void renderPet(const Pet& pet) {
        tft.fillScreen(ST77XX_BLACK); // Ekranı temizle
        
        int centerX = 120;
        int centerY = 120;
        
        // Ana gövde (şimdilik basit bir yuvarlak)
        tft.fillCircle(centerX, centerY, 40, ST77XX_WHITE); 

        // State'e göre mimikleri ekle
        if (pet.emotion == HAPPY) {
            // Gülen gözler (İki küçük siyah daire)
            tft.fillCircle(centerX - 15, centerY - 10, 5, ST77XX_BLACK);
            tft.fillCircle(centerX + 15, centerY - 10, 5, ST77XX_BLACK);
        } 
        else if (pet.emotion == SAD) {
            // Üzgün gözler ve yüzü kapatan kollar (yanlara iki gri daire)
            tft.fillCircle(centerX - 15, centerY - 10, 5, ST77XX_BLACK);
            tft.fillCircle(centerX + 15, centerY - 10, 5, ST77XX_BLACK);
            tft.fillCircle(centerX - 35, centerY + 10, 15, ST77XX_CYAN); // Sol pati
            tft.fillCircle(centerX + 35, centerY + 10, 15, ST77XX_CYAN); // Sağ pati
        }
        else if (pet.emotion == SICK) {
            // Bitkin görünüm için gövde rengini değiştir
            tft.fillCircle(centerX, centerY, 40, ST77XX_BLUE); 
            tft.setCursor(centerX - 30, centerY - 50);
            tft.setTextColor(ST77XX_RED);
            tft.setTextSize(2);
            tft.print("HASTA!");
        }
    }
};