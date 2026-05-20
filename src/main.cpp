#include <Arduino.h>
#include <SoftwareSerial.h>

#define PIR_PIN 2
#define BUZZER_PIN 3
#define LDR_PIN A0
#define BUTTON_PIN 15

#define DARK_THRESHOLD 1500

bool systemArmed = false;
bool alarmActive = false;

void addLog(String message) {
    Serial.println(message); 
    Serial.println("....................................."); 
}

void startAlarm() {
    alarmActive = true;

    addLog("ALARM TRIGGERED");

    while (alarmActive && systemArmed) {

        tone(BUZZER_PIN, 2000);
        delay(200);

        noTone(BUZZER_PIN);
        delay(200);

        // verificam comenzile venite de pe laptop
        if (Serial.available()) {

            String command = Serial.readStringUntil('\n');
            command.trim();

            // opreste complet sistemul
            if (command == "DISARMING") {

                systemArmed = false;
                alarmActive = false;

                noTone(BUZZER_PIN);

                addLog("SYSTEM DISARMED");
            }

            // reseteaza alarma dar lasa sistemul armat
            else if (command == "RESET") {

                alarmActive = false;

                noTone(BUZZER_PIN);

                addLog("ALARM RESET");
            }

            // retrimite mesajele pentru GETLOG
            else if (command == "GETLOG") {

                addLog("GETLOG RECEIVED");
            }
        }
    }
}

void setup() {
    Serial.begin(9600);

    pinMode(PIR_PIN, INPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    addLog("SMART ALARM SYSTEM STARTED");
    addLog("TYPE ARMING TO START");
}

void loop() {

   // citim comenzile seriale
    if (Serial.available()) {

        String command = Serial.readStringUntil('\n');
        command.trim();

        if (command == "ARMING") {

            systemArmed = true;

            addLog("SYSTEM ARMED");
        }

        else if (command == "DISARMING") {

            systemArmed = false;
            alarmActive = false;

            noTone(BUZZER_PIN);

            addLog("SYSTEM DISARMED");
        }

        else if (command == "GETLOG") {

            addLog("GETLOG RECEIVED");
        }

        else if (command == "RESET") {

            alarmActive = false;

            noTone(BUZZER_PIN);

            addLog("ALARM RESET");
        }
    }

    // daca sistemul nu este armat, nu facem nimic
    if (!systemArmed) {
        delay(100);
        return;
    }

    int lightValue = analogRead(LDR_PIN);
    int motionDetected = digitalRead(PIR_PIN);

    // debug live
    Serial.print("LDR VALUE: ");
    Serial.println(lightValue);

    if (motionDetected) {

        addLog("MOVEMENT DETECTED");

        digitalWrite(LED_BUILTIN, HIGH);

        // alarma doar daca este intuneric
        if (lightValue < DARK_THRESHOLD) {

            addLog("DARKNESS DETECTED");

            startAlarm();
        }
    }
    else {

        addLog("NO MOVEMENT");

        digitalWrite(LED_BUILTIN, LOW);
    }

    delay(1000);
}
