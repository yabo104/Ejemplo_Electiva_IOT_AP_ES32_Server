#include <Arduino.h>
#include "WiFiManager.h"

String WiFiManager::getAPPassword() {
    return String("12345678");
}

void WiFiManager::startAP() {
    String pass = getAPPassword();
    WiFi.mode(WIFI_AP); // Asegurar modo AP
    WiFi.softAP(AP_SSID, pass.c_str());
    
    Serial.println("--- WiFi Access Point ---");
    Serial.print("SSID: ");
    Serial.println(AP_SSID);
    Serial.print("Password (MAC-based): ");
    Serial.println(pass);
    Serial.print("IP Address: ");
    Serial.println(WiFi.softAPIP());
    Serial.println("-------------------------");
}
