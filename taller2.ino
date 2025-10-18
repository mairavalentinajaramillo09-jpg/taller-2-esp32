/**
 * @file esp32c3mini
 * @brief Aplicación web para controlar LEDs con ESP32-C3mini.
 * 
 * Autor: Mayra Valentina Ramírez Jaramillo
 * Fecha: Octubre 2025
 */

// ====== Librerías ======
#include <WiFi.h>
#include <WebServer.h>

// ====== Configuración de red ======
const char *wifi_ssid = "SARAY";
const char *wifi_password = "Valentina22";
const int server_port = 80;

// ====== acceso web ======
const char *web_user = "Mayra";
const char *web_pass = "1234";

// ====== Pines de salida ======
const int LED1_PIN = 4;  // LED verde
const int LED2_PIN = 5;  // LED azul

// ====== servidor web ======
WebServer myserver(server_port);

/**
 * @brief 
 */
bool checkAuth() {
  if (!myserver.authenticate(web_user, web_pass)) {
    myserver.requestAuthentication();
    return false;
  }
  return true;
}

/**
 * @brief Página principal 
 */
void handleRoot() {
  if (!checkAuth()) return;

  String led1_state = digitalRead(LED1_PIN) ? "ENCENDIDO" : "APAGADO";
  String led2_state = digitalRead(LED2_PIN) ? "ENCENDIDO" : "APAGADO";

  String content =
      "<html>"
      "<head>"
      "<title>Control de LEDs - ESP32-C3</title>"
      "<style>"
      "body {"
      "  font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;"
      "  text-align: center;"
      "  color: white;"
      "  background: #f7c6ee;"  // 
      "  margin: 0; padding: 0;"
      "}"
      "h1 { color: #004aad; text-shadow: 2px 2px 4px #000; margin-top: 40px; }"
      "button {"
      "  font-size: 18px;"
      "  margin: 10px;"
      "  padding: 12px 28px;"
      "  border-radius: 12px;"
      "  border: none;"
      "  cursor: pointer;"
      "  transition: transform 0.2s, background-color 0.3s;"
      "  box-shadow: 2px 2px 8px rgba(0,0,0,0.3);"
      "}"
      "button:hover { transform: scale(1.1); }"
      ".on { background-color: #4CAF50; color: white; }"
      ".off { background-color: #f44336; color: white; }"
      "hr { width: 80%; border: 1px solid rgba(0,0,0,0.1); margin: 30px auto; }"
      "p { font-size: 20px; }"
      "</style>"
      "</head>"
      "<body>"
      "<h1>Control de LEDs - ESP32-C3mini</h1>"
      "<p>LED Verde (Pin 4) está: <b>" + led1_state + "</b></p>"
      "<a href=\"/led1/on\"><button class='on'>Encender LED Verde</button></a>"
      "<a href=\"/led1/off\"><button class='off'>Apagar LED Verde</button></a>"
      "<p>LED Azul (Pin 5) está: <b>" + led2_state + "</b></p>"
      "<a href=\"/led2/on\"><button class='on'>Encender LED Azul</button></a>"
      "<a href=\"/led2/off\"><button class='off'>Apagar LED Azul</button></a>"
      "<hr>"
      "</body>"
      "</html>";

  myserver.send(200, "text/html", content);
}

/**
 * @brief Controladores de LEDs
 */
void handleLED1On() {
  if (!checkAuth()) return;
  digitalWrite(LED1_PIN, HIGH);
  handleRoot();
}

void handleLED1Off() {
  if (!checkAuth()) return;
  digitalWrite(LED1_PIN, LOW);
  handleRoot();
}

void handleLED2On() {
  if (!checkAuth()) return;
  digitalWrite(LED2_PIN, HIGH);
  handleRoot();
}

void handleLED2Off() {
  if (!checkAuth()) return;
  digitalWrite(LED2_PIN, LOW);
  handleRoot();
}

/**
 * @brief Página 404
 */
void handleNotFound() {
  if (!checkAuth()) return;
  myserver.send(404, "text/html", "<h1>Error 404 - No encontrado</h1>");
}

/**
 * @brief Configuración inicial
 */
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\nIniciando ESP32-C3mini...");

  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);

  WiFi.begin(wifi_ssid, wifi_password);
  Serial.print("Conectando a WiFi");

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    if (++intentos > 20) {
      Serial.println("\n❌ No se pudo conectar al WiFi. Reiniciando...");
      ESP.restart();
    }
  }

  Serial.println("\n✅ Conectado al WiFi.");
  Serial.print("IP local: ");
  Serial.println(WiFi.localIP());

  myserver.on("/", handleRoot);
  myserver.on("/led1/on", handleLED1On);
  myserver.on("/led1/off", handleLED1Off);
  myserver.on("/led2/on", handleLED2On);
  myserver.on("/led2/off", handleLED2Off);
  myserver.onNotFound(handleNotFound);

  myserver.begin();
  Serial.println("✅ Servidor iniciado. Abre la IP en tu navegador.");
}

/**
 * @brief Bucle principal
 */
void loop() {
  myserver.handleClient();
  delay(50);
}
