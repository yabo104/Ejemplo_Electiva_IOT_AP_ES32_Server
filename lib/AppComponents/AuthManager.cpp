#include <Arduino.h>
#include "AuthManager.h"

Preferences preferences;

void AuthManager::begin() {
    preferences.begin("auth", false);
    // Si no existen, inicializar con valores por defecto
    if (!preferences.isKey("user")) {
        preferences.putString("user", DEFAULT_USER);
    }
    if (!preferences.isKey("pass")) {
        preferences.putString("pass", DEFAULT_PASS);
    }
}

String AuthManager::getUser() {
    return preferences.getString("user", DEFAULT_USER);
}

bool AuthManager::validate(String user, String pass) {
    String storedUser = preferences.getString("user", DEFAULT_USER);
    String storedPass = preferences.getString("pass", DEFAULT_PASS);
    return (user == storedUser && pass == storedPass);
}

void AuthManager::updateCredentials(String user, String pass) {
    preferences.putString("user", user);
    preferences.putString("pass", pass);
    Serial.println("[DEBUG] Credenciales actualizadas correctamente.");
}
