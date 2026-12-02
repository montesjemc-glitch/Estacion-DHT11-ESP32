# Estación Meteorológica IoT - DHT11 + ESP32

Proyecto final de IoT que monitorea temperatura y humedad usando un sensor **DHT11** conectado a un **ESP32**.

## ¿Qué hace este proyecto?

El sistema realiza lo siguiente:

- Lee temperatura y humedad cada 10 segundos
- Muestra los datos en tiempo real en **Blynk**
- Guarda el historial y genera gráficas en **ThingSpeak**
- Envía alertas automáticas por **Telegram** cuando se superan los límites
- Responde al comando `/estado` en Telegram para consultar los valores actuales

## Componentes utilizados

- ESP32
- Sensor DHT11
- Plataforma Blynk
- Plataforma ThingSpeak
- Bot de Telegram

## Librerías necesarias

Instalar desde el Administrador de Librerías de Arduino:

- `Blynk`
- `UniversalTelegramBot`
- `ArduinoJson`
- `DHT sensor library` (de Adafruit)
- `Adafruit Unified Sensor`

## Configuración

Antes de subir el código debes reemplazar estos valores en el archivo `.ino`:

```cpp
#define BLYNK_TEMPLATE_ID "TU_TEMPLATE_ID"
#define BLYNK_AUTH_TOKEN "TU_AUTH_TOKEN"

char ssid[] = "TU_WIFI_SSID";
char pass[] = "TU_WIFI_PASSWORD";
#define BOT_TOKEN "TU_BOT_TOKEN"
#define CHAT_ID "TU_CHAT_ID"
```

## Límites de alerta (modificables)

```cpp
float tempMax = 29.0;   // °C
float tempMin = 15.0;   // °C
float humMax  = 80.0;   // %
```

## Comandos de Telegram

| Comando    | Descripción                          |
|------------|--------------------------------------|
| `/start`   | Mensaje de bienvenida                |
| `/estado`  | Muestra temperatura y humedad actual |

## Autor

**Juan Esteban**
