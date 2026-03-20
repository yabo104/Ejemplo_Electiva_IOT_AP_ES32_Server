# Proyecto: Servidor Web IoT Modular (ESP32-C3)

Este proyecto implementa un servidor web modular para la placa **ESP32-C3**, diseñado para la asignatura de Electiva IoT. Permite el monitoreo de dos señales analógicas y el control de dos salidas digitales a través de una interfaz web protegida por contraseña.

## Características Principales

- **Modo Access Point (AP)**: El ESP32 crea su propia red WiFi denominada `appIoT2026`.
- **Interfaz Web Dinámica**: Dashboard que muestra lecturas de voltaje y botones de control.
- **Autenticación**: Sistema de login para proteger el acceso (Credenciales: `admin`/`iotdev2026`).
- **Persistencia (NVS)**: Las credenciales modificadas se guardan en la memoria no volátil de la placa.
- **Arquitectura Modular**: Código organizado en clases y módulos independientes para facilitar el mantenimiento y escalabilidad.

## Estructura del Proyecto (PlatformIO)

```text
.
├── lib/
│   └── AppComponents/          # Módulos del sistema
│       ├── AuthManager.h/cpp   # Gestión de login y NVS
│       ├── IOManager.h/cpp     # Control de entradas y salidas
│       ├── WebServerManager.h/cpp # Rutas y handlers del servidor
│       └── WiFiManager.h/cpp   # Configuración del punto de acceso
├── src/
│   └── main.cpp                # Punto de entrada principal
└── platformio.ini              # Configuración del hardware y compilación
```

## Configuración de Hardware (ESP32-C3)

- **Sensores Análogos**: GPIO 0 y GPIO 1.
- **Salidas Digitales**: GPIO 6 y GPIO 7.
- **Depuración**: Salida serial vía USB CDC habilitada por defecto en el puerto COM4.

## Instrucciones de Uso

1. **Entorno**: Se recomienda usar VS Code con la extensión **PlatformIO**.
2. **Compilación y Carga**:
   - Conecta el ESP32-C3 vía USB.
   - Ejecuta `pio run -t upload -t monitor` en la terminal.
3. **Conexión**:
   - Conéctate a la red WiFi `appIoT2026` con la clave `12345678`.
   - Abre un navegador en la dirección `192.168.4.1`.
4. **Login**:
   - Usuario: `admin`
   - Clave: `iotdev2026`

## Autor
- Desarrollado como ejemplo para la asignatura Electiva IOT.
