/*
==================== WIRING (IMPORTANT) ====================

ESP32 → SKR Mini E3 V3.0 (UART connection)

ESP32 GPIO17 (TX2) → SKR RX
ESP32 GPIO16 (RX2) ← SKR TX
ESP32 GND          ↔ SKR GND

SKR must be powered via USB or PSU
DO NOT connect 5V directly from SKR to ESP32 unless required

============================================================
*/

#include <WiFi.h>
#include <WebServer.h>

HardwareSerial printer(2);
WebServer server(80);

// WiFi AP
const char* ssid = "ESP32-SKR";
const char* password = "12345678";

// Persistent log buffer (IMPORTANT FIX)
String logData = "";

// HTML PAGE
String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 SKR Terminal</title>
  <style>
    body { font-family: Arial; padding: 10px; }
    #out { background: #000; color: #0f0; padding: 10px; height: 300px; overflow-y: scroll; }
    input { width: 300px; }
  </style>
</head>
<body>

<h2>ESP32 → SKR Terminal</h2>

<input id="cmd" placeholder="Enter G-code">
<button onclick="send()">Send</button>

<pre id="out"></pre>

<script>
function send(){
  let cmd = document.getElementById("cmd").value;
  fetch("/send?cmd=" + encodeURIComponent(cmd));
}

setInterval(()=>{
  fetch("/read")
  .then(r => r.text())
  .then(t => {
    if(t.length > 0){
      document.getElementById("out").innerText = t;
    }
  });
}, 500);
</script>

</body>
</html>
)rawliteral";

// Handle root page
void handleRoot() {
  server.send(200, "text/html", page);
}

// Send command to SKR
void handleSend() {
  String cmd = server.arg("cmd");

  printer.print(cmd);
  printer.print("\r\n");

  logData += ">> " + cmd + "\n";

  server.send(200, "text/plain", "OK");
}

// Read response from SKR (FIXED PERSISTENT LOG)
void handleRead() {

  while (printer.available()) {
    char c = printer.read();
    logData += c;

    // prevent memory overflow
    if (logData.length() > 3000) {
      logData = logData.substring(logData.length() - 2000);
    }
  }

  server.send(200, "text/plain", logData);
}

void setup() {
  Serial.begin(115200);

  // UART to SKR (RX2=16, TX2=17)
  printer.begin(115200, SERIAL_8N1, 16, 17);

  // Start WiFi AP
  WiFi.softAP(ssid, password);

  server.on("/", handleRoot);
  server.on("/send", handleSend);
  server.on("/read", handleRead);

  server.begin();

  Serial.println("Web Terminal Ready");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  server.handleClient();
}