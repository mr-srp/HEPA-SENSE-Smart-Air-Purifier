#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Fonts/FreeSansBold9pt7b.h>

// ======================================
// HEPA-SENSE | ESP32-S3 PRO
// ======================================

// GPIO CONFIGURATION
#define OLED_SDA       8
#define OLED_SCL       9

#define DUST_LED       7
#define DUST_ANALOG    4

#define MOSFET_GATE    10

// OLED CONFIGURATION
#define SCREEN_WIDTH   128
#define SCREEN_HEIGHT  64
#define OLED_ADDRESS   0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  -1
);

// BLOWER PWM CONFIGURATION
#define PWM_FREQ       25000
#define PWM_RESOLUTION 8

#define FAN_SPEED      255
#define FAN_PERCENT    100

// PROVISIONAL DEMONSTRATION THRESHOLDS
const float CLEAN_LIMIT  = 0.90;
const float MEDIUM_LIMIT = 1.60;

// SENSOR VARIABLES
int rawADC = 0;

float adcVoltage = 0;
float dustVoltage = 0;
float filteredVoltage = 0;

String airQuality = "CLEAN";
String airDescription = "AIR IS CLEAN";

bool firstReading = true;

// ======================================
// SETUP
// ======================================

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("HEPA-SENSE STARTING...");

  // SENSOR CONFIGURATION
  pinMode(DUST_LED, OUTPUT);
  pinMode(DUST_ANALOG, INPUT);

  digitalWrite(DUST_LED, HIGH);

  analogReadResolution(12);
  analogSetPinAttenuation(DUST_ANALOG, ADC_11db);

  // BLOWER CONFIGURATION
  pinMode(MOSFET_GATE, OUTPUT);
  digitalWrite(MOSFET_GATE, LOW);

  if (!ledcAttach(
        MOSFET_GATE,
        PWM_FREQ,
        PWM_RESOLUTION
      )) {

    Serial.println("PWM ERROR!");

    while (true) {
      delay(100);
    }
  }

  // BLOWER ALWAYS ON AT 100%
  ledcWrite(MOSFET_GATE, FAN_SPEED);

  Serial.println("BLOWER: ON");
  Serial.println("BLOWER SPEED: 100%");

  // OLED CONFIGURATION
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(100000);

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println("OLED ERROR!");

    while (true) {
      delay(100);
    }
  }

  showStartup();

  Serial.println("OLED READY");
  Serial.println("HEPA-SENSE SYSTEM READY");
}

// ======================================
// STARTUP SCREEN
// ======================================

void showStartup() {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Outer border
  display.drawRect(1, 1, 126, 62, SSD1306_WHITE);

  // HEPA-SENSE title - custom font
  display.setFont(&FreeSansBold9pt7b);
  display.setTextSize(1);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(
    "HEPA-SENSE", 0, 0, &x1, &y1, &w, &h
  );

  int x = (128 - w) / 2 - x1;
  int y = 25;

  display.setCursor(x, y);
  display.print("HEPA-SENSE");

  // Restore default font
  display.setFont(NULL);

  // Divider
  display.drawLine(15, 32, 113, 32, SSD1306_WHITE);

  // Subtitle
  display.setCursor(40, 39);
  display.println("SMART AIR");

  display.setCursor(43, 49);
  display.println("PURIFIER");

  display.display();

  delay(1500);
}

// ======================================
// DUST SENSOR READING
// ======================================

float readDustSensor() {

  long total = 0;

  for (int i = 0; i < 8; i++) {

    digitalWrite(DUST_LED, LOW);
    delayMicroseconds(280);

    int reading = analogRead(DUST_ANALOG);

    delayMicroseconds(40);

    digitalWrite(DUST_LED, HIGH);
    delayMicroseconds(9680);

    total += reading;
  }

  rawADC = total / 8;

  adcVoltage = rawADC * (3.3 / 4095.0);

  // 15K / 10K VOLTAGE DIVIDER CORRECTION
  return adcVoltage * 2.5;
}

// ======================================
// AIR QUALITY CLASSIFICATION
// ======================================

void selectAirQuality() {

  if (filteredVoltage < CLEAN_LIMIT) {

    airQuality = "CLEAN";
    airDescription = "AIR IS CLEAN";

  }
  else if (filteredVoltage < MEDIUM_LIMIT) {

    airQuality = "MEDIUM";
    airDescription = "MODERATE DUST";

  }
  else {

    airQuality = "POOR";
    airDescription = "HIGH DUST LEVEL";

  }
}

// ======================================
// OLED DASHBOARD
// ======================================

void drawDashboard() {

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // HEADER
  display.setTextSize(1);

  display.setCursor(2, 1);
  display.println("HEPA-SENSE");

  display.setCursor(91, 1);
  display.println("S3 PRO");

  display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

  // AIR QUALITY
  display.setCursor(3, 17);
  display.println("AIR QUALITY");

  display.setTextSize(2);
  display.setCursor(3, 27);
  display.println(airQuality);

  // DUST VOLTAGE
  display.setTextSize(1);

  display.setCursor(88, 18);
  display.println("DUST");

  display.setTextSize(2);
  display.setCursor(85, 29);
  display.print(filteredVoltage, 1);

  // FAN STATUS
  display.drawLine(0, 49, 127, 49, SSD1306_WHITE);

  display.setTextSize(1);

  display.setCursor(3, 54);
  display.print("FAN ON");

  display.setCursor(78, 54);
  display.print("SPD 100%");

  // FULL-SPEED PROGRESS BAR
  display.drawRect(3, 45, 122, 3, SSD1306_WHITE);
  display.fillRect(4, 46, 120, 1, SSD1306_WHITE);

  display.display();
}

// ======================================
// SERIAL MONITOR
// ======================================

void printSerial() {

  Serial.println("==============================");

  Serial.print("Raw ADC: ");
  Serial.println(rawADC);

  Serial.print("ADC Voltage: ");
  Serial.print(adcVoltage, 3);
  Serial.println(" V");

  Serial.print("Dust Voltage: ");
  Serial.print(filteredVoltage, 3);
  Serial.println(" V");

  Serial.print("Air Quality: ");
  Serial.println(airQuality);

  Serial.print("Air Condition: ");
  Serial.println(airDescription);

  Serial.println("Blower Status: ON");
  Serial.println("Blower Speed: 100%");

  Serial.println("==============================");
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {

  // READ DUST SENSOR
  dustVoltage = readDustSensor();

  // SMOOTHING FILTER
  if (firstReading) {

    filteredVoltage = dustVoltage;
    firstReading = false;

  }
  else {

    filteredVoltage =
      (0.7 * filteredVoltage) +
      (0.3 * dustVoltage);

  }

  // CLASSIFY SURROUNDING AIR
  selectAirQuality();

  // KEEP BLOWER AT FULL SPEED
  ledcWrite(MOSFET_GATE, FAN_SPEED);

  // UPDATE OLED
  drawDashboard();

  // SERIAL MONITOR
  printSerial();

  delay(500);
}
