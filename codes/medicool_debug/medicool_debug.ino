/*
 ==============================================================================
  MediCool – Pure Manual Debug & Calibration Firmware (ESP32)
  Project: MediCool (Portable Medicine Cooling System)
  Tinkerers' Lab / Vishwakarma Awards
 ==============================================================================
  FEATURES:
  • 100% MANUAL CONTROL ONLY — NO automatic thermostat, NO upper/lower temp
    auto turn-off, NO low-battery auto turn-off. Everything stays at the exact
    PWM / ON-OFF state you set until you change it.
  • Independent PWM & ON/OFF control over Serial (115200 baud) for:
      - Peltier (GPIO 25, 30 kHz, 255 -> 100% solid DC)
      - Hot Fan (GPIO 26, 25 kHz, 255 -> 100% solid DC)
      - Cold Fan (GPIO 27, 25 kHz, 255 -> 100% solid DC)
  • Live OLED Display (128x64 I2C) + Serial temperature, voltage & switch debug.
 ==============================================================================
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// ==============================================================================
// 1. PIN DEFINITIONS
// ==============================================================================
#define PIN_PELTIER_PWM    25  // Peltier MOSFET Q1 Gate
#define PIN_HOT_FAN_PWM    26  // Hot Blower MOSFET Q2 Gate
#define PIN_COLD_FAN_PWM   27  // Cold Blower MOSFET Q3 Gate
#define PIN_ONEWIRE_BUS     4  // 3x DS18B20 1-Wire Data
#define PIN_OLED_SDA       21  // OLED SDA
#define PIN_OLED_SCL       22  // OLED SCL
#define PIN_BTN_UP         18  // Switch 1 (Active-LOW)
#define PIN_BTN_DOWN       19  // Switch 2 (Active-LOW)
#define PIN_BTN_MODE       23  // Switch 3 (Active-LOW)
#define PIN_VIN_SENSE      34  // 20V PD Divider (100k / 15k)
#define PIN_VBAT_SENSE     35  // Battery Divider (100k / 22k)

// PWM Settings
#define PELTIER_PWM_FREQ   30000
#define FAN_PWM_FREQ       25000
#define PWM_RESOLUTION     8
#define CH_PELTIER         0
#define CH_HOT_FAN         1
#define CH_COLD_FAN        2

// OLED Settings
#define SCREEN_WIDTH       128
#define SCREEN_HEIGHT      64
#define OLED_RESET         -1
#define SCREEN_ADDRESS     0x3C

// ==============================================================================
// 2. OBJECTS & STATE
// ==============================================================================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
OneWire oneWire(PIN_ONEWIRE_BUS);
DallasTemperature sensors(&oneWire);

// Manual PWM Duties (0 - 255). Start safely OFF at boot.
uint8_t peltierDuty = 0;
uint8_t hotFanDuty  = 0;
uint8_t coldFanDuty = 0;

// Sensor Readings
float tempTop      = 0.0f;
float tempBottom   = 0.0f;
float tempHeatsink = 0.0f;
float tempAvg      = 0.0f;
int   probeCount   = 0;

float inputVoltage   = 0.0f;
float batteryVoltage = 0.0f;
int   batteryPercent = 0;
uint32_t rawVin      = 0;
uint32_t rawVbat     = 0;

bool serialPrintEnabled = true;
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL_MS = 1000;

// ==============================================================================
// 3. HARDWARE PWM HELPER (255 -> 256 FOR TRUE 100% SOLID DC)
// ==============================================================================
void setPWM(uint8_t channel, uint8_t pin, uint8_t duty) {
  uint32_t outVal = (duty >= 255) ? 256 : duty;
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcWrite(pin, outVal);
#else
  ledcWrite(channel, outVal);
#endif
}

void applyOutputs() {
  setPWM(CH_PELTIER,  PIN_PELTIER_PWM,  peltierDuty);
  setPWM(CH_HOT_FAN,  PIN_HOT_FAN_PWM,  hotFanDuty);
  setPWM(CH_COLD_FAN, PIN_COLD_FAN_PWM, coldFanDuty);
}

void initPWM() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  ledcAttach(PIN_PELTIER_PWM,  PELTIER_PWM_FREQ, PWM_RESOLUTION);
  ledcAttach(PIN_HOT_FAN_PWM,  FAN_PWM_FREQ,     PWM_RESOLUTION);
  ledcAttach(PIN_COLD_FAN_PWM, FAN_PWM_FREQ,     PWM_RESOLUTION);
#else
  ledcSetup(CH_PELTIER,  PELTIER_PWM_FREQ, PWM_RESOLUTION);
  ledcAttachPin(PIN_PELTIER_PWM,  CH_PELTIER);
  ledcSetup(CH_HOT_FAN,  FAN_PWM_FREQ,     PWM_RESOLUTION);
  ledcAttachPin(PIN_HOT_FAN_PWM,  CH_HOT_FAN);
  ledcSetup(CH_COLD_FAN, FAN_PWM_FREQ,     PWM_RESOLUTION);
  ledcAttachPin(PIN_COLD_FAN_PWM, CH_COLD_FAN);
#endif
  applyOutputs();
}

// ==============================================================================
// 4. SENSORS (TEMPERATURES + VOLTAGES)
// ==============================================================================
void readAllSensors() {
  // 16-sample averaged ADC reads
  uint32_t sumVin = 0, sumVbat = 0;
  for (int i = 0; i < 16; i++) {
    sumVin  += analogRead(PIN_VIN_SENSE);
    sumVbat += analogRead(PIN_VBAT_SENSE);
  }
  rawVin  = sumVin / 16;
  rawVbat = sumVbat / 16;

  inputVoltage   = (rawVin / 4095.0f) * 3.3f * ((100.0f + 15.0f) / 15.0f);
  batteryVoltage = (rawVbat / 4095.0f) * 3.3f * ((100.0f + 22.0f) / 22.0f);

  if (batteryVoltage <= 10.0f)      batteryPercent = 0;
  else if (batteryVoltage >= 12.55f) batteryPercent = 100;
  else batteryPercent = (int)(((batteryVoltage - 10.0f) / 2.55f) * 100.0f);
  batteryPercent = constrain(batteryPercent, 0, 100);

  // DS18B20 Temperatures
  probeCount = sensors.getDeviceCount();
  sensors.requestTemperatures();
  float t0 = sensors.getTempCByIndex(0);
  float t1 = sensors.getTempCByIndex(1);
  float t2 = sensors.getTempCByIndex(2);

  tempTop      = (t0 > -100.0f && t0 < 125.0f) ? t0 : -99.9f;
  tempBottom   = (t1 > -100.0f && t1 < 125.0f) ? t1 : -99.9f;
  tempHeatsink = (t2 > -100.0f && t2 < 125.0f) ? t2 : -99.9f;

  if (tempTop > -90.0f && tempBottom > -90.0f) {
    tempAvg = (tempTop + tempBottom) / 2.0f;
  } else if (tempTop > -90.0f) {
    tempAvg = tempTop;
  } else {
    tempAvg = -99.9f;
  }
}

// ==============================================================================
// 5. OLED DISPLAY
// ==============================================================================
void updateOLED() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  // Top Bar
  display.setCursor(0, 0);
  display.print("DEBUG MANUAL");
  display.setCursor(78, 0);
  if (inputVoltage >= 15.0f) {
    display.printf("CHG:%3d%%", batteryPercent);
  } else {
    display.printf("BAT:%3d%%", batteryPercent);
  }
  display.drawLine(0, 9, 127, 9, SSD1306_WHITE);

  // Temperatures
  display.setCursor(0, 12);
  display.printf("In:%.1fC  Out:%.1fC", tempAvg, tempHeatsink);

  display.setCursor(0, 22);
  display.printf("T:%.1f B:%.1f (N:%d)", tempTop, tempBottom, probeCount);

  // Manual PWM Outputs
  display.drawLine(0, 32, 127, 32, SSD1306_WHITE);

  display.setCursor(0, 35);
  display.printf("TEC : %s %3d (%3d%%)", (peltierDuty > 0) ? "ON " : "OFF", peltierDuty, (peltierDuty * 100) / 255);

  display.setCursor(0, 45);
  display.printf("HotF: %s %3d (%3d%%)", (hotFanDuty > 0) ? "ON " : "OFF", hotFanDuty, (hotFanDuty * 100) / 255);

  display.setCursor(0, 55);
  display.printf("CldF: %s %3d (%3d%%)", (coldFanDuty > 0) ? "ON " : "OFF", coldFanDuty, (coldFanDuty * 100) / 255);

  display.display();
}

// ==============================================================================
// 6. SERIAL DEBUG OUTPUT & COMMAND PARSER
// ==============================================================================
void printHelp() {
  Serial.println(F("\n========== MediCool Manual Debug Commands =========="));
  Serial.println(F("  p on / p off / p <0-255|%>  : Peltier ON(100%), OFF, or PWM"));
  Serial.println(F("  f on / f off / f <0-255|%>  : Hot Fan ON(100%), OFF, or PWM (alias 'h')"));
  Serial.println(F("  g on / g off / g <0-255|%>  : Cold Fan ON(100%), OFF, or PWM (alias 'c')"));
  Serial.println(F("  all on  / all off           : Turn ALL ON (255) or ALL OFF (0)"));
  Serial.println(F("  d 1     / d 0               : Live 1s Serial debug ON / OFF"));
  Serial.println(F("  help                        : Show this command list"));
  Serial.println(F("====================================================\n"));
}

uint8_t parsePwmValue(String arg) {
  arg.trim();
  if (arg == "on")  return 255;
  if (arg == "off") return 0;
  if (arg.endsWith("%")) {
    arg.remove(arg.length() - 1);
    int pct = constrain(arg.toInt(), 0, 100);
    return (uint8_t)map(pct, 0, 100, 0, 255);
  }
  return (uint8_t)constrain(arg.toInt(), 0, 255);
}

void printSerialStatus() {
  int swU = (digitalRead(PIN_BTN_UP) == LOW) ? 1 : 0;
  int swD = (digitalRead(PIN_BTN_DOWN) == LOW) ? 1 : 0;
  int swM = (digitalRead(PIN_BTN_MODE) == LOW) ? 1 : 0;

  Serial.printf(
    "[DBG] Probes:%d | Top:%.1fC Bot:%.1fC Avg:%.1fC Out/HS:%.1fC | TEC:%u(%d%%) HotFan:%u(%d%%) ColdFan:%u(%d%%) | Vin:%lu(%.2fV) Vbat:%lu(%.2fV %d%%) | SW[U:%d D:%d M:%d]\n",
    probeCount, tempTop, tempBottom, tempAvg, tempHeatsink,
    peltierDuty, (peltierDuty * 100) / 255,
    hotFanDuty,  (hotFanDuty * 100) / 255,
    coldFanDuty, (coldFanDuty * 100) / 255,
    (unsigned long)rawVin, inputVoltage,
    (unsigned long)rawVbat, batteryVoltage, batteryPercent,
    swU, swD, swM
  );
}

void handleSerialCommands() {
  if (!Serial.available()) return;
  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toLowerCase();
  if (cmd.length() == 0) return;

  if (cmd == "help" || cmd == "?") {
    printHelp();
    return;
  }

  if (cmd == "all on") {
    peltierDuty = 255;
    hotFanDuty  = 255;
    coldFanDuty = 255;
    applyOutputs();
    Serial.println(F("[CMD] ALL ON -> Peltier=255, HotFan=255, ColdFan=255"));
  } else if (cmd == "all off" || cmd == "off") {
    peltierDuty = 0;
    hotFanDuty  = 0;
    coldFanDuty = 0;
    applyOutputs();
    Serial.println(F("[CMD] ALL OFF -> Peltier=0, HotFan=0, ColdFan=0"));
  } else if (cmd == "d1" || cmd == "d 1") {
    serialPrintEnabled = true;
    Serial.println(F("[CMD] Serial Debug Print -> ON"));
  } else if (cmd == "d0" || cmd == "d 0") {
    serialPrintEnabled = false;
    Serial.println(F("[CMD] Serial Debug Print -> OFF"));
  } else if (cmd.startsWith("p")) {
    peltierDuty = parsePwmValue(cmd.substring(1));
    applyOutputs();
    Serial.printf("[CMD] Peltier -> %s (%u / 255, %u%%)\n",
                  (peltierDuty > 0) ? "ON" : "OFF", peltierDuty, (peltierDuty * 100) / 255);
  } else if (cmd.startsWith("f") || cmd.startsWith("h")) {
    hotFanDuty = parsePwmValue(cmd.substring(1));
    applyOutputs();
    Serial.printf("[CMD] Hot Fan -> %s (%u / 255, %u%%)\n",
                  (hotFanDuty > 0) ? "ON" : "OFF", hotFanDuty, (hotFanDuty * 100) / 255);
  } else if (cmd.startsWith("g") || cmd.startsWith("c")) {
    coldFanDuty = parsePwmValue(cmd.substring(1));
    applyOutputs();
    Serial.printf("[CMD] Cold Fan -> %s (%u / 255, %u%%)\n",
                  (coldFanDuty > 0) ? "ON" : "OFF", coldFanDuty, (coldFanDuty * 100) / 255);
  } else {
    Serial.println(F("[CMD] Unknown command. Type 'help' for list."));
  }
  updateOLED();
}

// ==============================================================================
// 7. SETUP & MAIN LOOP
// ==============================================================================
void setup() {
  Serial.begin(115200);
  delay(400);

  pinMode(PIN_BTN_UP,     INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN,   INPUT_PULLUP);
  pinMode(PIN_BTN_MODE,   INPUT_PULLUP);
  pinMode(PIN_VIN_SENSE,  INPUT);
  pinMode(PIN_VBAT_SENSE, INPUT);

  initPWM();

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("[OLED] SSD1306 init failed (check SDA=21, SCL=22)"));
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(10, 20);
    display.println("MediCool DEBUG MODE");
    display.setCursor(10, 34);
    display.println("100% Manual Control");
    display.display();
    delay(800);
  }

  sensors.begin();
  printHelp();
}

void loop() {
  handleSerialCommands();

  unsigned long now = millis();
  if (now - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = now;
    readAllSensors();
    updateOLED();
    if (serialPrintEnabled) {
      printSerialStatus();
    }
  }
}
