#include <Arduino.h>
#include "Pet.hpp"
#include "TimeManager.hpp"
#include "DisplayManager.hpp"
#include "MiniGames.hpp"

// Buton Pinleri (ESP32 için güvenli pinler) - YUKARI TAŞINDI
const int BTN_LEFT = 12;
const int BTN_OK = 13;
const int BTN_RIGHT = 14;

// Nesneleri Başlat
Pet myPet;
TimeManager timeManager;
DisplayManager display;

// Artık buton pinleri yukarıda tanımlandığı için hata vermeyecek
MiniGames miniGames(display.getTFT(), BTN_LEFT, BTN_OK, BTN_RIGHT);

// Buton Debounce Değişkenleri
unsigned long lastButtonPress = 0;
const int debounceDelay = 200; // Milisaniye

void setup() {
    Serial.begin(115200);

    // Butonları dahili dirençle (Pull-up) kur
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_OK, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);

    // Ekranı Başlat
    display.begin();
    Serial.println("Tama-Mochi Baslatildi!");
}

void loop() {
    // 1. Arka Plan Zamanlayıcısını Güncelle
    timeManager.update(myPet);

    // 2. Butonları Oku (LOW olması butona basıldığını gösterir çünkü PULLUP kullanıyoruz)
    bool leftPressed = (digitalRead(BTN_LEFT) == LOW);
    bool okPressed = (digitalRead(BTN_OK) == LOW);
    bool rightPressed = (digitalRead(BTN_RIGHT) == LOW);

    unsigned long currentTime = millis();

    // 3. Buton Aksiyonları (Debounce Korumalı)
    if (currentTime - lastButtonPress > debounceDelay) {
        
        if (rightPressed) {
            display.nextMenu(); // Menüde sağa kay
            lastButtonPress = currentTime;
            display.drawScreen(&myPet);
        } 
        else if (leftPressed) {
            // Şimdilik sola kayma yerine de nextMenu kullanabiliriz veya previousMenu yazılabilir
            display.nextMenu(); 
            lastButtonPress = currentTime;
            display.drawScreen(&myPet);
        }
        else if (okPressed) {
            int currentMenu = display.getCurrentMenu();
            
            // Seçili menüye göre aksiyon al (İleride genişletilecek)
            if (currentMenu == 1) { // Yemek Menüsü
                myPet.feedMeal();
            } else if (currentMenu == 2) { // Isik Menusu
                myPet.light_on = !myPet.light_on; // Isigi ac/kapat   
            } else if (currentMenu == 3) { // Oyun Menüsü
                // Oynamak için rastgele bir oyun seç
                if (random(0, 2) == 0) {
                    miniGames.playMemoryGame(myPet);
                } else {
                    miniGames.playCatchGame(myPet);
                }
            } else if (currentMenu == 4) { // Temizlik Menüsü
                myPet.clean();
            } else if (currentMenu == 5) { // İlaç Menüsü
                myPet.heal();
            } else if (currentMenu == 6) { // Disiplin Menüsü
                // Şımarıklık yaparken uyardıysa haklı (true), ağlarken kızdıysa haksız (false)
                bool justified = myPet.isDemandingUnnecessarily();
                myPet.disciplinePet(justified);
            }
            
            lastButtonPress = currentTime;
            display.drawScreen(&myPet);
        }
    }

    // 4. Ekranı Belirli Aralıklarla Yenile (Saniyede 2 kare - FPS)
    // Ekranı sürekli çizmek titremeye (flicker) sebep olur.
    static unsigned long lastDrawTime = 0;
    if (currentTime - lastDrawTime > 500) {
        display.drawScreen(&myPet);
        lastDrawTime = currentTime;
    }
}