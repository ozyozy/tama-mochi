#include <Arduino.h>
#include "Pet.hpp"
#include "TimeManager.hpp"
#include "DisplayManager.hpp"
#include "MiniGames.hpp"
#include "SoundManager.hpp"

// Pin Tanımlamaları
const int BTN_LEFT = 12;
const int BTN_OK = 13;
const int BTN_RIGHT = 14;
const int BUZZER_PIN = 26;
const int BATTERY_PIN = 35; // Pil olcum pini

// Nesneleri Başlat
Pet myPet;
TimeManager timeManager;
DisplayManager display;
MiniGames miniGames(display.getTFT(), BTN_LEFT, BTN_OK, BTN_RIGHT);
SoundManager sound(BUZZER_PIN);

unsigned long lastButtonPress = 0;
const int debounceDelay = 200; 

void setup() {
    Serial.begin(115200);
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);

    display.begin();
    sound.playSuccess(); // Açılış melodisi
    Serial.println("Tama-Mochi Baslatildi!");
}

void loop() {    
    int adcValue = analogRead(BATTERY_PIN);
    // 120k + 120k gerilim bölücü kullandığımız için ADC'ye gelen voltaj gerçek voltajın yarısıdır
    float pinVoltage = (adcValue / 4095.0) * 3.3; 
    float batteryVoltage = pinVoltage * 2.0; 
    
    // Lityum-iyon için 3.2V boş (0%), 4.2V tam dolu (100%)
    int batteryPercent = map(batteryVoltage * 100, 320, 420, 0, 100);
    batteryPercent = constrain(batteryPercent, 0, 100); // 0-100 arasında tut

    timeManager.update(myPet);

    bool leftPressed = (digitalRead(BTN_LEFT) == LOW);
    bool okPressed = (digitalRead(BTN_OK) == LOW);
    bool rightPressed = (digitalRead(BTN_RIGHT) == LOW);

    unsigned long currentTime = millis();

    if (currentTime - lastButtonPress > debounceDelay) {
        
        if (rightPressed) {
            display.nextMenu(); 
            sound.playClick(); // Gezinme sesi
            lastButtonPress = currentTime;
            display.drawScreen(&myPet, batteryPercent); // GÜNCELLENDİ
        } 
        else if (leftPressed) {
            // İptal / Menüden Çıkış Tuşu olarak kullanalım
            if(display.getMenuState()) {
                display.selectMenu(); // Menüyü kapat
                sound.playClick();
                display.drawScreen(&myPet, batteryPercent); // GÜNCELLENDİ
            }
            lastButtonPress = currentTime;
        }
        else if (okPressed) {
            if (!display.getMenuState()) {
                // Menü kapalıysa aç
                display.selectMenu();
                sound.playAction();
            } else {
                // Menü açıksa işlemleri yap
                int currentMenu = display.getCurrentMenu();
                
                if (currentMenu == 0) {
                    display.nextMenu(); // Ölçü menüsünde alt sayfaları gez
                    sound.playClick();
                } else if (currentMenu == 1) { 
                    myPet.feedMeal();
                    sound.playSuccess();
                } else if (currentMenu == 2) { 
                    myPet.light_on = !myPet.light_on; 
                    sound.playAction();
                } else if (currentMenu == 3) { 
                    display.selectMenu(); // Oyun bitince menüyü kapatması için
                    if (random(0, 2) == 0) miniGames.playMemoryGame(myPet);
                    else miniGames.playCatchGame(myPet);
                    sound.playSuccess();
                } else if (currentMenu == 4) { 
                    myPet.clean();
                    sound.playSuccess();
                } else if (currentMenu == 5) { 
                    myPet.heal();
                    sound.playSuccess();
                } else if (currentMenu == 6) { 
                    bool justified = myPet.isDemandingUnnecessarily();
                    myPet.disciplinePet(justified);
                    if(justified) sound.playSuccess();
                    else sound.playError();
                }
            }
            
            lastButtonPress = currentTime;
            display.drawScreen(&myPet, batteryPercent); // GÜNCELLENDİ
        }
    }

    static unsigned long lastDrawTime = 0;
    if (currentTime - lastDrawTime > 500) {
        display.drawScreen(&myPet, batteryPercent); // GÜNCELLENDİ
        lastDrawTime = currentTime;
    }
}