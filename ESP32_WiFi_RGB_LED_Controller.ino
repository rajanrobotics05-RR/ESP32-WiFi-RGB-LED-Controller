
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

// ---------------- Wi-Fi Settings ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- LED Settings ----------------
#define LED_PIN       5
#define LED_COUNT     30   // Change according to your LED strip
#define LED_BRIGHTNESS 100

Adafruit_NeoPixel strip(
  LED_COUNT,
  LED_PIN,
  NEO_GRB + NEO_KHZ800
);

WebServer server(80);

// Current RGB colour
uint8_t redValue = 255;
uint8_t greenValue = 0;
uint8_t blueValue = 0;
uint8_t brightnessValue = LED_BRIGHTNESS;

// Lighting modes
enum EffectMode {
  SOLID,
  RAINBOW,
  CHASE,
  LED_OFF
};

EffectMode currentMode = SOLID;

unsigned long previousEffectTime = 0;
uint16_t rainbowPosition = 0;
uint16_t chasePosition = 0;

const unsigned long effectInterval = 40;

// ---------------- Web Dashboard ----------------

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics RGB Controller</title>

<style>
body {
  font-family: Arial;
  text-align: center;
  background: #101820;
  color: white;
  margin: 0;
  padding: 20px;
}
.container {
  max-width: 420px;
  margin: auto;
  background: #1e2b38;
  padding: 20px;
  border-radius: 15px;
}
h2 { color: #ff4545; }
input[type=color] {
  width: 100px;
  height: 65px;
  border: none;
  background: transparent;
}
input[type=range] {
  width: 90%;
}
button {
  width: 45%;
  padding: 13px;
  margin: 5px;
  border: none;
  border-radius: 8px;
  background: #ff4545;
  color: white;
  font-size: 15px;
}
button:active {
  background: #b92c2c;
}
p { color: #dddddd; }
.footer {
  font-size: 12px;
  margin-top: 20px;
  color: #aaaaaa;
}
</style>
</head>

<body>
<div class="container">

<h2>RAJAN ROBOTICS</h2>
<h3>Wi-Fi RGB LED Controller</h3>

<p>Select LED Colour</p>
<input type="color" id="colour" value="#ff0000"
onchange="setColour()">

<p>Brightness: <span id="brightnessText">100</span>%</p>
<input type="range" min="0" max="100" value="100"
id="brightness"
oninput="brightnessText.innerText=this.value"
onchange="setBrightness()">

<p>Lighting Effects</p>

<button onclick="setEffect('solid')">SOLID</button>
<button onclick="setEffect('rainbow')">RAINBOW</button>
<button onclick="setEffect('chase')">CHASE</button>
<button onclick="setEffect('off')">OFF</button>

<div class="footer">
Vision to Reality<br>
Rajan Robotics
</div>

</div>

<script>
function setColour() {
  let c = document.getElementById("colour").value;
  let r = parseInt(c.substring(1,3),16);
  let g = parseInt(c.substring(3,5),16);
  let b = parseInt(c.substring(5,7),16);

  fetch(`/color?r=${r}&g=${g}&b=${b}`);
}

function setBrightness() {
  let value = document.getElementById("brightness").value;
  fetch(`/brightness?value=${value}`);
}

function setEffect(mode) {
  fetch(`/effect?mode=${mode}`);
}
</script>

</body>
</html>
)rawliteral";

// ---------------- Rainbow Colour Function ----------------

uint32_t wheel(byte position) {
  position = 255 - position;

  if (position < 85) {
    return strip.Color(
      255 - position * 3,
      0,
      position * 3
    );
  }

  if (position < 170) {
    position -= 85;
    return strip.Color(
      0,
      position * 3,
      255 - position * 3
    );
  }

  position -= 170;

  return strip.Color(
    position * 3,
    255 - position * 3,
    0
  );
}

// ---------------- Solid Colour ----------------

void showSolidColour() {
  uint32_t colour = strip.Color(
    redValue,
    greenValue,
    blueValue
  );

  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, colour);
  }

  strip.show();
}

// ---------------- Rainbow Effect ----------------

void runRainbow() {
  for (int i = 0; i < LED_COUNT; i++) {
    uint8_t position =
      (i * 256 / LED_COUNT + rainbowPosition) & 255;

    strip.setPixelColor(i, wheel(position));
  }

  strip.show();
  rainbowPosition++;
}

// ---------------- Chase Effect ----------------

void runChase() {
  strip.clear();

  strip.setPixelColor(
    chasePosition,
    strip.Color(redValue, greenValue, blueValue)
  );

  strip.show();

  chasePosition++;

  if (chasePosition >= LED_COUNT) {
    chasePosition = 0;
  }
}

// ---------------- Web Server Handlers ----------------

void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

void handleColour() {
  if (server.hasArg("r") &&
      server.hasArg("g") &&
      server.hasArg("b")) {

    redValue = constrain(server.arg("r").toInt(), 0, 255);
    greenValue = constrain(server.arg("g").toInt(), 0, 255);
    blueValue = constrain(server.arg("b").toInt(), 0, 255);

    currentMode = SOLID;
    showSolidColour();

    server.send(200, "text/plain", "Colour updated");
  } else {
    server.send(400, "text/plain", "Missing RGB values");
  }
}

void handleBrightness() {
  if (server.hasArg("value")) {
    brightnessValue =
      constrain(server.arg("value").toInt(), 0, 100);

    strip.setBrightness(
      map(brightnessValue, 0, 100, 0, 255)
    );

    if (currentMode == SOLID) {
      showSolidColour();
    }

    server.send(200, "text/plain", "Brightness updated");
  } else {
    server.send(400, "text/plain", "Missing brightness value");
  }
}

void handleEffect() {
  if (!server.hasArg("mode")) {
    server.send(400, "text/plain", "Missing effect mode");
    return;
  }

  String mode = server.arg("mode");
  mode.toLowerCase();

  if (mode == "solid") {
    currentMode = SOLID;
    showSolidColour();
  }
  else if (mode == "rainbow") {
    currentMode = RAINBOW;
  }
  else if (mode == "chase") {
    currentMode = CHASE;
    chasePosition = 0;
  }
  else if (mode == "off") {
    currentMode = LED_OFF;
    strip.clear();
    strip.show();
  }
  else {
    server.send(400, "text/plain", "Invalid effect");
    return;
  }

  server.send(200, "text/plain", "Effect updated");
}

// ---------------- Setup ----------------

void setup() {
  Serial.begin(115200);

  strip.begin();
  strip.setBrightness(
    map(brightnessValue, 0, 100, 0, 255)
  );
  strip.clear();
  strip.show();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Rajan Robotics RGB Controller");
  Serial.print("Wi-Fi SSID: ");
  Serial.println(ssid);
  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/color", handleColour);
  server.on("/brightness", handleBrightness);
  server.on("/effect", handleEffect);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------

void loop() {
  server.handleClient();

  unsigned long currentTime = millis();

  if (currentTime - previousEffectTime >= effectInterval) {
    previousEffectTime = currentTime;

    switch (currentMode) {
      case SOLID:
        // Solid colour is updated when requested.
        break;

      case RAINBOW:
        runRainbow();
        break;

      case CHASE:
        runChase();
        break;

      case LED_OFF:
        // LEDs remain OFF.
        break;
    }
  }
}
