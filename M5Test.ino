#if defined(ARDUINO_AVR_UNO)
constexpr char deviceName[] = "Arduino UNO R3";
#elif defined(ARDUINO_UNOR4_MINIMA)
constexpr char deviceName[] = "Arduino UNO R4 Minima";
#elif defined(ARDUINO_UNOR4_WIFI)
constexpr char deviceName[] = "Arduino UNO R4 WiFi";
#elif defined(ARDUINO_BOARD)
constexpr char deviceName[] = ARDUINO_BOARD;
#else
constexpr char deviceName[] = "Arduino-compatible";
#endif

constexpr int sliderMax = 4095;
constexpr int sliderStep = 41;
constexpr unsigned long sampleInterval = 20;
constexpr unsigned long deviceInterval = 1000;

int sliderValue = 0;
int direction = 1;
unsigned long lastDeviceReport = 0;

void setup() {
  Serial.begin(115200);
}

void loop() {
  // Report the configured board periodically for newly connected browsers.
  unsigned long now = millis();
  if (now - lastDeviceReport >= deviceInterval) {
    Serial.print(F("[\"device\",\""));
    Serial.print(deviceName);
    Serial.println(F("\"]"));
    lastDeviceReport = now;
  }

  // Emit a SimpleWebSerial-compatible slider event.
  Serial.print(F("[\"slider\","));
  Serial.print(sliderValue);
  Serial.println(']');

  sliderValue += direction * sliderStep;
  if (sliderValue >= sliderMax) {
    sliderValue = sliderMax;
    direction = -1;
  } else if (sliderValue <= 0) {
    sliderValue = 0;
    direction = 1;
  }

  delay(sampleInterval);
}
