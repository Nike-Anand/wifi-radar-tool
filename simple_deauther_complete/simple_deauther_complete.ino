/*
   Simple ESP8266 Deauther - Complete Integration
   
   This is a modified version of the ESP8266 Deauther with a simplified web interface.
   Replace the original esp8266_deauther.ino with this file.
   
   Make sure to also replace webfiles.h with the provided simple interface version.
*/

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <EEPROM.h>

// Include the original deauther libraries
#include "oled.h"
#include "webfiles.h"
#include "functions.h"
#include "settings.h"
#include "Names.h"
#include "SSIDs.h"
#include "Scan.h"
#include "Attack.h"
#include "CLI.h"

// Web server and DNS server
ESP8266WebServer server(80);
DNSServer dnsServer;

// Simple interface integration
void setupSimpleInterface() {
  // Main page - serve the simple interface
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", index_html);
  });
  
  // Command execution endpoint
  server.on("/run", HTTP_POST, []() {
    if (server.hasArg("cmd")) {
      String command = server.arg("cmd");
      
      // Execute command through CLI
      cli.exec(command);
      
      // Send response
      server.send(200, "text/plain", "Command executed: " + command);
    } else {
      server.send(400, "text/plain", "No command provided");
    }
  });
  
  // Handle all other requests (captive portal)
  server.onNotFound([]() {
    server.send_P(200, "text/html", index_html);
  });
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Starting Simple ESP8266 Deauther...");
  
  // Initialize EEPROM
  EEPROM.begin(4096);
  
  // Initialize components
  settings.load();
  names.load();
  ssids.load();
  cli.load();
  
  // Initialize display if available
  #ifdef USE_DISPLAY
    displayUI.setup();
    displayUI.mode = DISPLAY_MODE::INTRO;
  #endif
  
  // Start WiFi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(settings.getSSID(), settings.getPassword(), settings.getChannel(), settings.getHidden(), settings.getMaxCon());
  
  // Start DNS server for captive portal
  dnsServer.start(53, "*", WiFi.softAPIP());
  
  // Setup web server routes
  setupSimpleInterface();
  server.begin();
  
  Serial.println("Simple Deauther started!");
  Serial.print("AP SSID: ");
  Serial.println(settings.getSSID());
  Serial.print("AP Password: ");
  Serial.println(settings.getPassword());
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());
  Serial.println("Web interface available at: http://" + WiFi.softAPIP().toString());
}

void loop() {
  // Handle web server
  server.handleClient();
  dnsServer.processNextRequest();
  
  // Handle CLI
  cli.update();
  
  // Handle attacks
  attack.update();
  
  // Handle display updates
  #ifdef USE_DISPLAY
    displayUI.update();
  #endif
  
  // Handle LED
  if (settings.getLedEnabled()) {
    uint32_t currentTime = millis();
    
    if (attack.isRunning()) {
      // Blink LED when attacking
      if (currentTime - attack.getStartTime() % 1000 < 500) {
        digitalWrite(LED_BUILTIN, LOW);  // LED on
      } else {
        digitalWrite(LED_BUILTIN, HIGH); // LED off
      }
    } else {
      digitalWrite(LED_BUILTIN, HIGH); // LED off when not attacking
    }
  }
  
  // Small delay to prevent watchdog reset
  delay(1);
}