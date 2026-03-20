#include <Arduino.h>
#include "IOManager.h"

void IOManager::begin() {
    pinMode(DIGITAL_PIN_1, OUTPUT);
    pinMode(DIGITAL_PIN_2, OUTPUT);
    // Inicializar apagados
    ::digitalWrite(DIGITAL_PIN_1, LOW);
    ::digitalWrite(DIGITAL_PIN_2, LOW);
    
    Serial.println("[DEBUG] Pines de I/O inicializados.");
}

float IOManager::readVoltage(int pin) {
    int raw = analogRead(pin);
    float voltage = (raw / ADC_RESOLUTION) * V_REF;
    return voltage;
}

void IOManager::digitalWrite(int pin, bool state) {
    ::digitalWrite(pin, state ? HIGH : LOW);
    Serial.printf("[DEBUG] Pin %d set to %s\n", pin, state ? "ON" : "OFF");
}

bool IOManager::digitalRead(int pin) {
    return ::digitalRead(pin) == HIGH;
}
