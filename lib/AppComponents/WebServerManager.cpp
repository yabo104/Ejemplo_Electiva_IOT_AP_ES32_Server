#include <Arduino.h>
#include "WebServerManager.h"

WebServer WebServerManager::server(80);
bool WebServerManager::authenticated = false;

void WebServerManager::begin() {
    server.on("/", handleRoot);
    server.on("/login", HTTP_GET, handleLogin);
    server.on("/login", HTTP_POST, handleLogin);
    server.on("/dashboard", handleDashboard);
    server.on("/control", handleControl);
    server.on("/settings", HTTP_POST, handleSettings);
    server.on("/logout", handleLogout);
    
    server.begin();
    Serial.println("[DEBUG] Servidor Web iniciado.");
}

void WebServerManager::handleClient() {
    server.handleClient();
}

void WebServerManager::handleRoot() {
    if (!authenticated) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
    } else {
        server.sendHeader("Location", "/dashboard");
        server.send(302, "text/plain", "");
    }
}

void WebServerManager::handleLogin() {
    if (server.method() == HTTP_POST) {
        String user = server.arg("user");
        String pass = server.arg("pass");
        if (AuthManager::validate(user, pass)) {
            authenticated = true;
            server.sendHeader("Location", "/dashboard");
            server.send(302, "text/plain", "");
            return;
        }
    }
    server.send(200, "text/html", getLoginHTML());
}

void WebServerManager::handleDashboard() {
    if (!authenticated) {
        server.sendHeader("Location", "/login");
        server.send(302, "text/plain", "");
        return;
    }
    server.send(200, "text/html", getDashboardHTML());
}

void WebServerManager::handleControl() {
    if (!authenticated) return;
    if (server.hasArg("pin1")) IOManager::digitalWrite(DIGITAL_PIN_1, server.arg("pin1") == "1");
    if (server.hasArg("pin2")) IOManager::digitalWrite(DIGITAL_PIN_2, server.arg("pin2") == "1");
    server.sendHeader("Location", "/dashboard");
    server.send(302, "text/plain", "");
}

void WebServerManager::handleSettings() {
    if (!authenticated) return;
    String newUser = server.arg("newUser");
    String newPass = server.arg("newPass");
    if (newUser.length() > 0 && newPass.length() > 0) {
        AuthManager::updateCredentials(newUser, newPass);
    }
    server.sendHeader("Location", "/dashboard");
    server.send(302, "text/plain", "");
}

void WebServerManager::handleLogout() {
    authenticated = false;
    server.sendHeader("Location", "/login");
    server.send(302, "text/plain", "");
}

String WebServerManager::getLoginHTML() {
    return "<html><head><meta name='viewport' content='width=device-width, initial-scale=1'><style>"
           "body { font-family: sans-serif; display: flex; justify-content: center; align-items: center; height: 100vh; background: #f0f2f5; margin:0; }"
           "form { background: white; padding: 2rem; border-radius: 8px; box-shadow: 0 4px 6px rgba(0,0,0,0.1); width: 300px; }"
           "h2 { text-align: center; color: #333; }"
           "input { width: 100%; padding: 10px; margin: 10px 0; border: 1px solid #ccc; border-radius: 4px; box-sizing: border-box; }"
           "button { width: 100%; padding: 10px; background: #007bff; color: white; border: none; border-radius: 4px; cursor: pointer; }"
           "button:hover { background: #0056b3; }"
           "</style></head><body>"
           "<form method='POST'><h2>IoT Login</h2>"
           "<input name='user' placeholder='User' required>"
           "<input name='pass' type='password' placeholder='Password' required>"
           "<button type='submit'>Entrar</button></form></body></html>";
}

String WebServerManager::getDashboardHTML() {
    float v1 = IOManager::readVoltage(ANALOG_PIN_1);
    float v2 = IOManager::readVoltage(ANALOG_PIN_2);
    bool s1 = IOManager::digitalRead(DIGITAL_PIN_1);
    bool s2 = IOManager::digitalRead(DIGITAL_PIN_2);

    String html = "<html><head><meta name='viewport' content='width=device-width, initial-scale=1'><style>"
                  "body { font-family: sans-serif; background: #f0f2f5; padding: 20px; }"
                  ".card { background: white; padding: 20px; border-radius: 8px; box-shadow: 0 4px 6px rgba(0,0,0,0.1); margin-bottom: 20px; }"
                  "h1 { color: #007bff; } .val { font-size: 2rem; font-weight: bold; color: #333; }"
                  ".btn { padding: 15px 30px; margin: 10px 5px; border-radius: 5px; cursor: pointer; border: none; font-size: 1rem; color: white; }"
                  ".on { background: #28a745; } .off { background: #dc3545; }"
                  ".logout { color: #666; text-decoration: none; float: right; }"
                  "input { padding: 8px; margin: 5px; border-radius: 4px; border: 1px solid #ccc; }"
                  "</style></head><body>"
                  "<a href='/logout' class='logout'>Salir</a>"
                  "<h1>IoT Dashboard</h1>"
                  "<div class='card'><h3>Variables Analógicas</h3>"
                  "<p>Sensor 1: <span class='val'>" + String(v1, 2) + " V</span></p>"
                  "<p>Sensor 2: <span class='val'>" + String(v2, 2) + " V</span></p></div>"
                  "<div class='card'><h3>Control de Salidas</h3>"
                  "<a href='/control?pin1=" + String(s1 ? 0 : 1) + "'><button class='btn " + String(s1 ? "on" : "off") + "'>Digital 1: " + (s1 ? "ON" : "OFF") + "</button></a>"
                  "<a href='/control?pin2=" + String(s2 ? 0 : 1) + "'><button class='btn " + String(s2 ? "on" : "off") + "'>Digital 2: " + (s2 ? "ON" : "OFF") + "</button></a></div>"
                  "<div class='card'><h3>Configuración</h3>"
                  "<form action='/settings' method='POST'>"
                  "<input name='newUser' placeholder='Nuevo Usuario'>"
                  "<input name='newPass' type='password' placeholder='Nueva Clave'>"
                  "<button type='submit' style='background:#6c757d; color:white; border:none; padding:8px 15px; border-radius:4px;'>Actualizar</button>"
                  "</form></div>"
                  "<script>setTimeout(function(){ location.reload(); }, 5000);</script></body></html>";
    return html;
}
