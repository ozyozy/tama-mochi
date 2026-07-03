#pragma once
#include <Arduino.h>

// Ekran Pinleri (ST7789 1.3" IPS)
#define TFT_CS     5  // Modülünde CS yoksa -1 yap
#define TFT_RST    4
#define TFT_DC     2
#define TFT_BL     15 // Arka ışık

// Buton ve Güç Pinleri
#define BTN_LEFT   12
#define BTN_MID    33 // Uyanma pini
#define BTN_RIGHT  14
#define BAT_PIN    34

// Zaman Sabitleri
#define SLEEP_TIMEOUT 60000 // 1 dakika hareketsizlikte uyur