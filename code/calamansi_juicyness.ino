#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Streaming.h>
#include <Chrono.h>

#define BUTTON_PIN 3
#define RELAY_PIN 2  
#define MIC_PIN A3
#define INTERVAL 3000

Chrono myChrono;
LiquidCrystal_I2C lcd(0x27, 20, 4);
double referenceVoltage = 5.0;
const double calibrationFactor = 1.0;
double maxDb = -9999;
int mode = 0;
void setup() {
  Serial.begin(9600);
  Serial.setTimeout(100);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(MIC_PIN, INPUT);

  Wire.begin();
  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0, 0), lcd << F("====================");
  lcd.setCursor(0, 1), lcd << F("     CALAMANSI      ");
  lcd.setCursor(0, 2), lcd << F("  JUICYNESS TESTER  ");
  lcd.setCursor(0, 3), lcd << F("====================");

  referenceVoltage = getVcc();
  delay(2000);
}

float getVcc() {
  // Set the analog reference to DEFAULT (AVcc == Vcc power rail)
  // REFS1 REFS0          --> 0b01   -Selects DEFAULT (AVcc) reference
  // Set the analog input to channel 14: the INTERNAL bandgap reference (1.1V +/- 10%)
  // MUX3 MUX2 MUX1 MUX0  --> 0b1110 -Selects channel 14, bandgap voltage, to measure
  ADMUX = (0 << REFS1) | (1 << REFS0) | (0 << ADLAR) | (1 << MUX3) | (1 << MUX2) | (1 << MUX1) | (0 << MUX0);

  delay(50);  // Let mux settle a little to get a more stable A/D conversion

  // Start a conversion to measure the INTERNAL reference relative to the DEFAULT (Vcc) reference.
  ADCSRA |= _BV(ADSC);
  // Wait for it to complete
  while (ADCSRA & (1 << ADSC))
    ;

  // Calculate the power rail voltage (reference voltage) relative to the known voltage
  return (1100.0) / (float)ADC;
}

void loop() {
  normalProcess();
}

void normalProcess() {
  switch (mode) {
    case 0:
      lcd.setCursor(0, 0), lcd << F("PLACE THE CALAMANSI ");
      lcd.setCursor(0, 1), lcd << F(" AND CLOSE THE LID  ");
      lcd.setCursor(0, 2), lcd << F("  THEN PRESS THE    ");
      lcd.setCursor(0, 3), lcd << F("     BUTTON         ");
      if (isButtonPressed()) {
        mode = 1;
      }
      break;

    case 1:
      lcd.setCursor(0, 0), lcd << F("====================");
      lcd.setCursor(0, 1), lcd << F("    PROCESSING....  ");
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("====================");
      mode = 2;
      maxDb = -9999;
      relayOn();
      delay(1000);
      myChrono.restart();
      break;

    case 2:
      if (myChrono.hasPassed(1000)) {
        relayOff();
      }
      if (myChrono.hasPassed(5000)) {
        mode = 3;
      } else {
        float dB = readMic();
        if (dB > maxDb) {
          maxDb = dB;
        }
      }
      break;

    case 3:
      lcd.setCursor(0, 0), lcd << F("====================");
      lcd.setCursor(0, 1);
      lcd.print(F("READING: "));
      lcd.print(maxDb, 5);  
      lcd.print(F("dB    "));
      lcd.setCursor(0, 2), lcd << F("                    ");
      lcd.setCursor(0, 3), lcd << F("Press button to Exit");
      if (isButtonPressed()) {
        mode = 4;
      }
      break;

    case 4:

      if (!isButtonPressed()) {
        mode = 0;
      }
      break;
  }
}

void testing() {
  if (Serial.available()) {
    String reading = Serial.readString();
    Serial << reading << endl;
    reading.trim();
    if (reading == "0") {
      Serial << "Relay Off" << endl;
      relayOff();
    } else if (reading == "d") {
      Serial << "Relay On" << endl;
      relayOn();
    }
  }
}


float readMic() {
  int micValue = analogRead(MIC_PIN);                      // Read analog value from MAX9814
  float voltage = (micValue * referenceVoltage) / 1024.0;  // Convert to voltage

  float dB = 20 * log10(voltage / calibrationFactor);
  return dB;
}


bool isButtonPressed() {
  return !digitalRead(BUTTON_PIN);
}

void relayOn() {
  digitalWrite(RELAY_PIN, HIGH);
}

void relayOff() {
  digitalWrite(RELAY_PIN, LOW);
}
