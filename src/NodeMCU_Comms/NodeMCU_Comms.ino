#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>

const char* ssid = "ssid";
const char* password = "password";

// === Telegram Bot ===
#define BOT_TOKEN "bot_token"
#define CHAT_ID "chat_id"

WiFiClientSecure secureClient;
UniversalTelegramBot bot(BOT_TOKEN, secureClient);

String lastData = "";

void setup() {
  Serial.begin(9600);       // Communication with Arduino
  Serial.swap();            // Use D7 (GPIO13) as RX
  delay(1000);

  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  secureClient.setInsecure();  // Skip SSL cert verification

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");

  bot.sendMessage(CHAT_ID, "🌿 NodeMCU Online: Ready to receive data from Arduino", "");
}
unsigned long lastSentTime = 0;
const unsigned long sendInterval = 5000;

void loop() {
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');

    if (data != lastData && data.length() > 5) {
      unsigned long currentTime = millis();

      if (currentTime - lastSentTime >= sendInterval) {
        sendToTelegram(data);
        lastData = data;
        lastSentTime = currentTime;
      } else {
        Serial.println("⏳ Waiting before sending next message...");
      }
    }
  }
}

void sendToTelegram(String msg) {
  String message = "📡 Hydroponics Update:\n" + msg;
  bool success = bot.sendMessage(CHAT_ID, message, "");

  if (success) {
    Serial.println("✅ Telegram Sent");
  } else {
    Serial.println("❌ Telegram Failed");
  }
}