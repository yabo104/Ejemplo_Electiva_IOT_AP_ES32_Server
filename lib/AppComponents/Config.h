#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Definiciones de Red
#define AP_SSID "appIoT2026"

// Credenciales por defecto
#define DEFAULT_USER "admin"
#define DEFAULT_PASS "iotdev2026"

// Definición de Pines (Recomendados para ESP32-C3)
#define ANALOG_PIN_1 0  // ADC1_CH0
#define ANALOG_PIN_2 1  // ADC1_CH1
#define DIGITAL_PIN_1 6 // Salida Discreta 1
#define DIGITAL_PIN_2 7 // Salida Discreta 2

// Constantes de ADC
#define ADC_RESOLUTION 4095.0
#define V_REF 3.3

#endif
