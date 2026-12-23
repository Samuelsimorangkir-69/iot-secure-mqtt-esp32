#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include "secrets.h"

// Pin sesuai gambar rangkaian
#define DHTPIN  23
#define DHTTYPE DHT11   // Ubah ke DHT22 jika sensornya warna putih / DHT22
#define LDRPIN  34       // Catatan: jika gagal baca saat WiFi aktif, pindah ke GPIO 34

// Topic MQTT
const char* TOPIC_SUHU   = "iot/parkir/suhu";
const char* TOPIC_LEMBAB = "iot/parkir/kelembaban";
const char* TOPIC_CAHAYA = "iot/parkir/cahaya";

DHT dht(DHTPIN, DHTTYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);

unsigned long lastMsg = 0;

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Menghubungkan ke WiFi: ");
  Serial.println(WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi terhubung! IP ESP32: " + WiFi.localIP().toString());
}

void reconnect() {
  while (!mqtt.connected()) {
    Serial.print("Menghubungkan ke MQTT Broker Privat...");
    String clientId = "ESP32-Sensor-" + String(random(0xffff), HEX);

    if (mqtt.connect(clientId.c_str(), MQTT_USER, MQTT_PASS)) {
      Serial.println(" BERHASIL!");
    } else {
      Serial.print(" GAGAL, rc=");
      Serial.print(mqtt.state());
      Serial.println(" | Coba lagi dalam 5 detik...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LDRPIN, INPUT);

  setup_wifi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqtt.connected()) {
    reconnect();
  }
  mqtt.loop();

  unsigned long now = millis();
  if (now - lastMsg > 2000) {
    lastMsg = now;

    float suhu   = dht.readTemperature();
    float lembab = dht.readHumidity();
    int   cahaya = analogRead(LDRPIN);

    if (isnan(suhu) || isnan(lembab)) {
      Serial.println("Gagal membaca sensor DHT!");
      return;
    }

    String strSuhu   = String(suhu, 1);
    String strLembab = String(lembab, 1);
    String strCahaya = String(cahaya);

    mqtt.publish(TOPIC_SUHU, strSuhu.c_str());
    mqtt.publish(TOPIC_LEMBAB, strLembab.c_str());
    mqtt.publish(TOPIC_CAHAYA, strCahaya.c_str());

    Serial.printf("Publish -> Suhu: %s °C | Lembab: %s %% | Cahaya: %s\n",
                  strSuhu.c_str(), strLembab.c_str(), strCahaya.c_str());
  }
}