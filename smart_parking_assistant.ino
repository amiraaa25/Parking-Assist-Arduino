#include <LiquidCrystal.h>

// Pini LCD: RS=8, EN=9, D4=A0, D5=A1, D6=A2, D7=A3
LiquidCrystal lcd(8, 9, A0, A1, A2, A3);

// PIN_LED_G = PB3 (pin 11)
// PIN_LED_Y = PB4 (pin 12)
// PIN_LED_R = PB5 (pin 13)
// PIN_BUZZER = PD5 (pin 5)
// PIN_PING   = PD7 (pin 7)

#define SAFE    0
#define CAUTION 1
#define WARNING 2
#define DANGER  3
#define STOP    4

void clearOutputs() {
    PORTB &= ~(1 << PB3); // LED verde 
    PORTB &= ~(1 << PB4); // LED galben 
    PORTB &= ~(1 << PB5); // LED rosu 
    noTone(5);
}

void showOnLCD(long distCm, const char* stateText) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Dist: ");
    lcd.print(distCm);
    lcd.print(" cm");
    lcd.setCursor(0, 1);
    lcd.print(stateText);
}

long readDistanceCM() {
    // Trig: PD7 ca OUTPUT
    DDRD |= (1 << PD7);
    PORTD &= ~(1 << PD7);
    delayMicroseconds(2);
    PORTD |= (1 << PD7);
    delayMicroseconds(5);
    PORTD &= ~(1 << PD7);

    // Echo: PD7 ca INPUT
    DDRD &= ~(1 << PD7);
    long duration = pulseIn(7, HIGH, 30000UL);
    if (duration == 0) return 999;
    return duration / 29 / 2;
}

int getState(long d) {
    if (d > 100) return SAFE;
    if (d > 70)  return CAUTION;
    if (d > 40)  return WARNING;
    if (d > 20)  return DANGER;
    return STOP;
}

void setup() {
    // LED-uri si buzzer ca OUTPUT
    DDRB |= (1 << PB3); // pin 11
    DDRB |= (1 << PB4); // pin 12
    DDRB |= (1 << PB5); // pin 13
    DDRD |= (1 << PD5); // pin 5 buzzer

    lcd.begin(16, 2);
    Serial.begin(9600);

    lcd.clear();
    lcd.print("Parking Assist");
    delay(1200);
}

void loop() {
    long dist = readDistanceCM();
    int st    = getState(dist);

    clearOutputs();

    switch (st) {
        case SAFE:
            PORTB |= (1 << PB3); // LED verde ON
            showOnLCD(dist, "SAFE");
            break;

        case CAUTION:
            PORTB |= (1 << PB3); // LED verde ON
            PORTB |= (1 << PB4); // LED galben ON
            showOnLCD(dist, "CAUTION");
            tone(5, 800);
            delay(150);
            noTone(5);
            break;

        case WARNING:
            PORTB |= (1 << PB4); // LED galben ON
            showOnLCD(dist, "WARNING");
            tone(5, 1200);
            delay(100);
            noTone(5);
            break;

        case DANGER:
            PORTB |= (1 << PB5); // LED rosu ON
            showOnLCD(dist, "DANGER");
            tone(5, 1600);
            delay(70);
            noTone(5);
            break;

        case STOP:
            PORTB |= (1 << PB5); // LED rosu ON
            showOnLCD(dist, "STOP");
            tone(5, 2200);
            break;
    }

    Serial.println(dist);
    delay(250);
}
