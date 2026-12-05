
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize LCD (I2C address: 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Parking configuration
const int TOTAL_SLOTS = 4;
const int sensorPins[TOTAL_SLOTS] = {2, 3, 4, 5};

// Most IR obstacle sensors give LOW when a vehicle is detected.
// Change to HIGH if your sensor works in the opposite way.
const int DETECTED = LOW;

// Debouncing configuration
const unsigned long DEBOUNCE_TIME = 60;

// Parking slot states
bool slotOccupied[TOTAL_SLOTS] = {false, false, false, false};
bool lastRawState[TOTAL_SLOTS];
bool stableState[TOTAL_SLOTS];

unsigned long lastChangeTime[TOTAL_SLOTS];

int availableSlots = TOTAL_SLOTS;
int occupiedSlots = 0;

// Dashboard refresh intervals
unsigned long lastLCDUpdate = 0;
unsigned long lastSerialUpdate = 0;

const unsigned long LCD_INTERVAL = 500;
const unsigned long SERIAL_INTERVAL = 1000;


// Calculate available and occupied slots
void calculateParkingStatus() {

    occupiedSlots = 0;

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        if (slotOccupied[i]) {
            occupiedSlots++;
        }
    }

    availableSlots = TOTAL_SLOTS - occupiedSlots;
}


// Read sensors and update parking slot states
void readSensors() {

    unsigned long currentTime = millis();

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        bool currentReading = digitalRead(sensorPins[i]);

        // Detect a change in sensor reading
        if (currentReading != lastRawState[i]) {

            lastRawState[i] = currentReading;
            lastChangeTime[i] = currentTime;
        }

        // Accept the reading after it remains stable
        if (currentTime - lastChangeTime[i] >= DEBOUNCE_TIME) {

            if (stableState[i] != currentReading) {

                stableState[i] = currentReading;

                slotOccupied[i] = (stableState[i] == DETECTED);
            }
        }
    }
}


// Display parking information on LCD
void displayLCD() {

    lcd.setCursor(0, 0);

    lcd.print("Free:");
    lcd.print(availableSlots);

    lcd.print(" Occ:");
    lcd.print(occupiedSlots);

    lcd.print("   ");

    lcd.setCursor(0, 1);

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        lcd.print(i + 1);
        lcd.print(":");

        if (slotOccupied[i]) {
            lcd.print("O");
        }
        else {
            lcd.print("F");
        }

        lcd.print(" ");
    }
}


// Display parking dashboard on Serial Monitor
void displayDashboard() {

    Serial.println();
    Serial.println("================================");
    Serial.println("       SMART PARKING SYSTEM");
    Serial.println("================================");

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        Serial.print("Parking Slot ");
        Serial.print(i + 1);
        Serial.print(" : ");

        if (slotOccupied[i]) {
            Serial.println("OCCUPIED");
        }
        else {
            Serial.println("AVAILABLE");
        }
    }

    Serial.println("--------------------------------");

    Serial.print("Total Parking Slots : ");
    Serial.println(TOTAL_SLOTS);

    Serial.print("Available Slots     : ");
    Serial.println(availableSlots);

    Serial.print("Occupied Slots      : ");
    Serial.println(occupiedSlots);

    Serial.println("================================");
}


// Arduino setup
void setup() {

    Serial.begin(9600);

    // Configure IR sensor pins
    for (int i = 0; i < TOTAL_SLOTS; i++) {

        pinMode(sensorPins[i], INPUT);

        bool initialReading = digitalRead(sensorPins[i]);

        lastRawState[i] = initialReading;
        stableState[i] = initialReading;

        slotOccupied[i] = (initialReading == DETECTED);

        lastChangeTime[i] = millis();
    }

    // Initialize LCD
    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print(" Smart Parking ");

    lcd.setCursor(0, 1);
    lcd.print(" System Ready ");

    delay(2000);

    lcd.clear();

    calculateParkingStatus();

    displayLCD();
    displayDashboard();
}


// Main loop
void loop() {

    // Continuously read all IR sensors
    readSensors();

    // Update available and occupied slot counts
    calculateParkingStatus();

    unsigned long currentTime = millis();

    // Refresh LCD
    if (currentTime - lastLCDUpdate >= LCD_INTERVAL) {

        displayLCD();

        lastLCDUpdate = currentTime;
    }

    // Refresh Serial Monitor dashboard
    if (currentTime - lastSerialUpdate >= SERIAL_INTERVAL) {

        displayDashboard();

        lastSerialUpdate = currentTime;
    }
}
