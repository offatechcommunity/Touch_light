/*
 * Project 3: Touch Light
 * Level: ABSOLUTELY EASY
 * 
 * Components: Metal touch sensor module, 3-color LED module
 * Skills: Sensor input, digital output
 * 
 * Description: Touch the sensor to cycle through different LED colors. 
 * Introduces sensor reading concepts.
 * Learning Goals: Sensor interfacing, state machines
 * 
 * Connections:
 * Metal Touch Sensor Signal -> Pin 11
 * Metal Touch Sensor VCC -> 5V
 * Metal Touch Sensor GND -> GND
 * 3-Color LED R -> Pin 3 (PWM)
 * 3-Color LED G -> Pin 5 (PWM) 
 * 3-Color LED B -> Pin 6 (PWM)
 * 3-Color LED GND -> GND
 */

// Pin definitions
#define METAL_TOUCH 11
#define THREE_COLOR_LED_R 3
#define THREE_COLOR_LED_G 5
#define THREE_COLOR_LED_B 6

// State variables
bool lastTouchState = LOW;
bool touchState = LOW;
int colorState = 0;  // 0=off, 1=red, 2=green, 3=blue, 4=yellow, 5=cyan, 6=magenta, 7=white
unsigned long lastTouchTime = 0;
unsigned long debounceDelay = 200;  // Prevent rapid switching
int touchCount = 0;

// Color definitions (R, G, B values)
struct Color {
  int r, g, b;
  String name;
};

Color colors[] = {
  {0, 0, 0, "OFF"},
  {255, 0, 0, "RED"},
  {0, 255, 0, "GREEN"},
  {0, 0, 255, "BLUE"},
  {255, 255, 0, "YELLOW"},
  {0, 255, 255, "CYAN"},
  {255, 0, 255, "MAGENTA"},
  {255, 255, 255, "WHITE"}
};

int numColors = sizeof(colors) / sizeof(colors[0]);

void setup() {
  Serial.begin(9600);
  Serial.println("=== Touch Light ===");
  
  // Initialize pins
  pinMode(METAL_TOUCH, INPUT);
  pinMode(THREE_COLOR_LED_R, OUTPUT);
  pinMode(THREE_COLOR_LED_G, OUTPUT);
  pinMode(THREE_COLOR_LED_B, OUTPUT);
  
  // Start with LEDs off
  setLEDColor(0, 0, 0);
  
  Serial.println("Touch the metal sensor to cycle through colors:");
  for(int i = 0; i < numColors; i++) {
    Serial.print(i);
    Serial.print(": ");
    Serial.println(colors[i].name);
  }
  Serial.println();
  Serial.println("Current state: OFF");
}

void loop() {
  touchState = digitalRead(METAL_TOUCH);
  unsigned long currentTime = millis();
  
  // Touch detected (with debouncing)
  if (touchState == HIGH && lastTouchState == LOW && 
      (currentTime - lastTouchTime) > debounceDelay) {
    
    touchCount++;
    lastTouchTime = currentTime;
    
    // Advance to next color state
    colorState++;
    if (colorState >= numColors) {
      colorState = 0;  // Loop back to OFF
    }
    
    // Set the new color
    setLEDColor(colors[colorState].r, colors[colorState].g, colors[colorState].b);
    
    // Print status
    Serial.print("Touch #");
    Serial.print(touchCount);
    Serial.print(" - Color: ");
    Serial.println(colors[colorState].name);
    
    // Special effects for certain colors
    if (colorState == 0) {
      // Reset notification
      Serial.println("*** Light turned OFF - Cycle complete! ***");
      flashEffect();
    } else if (colorState == 7) {  // White
      Serial.println("*** Maximum brightness reached! ***");
      pulseEffect();
    }
  }
  
  // Long touch detection for special mode
  static unsigned long longTouchStart = 0;
  static bool longTouchActive = false;
  
  if (touchState == HIGH && !longTouchActive) {
    if (longTouchStart == 0) {
      longTouchStart = currentTime;
    } else if ((currentTime - longTouchStart) > 3000) {  // 3 seconds
      longTouchActive = true;
      Serial.println("*** LONG TOUCH DETECTED - Rainbow Mode! ***");
      rainbowMode();
      longTouchStart = 0;
      longTouchActive = false;
    }
  } else if (touchState == LOW) {
    longTouchStart = 0;
    longTouchActive = false;
  }
  
  lastTouchState = touchState;
  delay(50);  // Small delay for stability
}

// Function to set LED color
void setLEDColor(int red, int green, int blue) {
  analogWrite(THREE_COLOR_LED_R, red);
  analogWrite(THREE_COLOR_LED_G, green);
  analogWrite(THREE_COLOR_LED_B, blue);
}

// Flash effect when turning off
void flashEffect() {
  for(int i = 0; i < 3; i++) {
    setLEDColor(100, 100, 100);
    delay(150);
    setLEDColor(0, 0, 0);
    delay(150);
  }
}

// Pulse effect for white color
void pulseEffect() {
  for(int brightness = 100; brightness <= 255; brightness += 10) {
    setLEDColor(brightness, brightness, brightness);
    delay(50);
  }
  for(int brightness = 255; brightness >= 100; brightness -= 10) {
    setLEDColor(brightness, brightness, brightness);
    delay(50);
  }
  setLEDColor(255, 255, 255);  // Return to full white
}

// Rainbow color cycling mode
void rainbowMode() {
  Serial.println("Starting rainbow mode for 5 seconds...");
  unsigned long startTime = millis();
  
  while ((millis() - startTime) < 5000) {  // Run for 5 seconds
    for(int hue = 0; hue < 360; hue += 10) {
      if ((millis() - startTime) >= 5000) break;
      
      int r, g, b;
      hueToRGB(hue, &r, &g, &b);
      setLEDColor(r, g, b);
      delay(50);
      
      // Exit rainbow mode if touched
      if (digitalRead(METAL_TOUCH) == LOW) {
        break;
      }
    }
  }
  
  // Return to previous color state
  setLEDColor(colors[colorState].r, colors[colorState].g, colors[colorState].b);
  Serial.print("Rainbow mode ended. Returned to: ");
  Serial.println(colors[colorState].name);
}

// Helper function to convert hue to RGB
void hueToRGB(int hue, int* r, int* g, int* b) {
  float h = hue / 360.0;
  float s = 1.0;
  float v = 0.8;  // Slightly dimmed for comfort
  
  int i = (int)(h * 6);
  float f = h * 6 - i;
  float p = v * (1 - s);
  float q = v * (1 - f * s);
  float t = v * (1 - (1 - f) * s);
  
  switch(i % 6) {
    case 0: *r = v * 255; *g = t * 255; *b = p * 255; break;
    case 1: *r = q * 255; *g = v * 255; *b = p * 255; break;
    case 2: *r = p * 255; *g = v * 255; *b = t * 255; break;
    case 3: *r = p * 255; *g = q * 255; *b = v * 255; break;
    case 4: *r = t * 255; *g = p * 255; *b = v * 255; break;
    case 5: *r = v * 255; *g = p * 255; *b = q * 255; break;
  }
}