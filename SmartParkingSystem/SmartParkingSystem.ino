
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int TOTAL_SLOTS = 4;
const int sensorPins[TOTAL_SLOTS] = {2, 3, 4, 5};
const int DETECTED = LOW;
const unsigned long DEBOUNCE_TIME = 60;
bool slotOccupied[TOTAL_SLOTS] = {false, false, false, false};
bool lastRawState[TOTAL_SLOTS];
bool stableState[TOTAL_SLOTS];

unsigned long lastChangeTime[TOTAL_SLOTS];

int availableSlots = TOTAL_SLOTS;
int occupiedSlots = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastSerialUpdate = 0;

const unsigned long LCD_INTERVAL = 500;
const unsigned long SERIAL_INTERVAL = 1000;
void calculateParkingStatus() {

    occupiedSlots = 0;

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        if (slotOccupied[i]) {
            occupiedSlots++;
        }
    }

    availableSlots = TOTAL_SLOTS - occupiedSlots;
}

void readSensors() {

    unsigned long currentTime = millis();

    for (int i = 0; i < TOTAL_SLOTS; i++) {

        bool currentReading = digitalRead(sensorPins[i]);
        if (currentReading != lastRawState[i]) {

            lastRawState[i] = currentReading;
            lastChangeTime[i] = currentTime;
        }
        if (currentTime - lastChangeTime[i] >= DEBOUNCE_TIME) {

            if (stableState[i] != currentReading) {

                stableState[i] = currentReading;

                slotOccupied[i] = (stableState[i] == DETECTED);
            }
        }
    }
}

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

void setup() {

    Serial.begin(9600);
    for (int i = 0; i < TOTAL_SLOTS; i++) {

        pinMode(sensorPins[i], INPUT);

        bool initialReading = digitalRead(sensorPins[i]);

        lastRawState[i] = initialReading;
        stableState[i] = initialReading;

        slotOccupied[i] = (initialReading == DETECTED);

        lastChangeTime[i] = millis();
    }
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

void loop() {
    readSensors();
    calculateParkingStatus();
    unsigned long currentTime = millis();
    if (currentTime - lastLCDUpdate >= LCD_INTERVAL) {

        displayLCD();

        lastLCDUpdate = currentTime;
    }
    if (currentTime - lastSerialUpdate >= SERIAL_INTERVAL) {

        displayDashboard();

        lastSerialUpdate = currentTime;
    }
}
