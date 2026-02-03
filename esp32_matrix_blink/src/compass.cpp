#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include <SensorQMI8658.hpp>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

// Matrix Configuration
#define PIN_MATRIX  14
#define NUMPIXELS   64 
Adafruit_NeoPixel pixels(NUMPIXELS, PIN_MATRIX, NEO_RGB + NEO_KHZ800);

// WiFi & Server
const char* ssid = "Simmmm:)";
const char* password = "sim10111001";
AsyncWebServer server(80);

SensorQMI8658 qmi;
bool hasIMU = false;
float currentHeading = 0.0;
unsigned long lastUpdate = 0;

// HTML Dashboard
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>ESP32 Compass</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial; text-align: center; background-color: #222; color: white; margin: 0; padding-top: 50px;}
    h1 { font-size: 3rem; margin-bottom: 10px; }
    #heading { font-size: 8rem; font-weight: bold; color: #4CAF50; }
    .card { background-color: #333; max-width: 400px; margin: auto; padding: 40px; border-radius: 15px; box-shadow: 0 4px 8px 0 rgba(0,0,0,0.2); }
  </style>
</head>
<body>
  <div class="card">
    <h1>Heading</h1>
    <div id="heading">--</div>
    <p>Degrees</p>
  </div>
<script>
setInterval(function() {
  var xhr = new XMLHttpRequest();
  xhr.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      document.getElementById("heading").innerHTML = Math.round(this.responseText);
    }
  };
  xhr.open("GET", "/heading", true);
  xhr.send();
}, 200);
</script>
</body>
</html>
)rawliteral";

// Function to map heading to 8x8 Matrix Direction
void drawLine(int x0, int y0, int x1, int y1, uint32_t color) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy, e2;
  while (true) {
    if (x0 >= 0 && x0 < 8 && y0 >= 0 && y0 < 8) {
        pixels.setPixelColor(y0 * 8 + x0, color); 
    }
    if (x0 == x1 && y0 == y1) break;
    e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

void displayDirection(float heading) {
  pixels.clear();
  int cx = 3, cy = 3;
  // Heading 0 -> North (Up) (Red)
  // User Map: N=Up, E=Right, S=Down, W=Left
  // Formula: Heading - 90
  float angleRad = (heading - 90.0) * PI / 180.0;
  
  int tx = round(cx + 4 * cos(angleRad));
  int ty = round(cy - 4 * sin(angleRad)); 
  int bx = round(cx - 2 * cos(angleRad));
  int by = round(cy + 2 * sin(angleRad));

  drawLine(cx, cy, tx, ty, pixels.Color(255, 0, 0)); // Red North
  drawLine(cx, cy, bx, by, pixels.Color(0, 0, 255)); // Blue South
  pixels.setPixelColor(cy * 8 + cx, pixels.Color(0, 255, 0)); // Green Center
  pixels.show();
}

void setup() {
  Serial.begin(115200);
  delay(3000); 

  pixels.begin();
  pixels.setBrightness(20);
  pixels.show(); 

  Serial.println("--- Starting Compass Setup ---");

  // WiFi Connect
  Serial.print("Connecting to WiFi");
  WiFi.begin(ssid, password);
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    Serial.print(".");
    retry++;
  }
  Serial.println("");
  if (WiFi.status() == WL_CONNECTED) {
      Serial.print("IP Address: ");
      Serial.println(WiFi.localIP());
  } else {
      Serial.println("WiFi Failed! Continuing offline...");
  }

  // Web Server
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", index_html);
  });
  
  server.on("/heading", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", String((int)currentHeading));
  });
  
  server.begin();

  // IMU Config
  if (qmi.begin(Wire, QMI8658_L_SLAVE_ADDRESS, 11, 12)) {
      Serial.println("QMI8658 Found on Pins 11/12!");
      hasIMU = true;
  } else if (qmi.begin(Wire, QMI8658_L_SLAVE_ADDRESS, 42, 41)) {
      Serial.println("QMI8658 Found on Pins 42/41!");
      hasIMU = true;
  } else {
      Serial.println("No IMU Found. Check Wiring.");
      Wire.begin(11, 12);
  }

  if (hasIMU) {
      qmi.configAccelerometer(SensorQMI8658::ACC_RANGE_4G, SensorQMI8658::ACC_ODR_125Hz, SensorQMI8658::LPF_MODE_0);
      qmi.configGyroscope(SensorQMI8658::GYR_RANGE_1024DPS, SensorQMI8658::GYR_ODR_112_1Hz, SensorQMI8658::LPF_MODE_3);
      qmi.enableGyroscope();
      qmi.enableAccelerometer();
  }
  
  lastUpdate = millis();
}

void loop() {
  if (hasIMU) {
    if (qmi.getDataReady()) {
        float ax, ay, az;
        float gx, gy, gz; 
        
        if (qmi.getAccelerometer(ax, ay, az)) {}
        
        if (qmi.getGyroscope(gx, gy, gz)) {
            unsigned long now = millis();
            float dt = (now - lastUpdate) / 1000.0;
            lastUpdate = now;
            
            float dz = gz * dt;
            if (abs(gz) > 1.0) currentHeading -= dz; 
            
            if (currentHeading < 0) currentHeading += 360;
            if (currentHeading >= 360) currentHeading -= 360;
            
            displayDirection(currentHeading);
        }
    }
  } else {
    // Error Blink
    pixels.fill(pixels.Color(10, 0, 0)); pixels.show(); delay(200);
    pixels.clear(); pixels.show(); delay(200);
  }
}
