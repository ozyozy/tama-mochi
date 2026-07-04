#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "Pet.hpp"

class MiniGames {
private:
    TFT_eSPI* tft;
    int pinLeft, pinOk, pinRight;

    // Hafıza oyunu için ok/yön çizici
    void drawDirection(int direction, uint16_t color) {
        tft->fillScreen(TFT_WHITE);
        if (direction == 0) { // Sol
            tft->fillTriangle(140, 60, 140, 180, 60, 120, color); 
        } else if (direction == 1) { // Orta
            tft->fillCircle(120, 120, 40, color); 
        } else if (direction == 2) { // Sağ
            tft->fillTriangle(100, 60, 100, 180, 180, 120, color); 
        }
    }

    // Hafıza oyunu için kullanıcıdan giriş bekleme
    int waitForInput() {
        while (true) {
            if (digitalRead(pinLeft) == LOW) {
                delay(150); while(digitalRead(pinLeft) == LOW); return 0;
            }
            if (digitalRead(pinOk) == LOW) {
                delay(150); while(digitalRead(pinOk) == LOW); return 1;
            }
            if (digitalRead(pinRight) == LOW) {
                delay(150); while(digitalRead(pinRight) == LOW); return 2;
            }
            delay(10);
        }
    }

public:
    MiniGames(TFT_eSPI* display, int left, int ok, int right) {
        tft = display;
        pinLeft = left;
        pinOk = ok;
        pinRight = right;
    }

    // --- 1. OYUN: HAFIZA (SIMON SAYS) ---
    void playMemoryGame(Pet& pet) {
        tft->fillScreen(TFT_WHITE);
        tft->setTextColor(TFT_BLACK);
        tft->setCursor(30, 100);
        tft->print("Hafiza Oyunu!");
        delay(2000);

        int sequence[5];
        for (int i = 0; i < 5; i++) {
            sequence[i] = random(0, 3);
        }

        bool gameWon = true;

        for (int round = 1; round <= 5; round++) {
            // Sırayı Göster
            for (int i = 0; i < round; i++) {
                drawDirection(sequence[i], TFT_BLUE);
                delay(600);
                tft->fillScreen(TFT_WHITE);
                delay(200);
            }

            // Kullanıcı Girişini Bekle
            for (int i = 0; i < round; i++) {
                int input = waitForInput();
                
                // Basılan tuşu yeşil ile anlık göster
                drawDirection(input, TFT_GREEN);
                delay(300);
                tft->fillScreen(TFT_WHITE);

                if (input != sequence[i]) {
                    gameWon = false;
                    break;
                }
            }

            if (!gameWon) break;
            delay(500); // Turlar arası es
        }

        // Oyun Sonu
        tft->fillScreen(TFT_WHITE);
        if (gameWon) {
            tft->fillScreen(TFT_GREEN);
            tft->setTextColor(TFT_WHITE);
            tft->setCursor(50, 110);
            tft->print("KAZANDIN!");
            pet.playSuccess();
        } else {
            tft->fillScreen(TFT_RED);
            tft->setTextColor(TFT_WHITE);
            tft->setCursor(50, 110);
            tft->print("KAYBETTIN!");
        }
        delay(2000);
    }

    // --- 2. OYUN: KEMİK YAKALAMA ---
    void playCatchGame(Pet& pet) {
        int dogX = 120; // Köpeğin başlangıç noktası (X ekseni)
        int score = 0;

        tft->fillScreen(TFT_WHITE);
        tft->setTextColor(TFT_BLACK);
        tft->setCursor(20, 100);
        tft->print("Kemik Yakalama!");
        delay(2000);

        for (int i = 0; i < 10; i++) { // 10 kemik düşecek
            int boneX = random(20, 220);
            int boneY = 0;

            while (boneY < 210) {
                tft->fillScreen(TFT_WHITE);
                
                // Skoru yaz
                tft->setCursor(5, 5);
                tft->setTextColor(TFT_BLACK);
                tft->print("Skor: ");
                tft->print(score);

                // Köpeği (Sepeti) Çiz
                tft->fillRect(dogX - 20, 210, 40, 20, TFT_BROWN);
                // Kemiği Çiz
                tft->fillRect(boneX - 5, boneY, 10, 15, TFT_ORANGE);

                // Butonları Oku (Sola ve Sağa Kayma)
                for(int d=0; d<4; d++) {
                    if (digitalRead(pinLeft) == LOW && dogX > 25) {
                        dogX -= 15;
                    }
                    if (digitalRead(pinRight) == LOW && dogX < 215) {
                        dogX += 15;
                    }
                    delay(25); // Oyunun hızı (zorluk ayarı)
                }
                boneY += 20; // Kemik düşüş hızı
            }

            // Çarpışma Kontrolü (Kemik ile Köpek aynı X ekseninde mi?)
            if (abs(boneX - dogX) < 30) {
                score++;
                tft->fillScreen(TFT_GREEN); // Yakaladı efekti
            } else {
                tft->fillScreen(TFT_RED); // Kaçırdı efekti
            }
            delay(150);
        }

        // Oyun Sonu Değerlendirmesi
        tft->fillScreen(TFT_WHITE);
        if (score >= 8) {
            tft->fillScreen(TFT_GREEN);
            tft->setTextColor(TFT_WHITE);
            tft->setCursor(50, 110);
            tft->print("KAZANDIN!");
            pet.playSuccess();
        } else {
            tft->fillScreen(TFT_RED);
            tft->setTextColor(TFT_WHITE);
            tft->setCursor(50, 110);
            tft->print("KAYBETTIN!");
        }
        delay(2000);
    }
};