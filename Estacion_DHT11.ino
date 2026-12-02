#define BLYNK_PRINT Serial

// ============================================
// CONFIGURACIÓN BLYNK (reemplaza con tus datos)
// ============================================
#define BLYNK_TEMPLATE_ID "TU_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Estacion DHT11"
#define BLYNK_AUTH_TOKEN "TU_AUTH_TOKEN"

// ============================================
// LIBRERÍAS
// ============================================
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <BlynkSimpleEsp32.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <DHT.h>

// ============================================
// CREDENCIALES WIFI Y TELEGRAM
// (reemplaza con tus datos)
// ============================================
char ssid[] = "TU_WIFI_SSID";
char pass[] = "TU_WIFI_PASSWORD";
#define BOT_TOKEN "TU_BOT_TOKEN"
#define CHAT_ID "TU_CHAT_ID"

// ============================================
// LÍMITES DE ALERTA
// ============================================
float tempMax = 29.0;   // alerta si sube de este valor (°C)
float tempMin = 15.0;   // alerta si baja de este valor (°C)
float humMax  = 80.0;   // alerta si la humedad sube de este valor (%)

// ============================================
// CONFIGURACIÓN DEL SENSOR DHT11
// ============================================
#define DHTPIN 14
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ============================================
// OBJETOS GLOBALES
// ============================================
WiFiClientSecure clientTelegram;
UniversalTelegramBot bot(BOT_TOKEN, clientTelegram);
BlynkTimer timer;

unsigned long lastAlert = 0;
bool hayAlertaPrevia = false;
const unsigned long alertInterval = 60000;  // 1 minuto entre alertas

// ============================================
// FUNCIÓN: Leer sensor, enviar a Blynk y revisar alertas
// ============================================
void leerYEnviar() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("Error al leer el DHT11.");
    return;
  }

  Serial.print("Temperatura: ");
  Serial.print(t);
  Serial.print(" C | Humedad: ");
  Serial.print(h);
  Serial.println(" %");

  // Enviar a Blynk: V0 = temperatura, V1 = humedad
  Blynk.virtualWrite(V0, t);
  Blynk.virtualWrite(V1, h);

  // Revisar límites y avisar por Telegram
  String alerta = "";
  if (t > tempMax) alerta += "ALERTA: temperatura alta (" + String(t, 1) + " °C). Limite: " + String(tempMax, 1) + " °C\n";
  if (t < tempMin) alerta += "ALERTA: temperatura baja (" + String(t, 1) + " °C). Limite: " + String(tempMin, 1) + " °C\n";
  if (h > humMax)  alerta += "ALERTA: humedad alta (" + String(h, 1) + " %). Limite: " + String(humMax, 1) + " %\n";

  if (alerta != "" && (!hayAlertaPrevia || millis() - lastAlert > alertInterval)) {
    bot.sendMessage(CHAT_ID, alerta, "");
    Serial.println("Alerta enviada a Telegram.");
    lastAlert = millis();
    hayAlertaPrevia = true;
  }
}

// ============================================
// FUNCIÓN: Atender mensajes recibidos de Telegram
// ============================================
void atenderMensajes(int numMensajes) {
  for (int i = 0; i < numMensajes; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String texto = bot.messages[i].text;

    if (chat_id != CHAT_ID) {
      bot.sendMessage(chat_id, "No autorizado.", "");
      continue;
    }

    if (texto == "/start") {
      bot.sendMessage(chat_id, "Hola. Escribe /estado para ver la temperatura y humedad actuales.", "");
    }

    if (texto == "/estado") {
      float t = dht.readTemperature();
      float h = dht.readHumidity();
      if (isnan(t) || isnan(h)) {
        bot.sendMessage(chat_id, "No pude leer el sensor. Intenta de nuevo.", "");
      } else {
        String msg = "Estado actual:\n";
        msg += "Temperatura: " + String(t, 1) + " °C\n";
        msg += "Humedad: " + String(h, 1) + " %";
        bot.sendMessage(chat_id, msg, "");
      }
    }
  }
}

// ============================================
// FUNCIÓN: Revisar si hay mensajes nuevos de Telegram
// ============================================
void revisarTelegram() {
  int numMensajes = bot.getUpdates(bot.last_message_received + 1);
  while (numMensajes) {
    atenderMensajes(numMensajes);
    numMensajes = bot.getUpdates(bot.last_message_received + 1);
  }
}

// ============================================
// SETUP
// ============================================
void setup() {
  Serial.begin(115200);
  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  clientTelegram.setInsecure();
  bot.sendMessage(CHAT_ID, "ESP32 conectado a Blynk y Telegram. Escribe /estado para ver los datos.", "");

  // Leer sensor cada 10 segundos
  timer.setInterval(10000L, leerYEnviar);
  // Revisar Telegram cada 3 segundos
  timer.setInterval(3000L, revisarTelegram);
}

// ============================================
// LOOP
// ============================================
void loop() {
  Blynk.run();
  timer.run();
}
