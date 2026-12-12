#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "BHARATH";
const char* password = "1234567890";

WebServer server(80);

int ledPin = 2;
bool blinkEnable = false;

void handleRoot() {
  String page = "<h2>ESP32 WiFi LED Blink</h2>";
  page += "<a href='/start'><button>Start Blink</button></a><br><br>";
  page += "<a href='/stop'><button>Stop Blink</button></a>";
  server.send(200, "text/html", page);
}

void handleStart() {
  blinkEnable = true;
  server.send(200, "text/html", "Blinking Started <br><a href='/'>Back</a>");
}

void handleStop() {
  blinkEnable = false;
  digitalWrite(ledPin, LOW);
  server.send(200, "text/html", "Blinking Stopped <br><a href='/'>Back</a>");
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("Open this IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/start", handleStart);
  server.on("/stop", handleStop);
  server.begin();
}

void loop() {
  server.handleClient();

  if (blinkEnable) {
    digitalWrite(ledPin, HIGH);
    delay(300);
    digitalWrite(ledPin, LOW);
    delay(300);
  }
}

