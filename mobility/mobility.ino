/*
 * R2-D2 Mobility Controller
 * Arduino Uno
 *
 * Drives two gear motors forward, detects obstacles via ultrasonic sensor,
 * and plays randomized R2-D2-style sounds through a speaker.
 * An LED pulses at random intervals for visual personality.
 *
 * Authors: Ayaan Salim, Shaheer, Taha
 */

// ── Pin definitions ──────────────────────────────────────────────────────────
const int SPEAKER_PIN = 12;
const int LED_PIN     = 13;
const int TRIG_PIN    = 8;
const int ECHO_PIN    = 9;

// Motor A (Left)
const int enA = 10;
const int in1 = 2;
const int in2 = 3;

// Motor B (Right)
const int enB = 11;
const int in3 = 4;
const int in4 = 5;

// ── Constants ─────────────────────────────────────────────────────────────────
const int  OBSTACLE_DIST_CM  = 10;   // Trigger avoidance below this distance
const int  MOTOR_SPEED       = 200;  // PWM speed (0–255)
const long TURN_DURATION_MS  = 1000; // Duration of avoidance turn

// ── Sound generation ──────────────────────────────────────────────────────────
// Two-phase tone patterns that approximate R2-D2 chirps

void phase1() {
    int k = random(1000, 2000);
    for (int i = 0; i <= random(100, 2000); i++) {
        tone(SPEAKER_PIN, k + (-i * 2));
        delay(random(1, 2));
    }
    for (int i = 0; i <= random(100, 1000); i++) {
        tone(SPEAKER_PIN, k + (i * 10));
        delay(random(1, 2));
    }
}

void phase2() {
    int k = random(1000, 2000);
    for (int i = 0; i <= random(100, 2000); i++) {
        tone(SPEAKER_PIN, k + (i * 2));
        delay(random(1, 2));
    }
    for (int i = 0; i <= random(100, 1000); i++) {
        tone(SPEAKER_PIN, k + (-i * 10));
        delay(random(1, 2));
    }
}

void playRandomSounds() {
    switch (random(1, 7)) {
        case 1: phase1(); break;
        case 2: phase2(); break;
        case 3: phase1(); phase2(); break;
        case 4: phase1(); phase2(); phase1(); break;
        case 5: phase1(); phase2(); phase1(); phase2(); phase1(); break;
        case 6: phase2(); phase1(); phase2(); break;
    }

    // Final burst of random tones
    int K = 2000;
    for (int i = 0; i <= random(3, 9); i++) {
        tone(SPEAKER_PIN, K + random(-1700, 2000));
        delay(random(70, 170));
        noTone(SPEAKER_PIN);
        delay(random(0, 30));
    }
    noTone(SPEAKER_PIN);
    delay(random(2000, 4000));
}

// ── Ultrasonic distance measurement ──────────────────────────────────────────
long getDistance() {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    long duration = pulseIn(ECHO_PIN, HIGH);
    return duration * 0.034 / 2;  // Convert to cm
}

// ── Motor control helpers ─────────────────────────────────────────────────────
void driveForward() {
    digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
    analogWrite(enA, MOTOR_SPEED);
    digitalWrite(in3, HIGH); digitalWrite(in4, LOW);
    analogWrite(enB, MOTOR_SPEED);
}

void stopMotors() {
    digitalWrite(in1, LOW); digitalWrite(in2, LOW);
    digitalWrite(in3, LOW); digitalWrite(in4, LOW);
}

void turnRight() {
    // Motor A forward, Motor B reverse
    digitalWrite(in1, HIGH); digitalWrite(in2, LOW);
    analogWrite(enA, MOTOR_SPEED);
    digitalWrite(in3, LOW);  digitalWrite(in4, HIGH);
    analogWrite(enB, MOTOR_SPEED);
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void setup() {
    Serial.begin(9600);

    pinMode(LED_PIN,     OUTPUT);
    pinMode(SPEAKER_PIN, OUTPUT);
    pinMode(TRIG_PIN,    OUTPUT);
    pinMode(ECHO_PIN,    INPUT);
    pinMode(enA, OUTPUT); pinMode(in1, OUTPUT); pinMode(in2, OUTPUT);
    pinMode(enB, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT);

    stopMotors();
    digitalWrite(LED_PIN, HIGH);

    randomSeed(analogRead(0));
    Serial.println("R2-D2 mobility ready");
}

// ── Main loop ─────────────────────────────────────────────────────────────────
void loop() {
    // Random LED pulse
    int ledInterval = random(1000, 5000);
    if (digitalRead(LED_PIN) == HIGH) {
        delay(ledInterval);
        digitalWrite(LED_PIN, LOW);
        delay(ledInterval);
    } else {
        digitalWrite(LED_PIN, HIGH);
        delay(ledInterval);
    }

    // Play randomized R2-D2 sounds
    playRandomSounds();

    // Check for obstacles
    long distance = getDistance();
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance < OBSTACLE_DIST_CM) {
        Serial.println("Obstacle detected — stopping and turning");
        stopMotors();
        delay(500);
        turnRight();
        delay(TURN_DURATION_MS);
    } else {
        Serial.println("Path clear — driving forward");
        driveForward();
    }

    delay(100);
}
