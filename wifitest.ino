#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ESP32Servo.h>

// WiFi credentials
const char* ssid = "11";
const char* password = "88888888";

// Servo configuration
const int SERVO_PIN = 18;
Servo myServo;

// Create WebSocket server on port 81
WebSocketsServer webSocket = WebSocketsServer(81);

// ----- FUNCTION: Print WiFi Details -----
void printWiFiStatus() {
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("====================================");
    Serial.println("📶 WIFI STATUS: CONNECTED");
    Serial.print("🌐 IP Address: ");
    Serial.println(WiFi.localIP());
    Serial.print("📡 Connected to: ");
    Serial.println(ssid);
    Serial.println("====================================");
  } else {
    Serial.println("❌ WIFI STATUS: NOT CONNECTED");
  }
}

void webSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  switch(type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected!\n", num);
      break;

    case WStype_CONNECTED: {
        IPAddress ip = webSocket.remoteIP(num);
        Serial.printf("[%u] Connected from %d.%d.%d.%d\n", num, ip[0], ip[1], ip[2], ip[3]);
      }
      break;

    case WStype_TEXT: {
      Serial.printf("[%u] Received message: %s\n", num, payload);

      String message = String((char*)payload);
      message.toLowerCase();
      message.trim();

      if (message == "servo open" || message == "open") {
        myServo.write(90);
        webSocket.sendTXT(num, "Servo is now OPEN");
      }
      else if (message == "servo close" || message == "close") {
        myServo.write(0);
        webSocket.sendTXT(num, "Servo is now CLOSED");
      }
      else if (message == "servo middle" || message == "middle") {
        myServo.write(45);
        webSocket.sendTXT(num, "Servo at MIDDLE position");
      }
      else if (message.startsWith("servo ")) {
        int angle = message.substring(6).toInt();
        if (angle >= 0 && angle <= 180) {
          myServo.write(angle);
          webSocket.sendTXT(num, "Servo moved to " + String(angle) + "°");
        } else {
          webSocket.sendTXT(num, "Invalid angle! Use 0-180");
        }
      }
      else {
        webSocket.sendTXT(num, "Message received!");
      }
    }
    break;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nStarting ESP32...");

  // Attach servo
  myServo.attach(SERVO_PIN);
  myServo.write(0);

  // Connect WiFi
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(400);
  }

  Serial.println("\n\n✅ WIFI CONNECTED SUCCESSFULLY!");
  printWiFiStatus();       // <<< prints IP clearly
  Serial.println("Copy the IP address above and enter in your phone.");

  // Start WebSocket
  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
  Serial.println("WebSocket server started on port 81\n");
}

void loop() {
  webSocket.loop();

  // Automatically reconnect WiFi if disconnected
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("❌ Lost WiFi! Reconnecting...");
    WiFi.reconnect();
    delay(1000);
  }

  // Print IP every 10 seconds
  static unsigned long last = 0;
  if (millis() - last > 8000) {
    last = millis();
    printWiFiStatus();
  }
}
