/**
 * Proyecto: Servidor Web IoT Modular para ESP32-C3
 * 
 * Este archivo contiene solo funciones de alto nivel.
 * Asegúrate de configurar en tu IDE: 
 * - Board: ESP32C3 Dev Module
 * - USB CDC On Boot: Enabled (Para ver mensajes Serial)
 * - Port: COM4
 */

#include <Arduino.h>
#include "WiFiManager.h"
#include "AuthManager.h"
#include "IOManager.h"
#include "WebServerManager.h"

void setup() {
    // Inicializar Serial para Debugging (vía USB CDC)
    Serial.begin(115200);
    delay(2000); // Esperar a que el CDC se estabilice
    Serial.println("\n===== ESP32-C3 IoT Booting =====");

    // Inicializar módulos de forma secuencial
    AuthManager::begin();
    IOManager::begin();
    WiFiManager::startAP();
    WebServerManager::begin();

    Serial.println("===== Sistema Listo =====");
}

void loop() {
    // Manejar peticiones del cliente web
    WebServerManager::handleClient();
    
    // El loop se mantiene limpio para futuras tareas no bloqueantes
}
