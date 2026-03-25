#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// ===== THINGSBOARD =====
#define TOKEN "aUC70DN4wd3Li1WUUwFs"
#define THINGSBOARD_SERVER "thingsboard.cloud"
#define THINGSBOARD_PORT 1883

// ===== WIFI-a =====
const char* ssid = "OLP";
const char* password = "oteitzaLP";

// ===== PIÑAK =====
const int ldrPin = A0;
const int ledPin = D6;

// ===== BARIABLEAK =====
int ldrValue = 0;

int thresholdOn  = 1000;
int thresholdOff = 1010;

bool ledState = false;

// ===== OBJETUAK =====
WiFiClient espClient;
PubSubClient client(espClient);

// ===== WIFI KONEXIOAK =====
void conectarWiFi() {

  Serial.print("WiFi-ra konektatuta");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Konektatuta");
}

// ===== CONEXION THINGSBOARD =====
void reconnect() {

  while (!client.connected()) {

    Serial.print("ThingsBoardera konektatzen...");

    if (client.connect("NodeMCU", TOKEN, NULL)) {
      Serial.println("Konektatuta");
    } 
    else {
      Serial.print("Error ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {

  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);

  conectarWiFi();

  client.setServer(THINGSBOARD_SERVER, THINGSBOARD_PORT);
}

void loop() {

  if (!client.connected()) {
    reconnect();
  }

  client.loop();

  // ===== LECTURA LDR =====
  ldrValue = analogRead(ldrPin);

  // ENCENDER LED
  if (ldrValue < thresholdOn) {
    ledState = true;
  }

  // APAGAR LED
  if (ldrValue > thresholdOff) {
    ledState = false;
  }

  digitalWrite(ledPin, ledState);

  // ===== CREAR JSON =====
  String payload = "{";
  payload += "\"LDR\":";
  payload += ldrValue;
  payload += ",";
  payload += "\"LED\":";
  payload += ledState;
  payload += "}";

  // ===== ENVIAR A THINGSBOARD =====
  client.publish("v1/devices/me/telemetry", payload.c_str());

  Serial.println(payload);

 delay(200);
}
