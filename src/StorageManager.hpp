#pragma once
#include <Preferences.h>
#include "Pet.hpp"

class StorageManager {
private:
    Preferences prefs;

public:
    uint32_t lastSavedTime;

    void loadState(Pet& pet) {
        prefs.begin("tama_db", false);
        
        // Veri yoksa varsayılan olarak 100 döner
        pet.hunger = prefs.getInt("hunger", 100);
        pet.happiness = prefs.getInt("happy", 100);
        lastSavedTime = prefs.getUInt("time", 0);
        
        prefs.end();
    }

    void saveState(const Pet& pet, uint32_t currentTime) {
        prefs.begin("tama_db", false);
        
        prefs.putInt("hunger", pet.hunger);
        prefs.putInt("happy", pet.happiness);
        prefs.putUInt("time", currentTime);
        
        prefs.end();
    }
};