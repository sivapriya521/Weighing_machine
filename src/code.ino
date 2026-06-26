#include <HX711.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// HX711 pins
#define DOUT 4
#define CLK  5

// Button pin
#define BUTTON_PIN 2

// HX711 object
HX711 scale;

// LCD address (usually 0x27 or 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Calibration factor
// Change this after calibration
float calibration_factor = 200000;

// Unit selection
bool showPounds = false;

// Button state
bool lastButtonState = HIGH;

void setup() 
{
    // Serial monitor
    Serial.begin(9600);

    // LCD start
    lcd.init();
    lcd.backlight();

    // HX711 start
    scale.begin(DOUT, CLK);

    // Set calibration factor
    scale.set_scale(calibration_factor);

    // Reset scale to zero
    scale.tare();

    // Button input with internal pullup
    pinMode(BUTTON_PIN, INPUT_PULLUP);

    // Welcome message
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Weighing Scale");

    lcd.setCursor(0, 1);
    lcd.print("Initializing");

    delay(2000);

    lcd.clear();
}

void loop() 
{
    // Read button
    bool buttonState = digitalRead(BUTTON_PIN);

    // Detect button press
    if (lastButtonState == HIGH && buttonState == LOW)
    {
        showPounds = !showPounds;
        delay(200); // debounce
    }

    lastButtonState = buttonState;

    // Read weight in kg
    float weightKg = scale.get_units(10);

    // Remove tiny fluctuations
    if (weightKg < 0)
        weightKg = 0;

    // Convert to pounds
    float weightLb = weightKg * 2.20462;

    // Display
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Weight:");

    lcd.setCursor(0, 1);

    if (showPounds)
    {
        lcd.print(weightLb, 2);
        lcd.print(" lb");
    }
    else
    {
        lcd.print(weightKg, 2);
        lcd.print(" kg");
    }

    // Serial monitor output
    Serial.print("Weight: ");

    if (showPounds)
    {
        Serial.print(weightLb, 2);
        Serial.println(" lb");
    }
    else
    {
        Serial.print(weightKg, 2);
        Serial.println(" kg");
    }

    delay(300);
}