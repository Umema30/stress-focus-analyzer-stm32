#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Sensor Pins
#define HEART_PIN  PA0
#define SOUND_PIN  PA1
#define TEMP_PIN   PA2
#define SHOCK_PIN  PB0

// RGB LED
#define LED_R PB8
#define LED_G PB9
#define LED_B PB10

// Buzzer
#define BUZZER PB1

void setup() {
  pinMode(SHOCK_PIN, INPUT);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("STRESS ANALYZER");
  display.display();
  delay(1000);
}

void loop() {

  // Read sensors
  int heartRaw = analogRead(HEART_PIN);   
  int soundRaw = analogRead(SOUND_PIN);  
  int tempRaw  = analogRead(TEMP_PIN);   
  int shock = digitalRead(SHOCK_PIN);    

  // Convert readings to scores (0–100)
  int heartScore = map(heartRaw, 100, 3000, 20, 100);
  int noiseScore = map(soundRaw, 0, 4095, 0, 100);
  int tempScore  = map(tempRaw, 0, 4095, 0, 100);
  int shockScore = shock ? 80 : 10;

  // Clamp values
  heartScore = constrain(heartScore, 0, 100);
  noiseScore = constrain(noiseScore, 0, 100);
  tempScore  = constrain(tempScore, 0, 100);

  // Stress index (average)
  int stress = (heartScore + noiseScore + shockScore + tempScore) / 4;

  // Focus score (reverse of stress)
  int focus = 100 - stress;
  focus = constrain(focus, 0, 100);

  // RGB LED feedback
  if (stress < 40) {       // Relaxed
    analogWrite(LED_G, 255);
    analogWrite(LED_R, 0);
    analogWrite(LED_B, 0);
  }
  else if (stress < 70) {  // Mild
    analogWrite(LED_R, 255);
    analogWrite(LED_G, 120);
    analogWrite(LED_B, 0);
  }
  else {                    // High Stress
    analogWrite(LED_R, 255);
    analogWrite(LED_G, 0);
    analogWrite(LED_B, 0);
    tone(BUZZER, 2000, 200);  // short alert
  }

  // OLED display
  display.clearDisplay();
  display.setCursor(0,0);
  display.setTextSize(1);
  display.println("Stress & Focus Analyzer");

  display.setTextSize(1);
  display.print("Stress: ");
  display.print(stress);
  display.println(" /100");

  display.print("Focus : ");
  display.print(focus);
  display.println(" /100");

  display.println("");
  display.println("Sensors:");
  display.print("HR: "); display.println(heartRaw);
  display.print("Noise: "); display.println(soundRaw);
  display.print("Temp: "); display.println(tempRaw);
  display.print("Shock: "); display.println(shock ? "YES" : "NO");

  display.display();

  delay(200);
}
