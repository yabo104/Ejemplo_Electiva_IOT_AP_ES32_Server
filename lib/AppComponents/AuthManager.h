#ifndef AUTH_MANAGER_H
#define AUTH_MANAGER_H

#include <Preferences.h>
#include "Config.h"

class AuthManager {
public:
    static void begin();
    static bool validate(String user, String pass);
    static void updateCredentials(String user, String pass);
    static String getUser();
};

#endif
