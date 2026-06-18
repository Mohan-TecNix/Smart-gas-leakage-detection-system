#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// OLED Setup
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pins
#define GAS_PIN 34
#define LED_PIN 26
#define BUZZER_PIN 25

// Threshold
int threshold = 2000;

// Warning Icon
void drawWarningIcon() {
  display.drawTriangle(100, 10, 80, 50, 120, 50, WHITE);
  display.fillRect(98, 20, 4, 15, WHITE);
  display.fillCircle(100, 40, 2, WHITE);
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Failed!");
    while (true);
  }

  // Startup Screen
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 20);
  display.println("Gas");
  display.println("Monitor");
  display.display();

  delay(2000);
}

void loop() {

  int gasValue = analogRead(GAS_PIN);

  bool gasAlert = gasValue > threshold;

  digitalWrite(LED_PIN, gasAlert);
  digitalWrite(BUZZER_PIN, gasAlert);

  display.clearDisplay();

  // Title
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART GAS MONITOR");

  // Gas Value
  display.setCursor(0, 15);
  display.print("Value: ");
  display.println(gasValue);

  // Bar Graph
  int barWidth = map(gasValue, 0, 4095, 0, 120);
  display.drawRect(0, 30, 120, 10, WHITE);
  display.fillRect(0, 30, barWidth, 10, WHITE);

  // Status
  display.setTextSize(2);
  display.setCursor(0, 45);

  if (gasAlert) {
    display.println("ALERT");
    drawWarningIcon();
  } else {
    display.println("SAFE");
  }

  display.display();

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  delay(500);
}