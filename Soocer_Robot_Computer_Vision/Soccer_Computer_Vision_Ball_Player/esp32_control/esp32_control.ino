#include <WiFi.h>
#include <WiFiUdp.h>

// ── WiFi credentials ──
const char* ssid     = "Curl Jobs";
const char* password = "2363555080";

// ── UDP config ──
WiFiUDP udp;
const int UDP_PORT = 4210;       // any free port, pick one and match it in Python
char packetBuf[64];

// Left motor
#define IN1 25
#define IN2 26
#define ENA 14

// Right motor
#define IN3 27
#define IN4 33
#define ENB 32

#define PWM_FREQ  5000
#define PWM_RES   8

void setMotor(int in1, int in2, int enPin, int speed) {
    if (speed >= 0) {
        digitalWrite(in1, HIGH);
        digitalWrite(in2, LOW);
    } else {
        digitalWrite(in1, LOW);
        digitalWrite(in2, HIGH);
        speed = -speed;
    }
    speed = constrain(speed, 0, 255);
    ledcWrite(enPin, speed);
}

void stopMotors() {
    ledcWrite(ENA, 0);
    ledcWrite(ENB, 0);
}

void parseAndExecute(String cmd) {
    int lIdx = cmd.indexOf('L');
    int rIdx = cmd.indexOf('R');
    if (lIdx == -1 || rIdx == -1 || rIdx < lIdx) return;

    int L = cmd.substring(lIdx + 1, rIdx).toInt();
    int R = cmd.substring(rIdx + 1).toInt();

    setMotor(IN1, IN2, ENA, L);
    setMotor(IN3, IN4, ENB, R);
}

unsigned long lastCmdTime = 0;
const unsigned long CMD_TIMEOUT = 500;

void setup() {
    Serial.begin(115200);

    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);

    ledcAttach(ENA, PWM_FREQ, PWM_RES);
    ledcAttach(ENB, PWM_FREQ, PWM_RES);
    stopMotors();

    WiFi.begin(ssid, password);
    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(400);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("Connected! ESP32 IP address: ");
    Serial.println(WiFi.localIP());   // <-- COPY THIS IP into your Python script

    udp.begin(UDP_PORT);
    Serial.printf("Listening for UDP on port %d\n", UDP_PORT);
}

void loop() {
    int packetSize = udp.parsePacket();
    if (packetSize) {
        int len = udp.read(packetBuf, sizeof(packetBuf) - 1);
        if (len > 0) packetBuf[len] = '\0';
        String cmd = String(packetBuf);
        cmd.trim();
        parseAndExecute(cmd);
        lastCmdTime = millis();
        Serial.println("CMD: " + cmd);
    }

    if (millis() - lastCmdTime > CMD_TIMEOUT && lastCmdTime != 0) {
        stopMotors();
    }
}