/*
  Carrito controlado por voz - ESP32 + L298N
  (Diseño profesional separado en pagina.h)
*/

#include <WiFi.h>
#include <WebServer.h>
#include "PG_WEB.h" // <--- Aquí cargamos todo el diseño y el código web

// ---------- Pines ----------
const int ENA = 12; // Velocidad Motor A (PWM)
const int IN1 = 14; // Dirección Motor A
const int IN2 = 27; // Dirección Motor A
const int IN3 = 26; // Dirección Motor B
const int IN4 = 25; // Dirección Motor B
const int ENB = 33; // Velocidad Motor B (PWM)


// ---------- WiFi ----------
const char* WIFI_SSID = "RedmiNote10S";
const char* WIFI_PASS = "EldjaerRobinson";

// Red de respaldo
const char* AP_SSID = "Carrito_ESP32";
const char* AP_PASS = "12345678";

WebServer server(80);

int velocidad = 200;
unsigned long tiempoGiro = 0;
const unsigned long DURACION_GIRO = 600;
String estado = "detenido";

// ---------- Motores ----------
void aplicarVelocidad(int vA, int vB) {
  analogWrite(ENA, vA);
  analogWrite(ENB, vB);
}

void detener() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  aplicarVelocidad(0, 0);
  estado = "detenido";
}

void adelante() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  aplicarVelocidad(velocidad, velocidad);
  estado = "adelante";
}

void atras() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  aplicarVelocidad(velocidad, velocidad);
  estado = "atras";
}

void izquierda() {
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  aplicarVelocidad(velocidad, velocidad);
  estado = "izquierda";
  tiempoGiro = millis();
}

void derecha() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  aplicarVelocidad(velocidad, velocidad);
  estado = "derecha";
  tiempoGiro = millis();
}

// ---------- Handlers del Servidor ----------
void handleRoot() {
  // Envia el HTML que está guardado en el archivo pagina.h
  server.send_P(200, "text/html", PAGINA);
}

void handleCmd() {
  String c = server.arg("c");
  if (c == "adelante")       adelante();
  else if (c == "atras")     atras();
  else if (c == "izquierda") izquierda();
  else if (c == "derecha")   derecha();
  else if (c == "alto")      detener();
  else if (c == "vel") {
    velocidad = constrain(server.arg("v").toInt(), 0, 255);
    if (estado != "detenido") aplicarVelocidad(velocidad, velocidad);
  }
  
  Serial.println("Comando: " + c + "  vel=" + String(velocidad));
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/plain", estado + " (vel " + String(velocidad) + ")");
}

// ---------- Setup / Loop ----------
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  detener();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando a "); Serial.print(WIFI_SSID);
  
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) {
    delay(500); Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("¡Conectado!");
    Serial.print(">>> Abre en el celular: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("No se pudo conectar. Creando red propia...");
    WiFi.mode(WIFI_AP);
    WiFi.softAP(AP_SSID, AP_PASS);
    Serial.print(">>> Red: "); Serial.print(AP_SSID);
    Serial.print("  Abre: http://"); Serial.println(WiFi.softAPIP());
  }

  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.begin();
}

void loop() {
  server.handleClient();

  // Los giros duran un momento y luego el carrito se detiene
  if ((estado == "izquierda" || estado == "derecha") &&
      millis() - tiempoGiro > DURACION_GIRO) {
    detener();
  }
}