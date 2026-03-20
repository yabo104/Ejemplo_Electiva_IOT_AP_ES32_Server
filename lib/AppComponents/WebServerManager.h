#ifndef WEB_SERVER_MANAGER_H
#define WEB_SERVER_MANAGER_H

#include <WebServer.h>
#include "AuthManager.h"
#include "IOManager.h"

class WebServerManager {
public:
    static void begin();
    static void handleClient();

private:
    static void handleRoot();
    static void handleLogin();
    static void handleDashboard();
    static void handleControl();
    static void handleSettings();
    static void handleLogout();
    
    static WebServer server;
    static bool authenticated;
    
    static String getDashboardHTML();
    static String getLoginHTML();
};

#endif
