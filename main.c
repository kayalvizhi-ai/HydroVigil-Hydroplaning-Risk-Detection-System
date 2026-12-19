
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// ESP32 Pin Configuration
#define RAIN_SENSOR 34
#define TRIG_PIN 26
#define ECHO_PIN 27

#define RED_LED 32
#define GREEN_LED 33
#define BUZZER 25

// Threshold values
#define RAIN_THRESHOLD 2500
#define SAFE_DISTANCE 5.0

float distance;
int rainValue;

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2;
}

void showMessage(String status, String detail) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(15, 5);
  display.println(status);

  display.setTextSize(1);
  display.setCursor(5, 38);
  display.println(detail);

  display.display();
}

void setup() {
  Serial.begin(115200);

  pinMode(RAIN_SENSOR, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(BUZZER, LOW);

  Wire.begin(21, 22);

  if (!display.begin(
      SSD1306_SWITCHCAPVCC,
      OLED_ADDRESS)) {
    Serial.println("OLED initialization failed");
    while (true);
  }

  showMessage("HYDROVIGIL", "System Starting");
  delay(2000);
}

void loop() {
  rainValue = analogRead(RAIN_SENSOR);
  distance = getDistance();

  bool rainDetected = rainValue < RAIN_THRESHOLD;

  // Hazard condition
  bool hazard = rainDetected ||
                (distance > 0 && distance < SAFE_DISTANCE);

  Serial.print("Rain: ");
  Serial.print(rainValue);

  Serial.print(" | Distance: ");
  Serial.println(distance);

  if (hazard) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);

    if (rainDetected) {
      showMessage("WARNING", "Rain Detected!");
    } else {
      showMessage("WARNING", "Obstacle Nearby!");
    }
  }
  else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);

    showMessage("SAFE", "No Hazard Detected");
  }

  delay(300);
}
