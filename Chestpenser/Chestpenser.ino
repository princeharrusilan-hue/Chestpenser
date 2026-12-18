// Chestpenser — reconstructed from an incomplete exhibit sketch.
// Verify sensor thresholds, pulse timing and motor wiring before use.
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
const byte COIN = 2, PAPER = 3, PEN = 4, CANCEL = 5, OK = 10, RESTOCK = A3;
const byte ENA = 8, IN1 = 9, ENB = 12, IN3 = 11, BUZZER = 13;
const byte IR = A0, TRIG = A1, ECHO = A2;
const unsigned long TIMEOUT_MS = 5000;
const byte PRICE[] = {20, 10};
const char *const ITEM[] = {"Paper", "Pen"};
byte stock[] = {1, 1};
byte selected = 0;
int balance = 0;
volatile unsigned int pulses = 0;
volatile unsigned long lastPulse = 0;
enum Mode { HOME, CONFIRM, PAYMENT };
Mode mode = HOME;
bool prices = false;
unsigned long changed = 0;

void coinInserted() {
  unsigned long now = millis();
  if (now - lastPulse > 30) {
    lastPulse = now;
    if (pulses < 1000) ++pulses;
  }
}

void stopMotors() {
  digitalWrite(ENA, LOW);
  digitalWrite(ENB, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN3, LOW);
}

void screen(const char *first, const char *second) {
  lcd.clear();
  lcd.print(first);
  lcd.setCursor(0, 1);
  lcd.print(second);
}

void refresh() {
  char line[17];
  if (mode == HOME && prices) {
    screen("1: Paper P20", "2: Pen P10");
  } else if (mode == HOME) {
    snprintf(line, sizeof line, "BAL: P%d", balance);
    screen(line, "SELECT ITEM");
  } else {
    snprintf(line, sizeof line, "%s P%d", ITEM[selected], int(PRICE[selected]));
    if (mode == CONFIRM) screen(line, "4:OK  3:CANCEL");
    else {
      screen(line, "CREDIT: P");
      lcd.print(balance);
    }
  }
}

void resetMachine() {
  stopMotors();
  mode = HOME;
  prices = false;
  changed = millis();
  refresh();
}

// One accepted pulse represents one peso. Only the main loop writes EEPROM.
void collectCredit() {
  noInterrupts();
  unsigned int count = pulses;
  pulses = 0;
  interrupts();
  if (!count) return;
  balance = min(1000, balance + int(count));
  EEPROM.put(0, balance);
  prices = false;
  changed = millis();
  refresh();
}

bool detected() {
  if (selected == 0) return analogRead(IR) <= 500;
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long echo = pulseIn(ECHO, HIGH, 25000UL);
  return echo > 0 && echo <= 580UL; // approximately 10 cm
}

void dispense() {
  screen("Dispensing...", "");
  bool delivered = false;
  // A previously blocked chute must not count as a new delivery.
  if (!detected()) {
    digitalWrite(selected == 0 ? IN1 : IN3, HIGH);
    digitalWrite(selected == 0 ? ENA : ENB, HIGH);
    unsigned long start = millis();
    if (selected == 1) delay(60);
    while (millis() - start < TIMEOUT_MS) {
      if (detected()) {
        delivered = true;
        break;
      }
      delay(selected == 0 ? 2 : 60);
    }
  }
  stopMotors();
  if (delivered) {
    balance -= PRICE[selected];
    EEPROM.put(0, balance);
    --stock[selected];
    digitalWrite(BUZZER, HIGH);
    delay(500);
    digitalWrite(BUZZER, LOW);
    screen("THANK YOU!", "BAL: P");
    lcd.print(balance);
  } else {
    screen("Check dispenser", "Credit retained");
  }
  delay(2500);
  resetMachine();
}

void setup() {
  const byte outputs[] = {ENA, ENB, IN1, IN3, BUZZER, TRIG};
  for (byte pin : outputs) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  const byte inputs[] = {PAPER, PEN, CANCEL, OK, RESTOCK, COIN};
  for (byte pin : inputs) pinMode(pin, INPUT_PULLUP);
  pinMode(IR, INPUT);
  pinMode(ECHO, INPUT);
  lcd.init();
  lcd.backlight();
  EEPROM.get(0, balance);
  if (balance < 0 || balance > 1000) balance = 0;
  attachInterrupt(digitalPinToInterrupt(COIN), coinInserted, FALLING);
  resetMachine();
}

void loop() {
  collectCredit();
  static bool held = false;
  byte key = 0;
  const byte keys[] = {CANCEL, RESTOCK, PAPER, PEN, OK};
  for (byte pin : keys) {
    if (digitalRead(pin) == LOW) { key = pin; break; }
  }
  if (key && !held) {
    delay(25);
    if (digitalRead(key) != LOW) return;
    held = true;
    if (key == CANCEL) { resetMachine(); return; }
    if (mode == HOME && key == RESTOCK) {
      stock[0] = stock[1] = 1;
      screen("Restocked", "Paper 1  Pen 1");
      delay(1200);
      resetMachine();
    } else if (mode == HOME && (key == PAPER || key == PEN)) {
      selected = key == PAPER ? 0 : 1;
      if (stock[selected]) {
        mode = CONFIRM;
        refresh();
      } else {
        screen(ITEM[selected], "OUT OF STOCK");
        delay(1200);
        resetMachine();
      }
    } else if (mode == CONFIRM && key == OK) {
      mode = PAYMENT;
      refresh();
    }
  }
  if (!key) held = false;
  if (mode == PAYMENT && balance >= PRICE[selected]) dispense();
  if (mode == HOME && millis() - changed >= 2700) {
    changed = millis();
    prices = !prices;
    refresh();
  }
}
