#include <Bluepad32.h>

// ================= MOTOR PINS =================
// Left motors
#define M1_IN1 26
#define M1_IN2 25
#define M2_IN1 14
#define M2_IN2 12
// Right motors
#define M3_IN1 33
#define M3_IN2 32
#define M4_IN1 15
#define M4_IN2 2

#define ENABLE_PIN 27

// ================= PWM CHANNELS =================
#define M1_CH1 0
#define M1_CH2 1
#define M2_CH1 2
#define M2_CH2 3
#define M3_CH1 4
#define M3_CH2 5
#define M4_CH1 6
#define M4_CH2 7

#define PWM_FREQ 20000
#define PWM_RES 8

GamepadPtr myGamepads[BP32_MAX_GAMEPADS];

// ================= GLOBAL VARIABLES =================
int pastSpeedM1 = 0;
int pastSpeedM2 = 0;
int pastSpeedM3 = 0;
int pastSpeedM4 = 0;

const int DEADZONE = 100;         // joystick threshold for Y
const int DEADZONE_X = 50;        // joystick threshold for rotation X
const int STOP_THRESHOLD = 80;    
int zeroCounterY = 0;             
int zeroCounterX = 0;             
const int ZERO_REQUIRED = 2;      

// ================= CALLBACKS =================
void onConnectedGamepad(GamepadPtr gp) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (!myGamepads[i]) {
      myGamepads[i] = gp;
      Serial.println("✓ GAMEPAD CONNECTED");
      break;
    }
  }
}

void onDisconnectedGamepad(GamepadPtr gp) {
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myGamepads[i] == gp) {
      myGamepads[i] = nullptr;
      Serial.println("✗ GAMEPAD DISCONNECTED");
      break;
    }
  }
}

// ================= MOTOR FUNCTIONS =================
void motorRun(int ch1, int ch2, int speed) {
  if (speed > 0) { ledcWrite(ch1, 255); ledcWrite(ch2, 0); }
  else if (speed < 0) { ledcWrite(ch1, 0); ledcWrite(ch2, 255); }
  else { ledcWrite(ch1, 0); ledcWrite(ch2, 0); }
}

// ================= JOYSTICK PROCESSING =================
void processGamepad(GamepadPtr gp) {
  int y = gp->axisY();    // forward/backward
  int x = gp->axisRX();   // rotation

  int speedY = 0;
  int speedX = 0;

  // --- Forward/Backward filtering ---
  if (y < -DEADZONE) { speedY = 255; zeroCounterY = 0; }
  else if (y > DEADZONE) { speedY = -255; zeroCounterY = 0; }
  else if (abs(y) < STOP_THRESHOLD) {
    zeroCounterY++;
    if (zeroCounterY >= ZERO_REQUIRED) speedY = 0;
    else speedY = pastSpeedM1; // keep previous
  }

  // --- Rotation filtering ---
  if (x < -DEADZONE_X) { speedX = -255; zeroCounterX = 0; } // rotate left
  else if (x > DEADZONE_X) { speedX = 255; zeroCounterX = 0; } // rotate right
  else if (abs(x) < DEADZONE_X) {
    zeroCounterX++;
    if (zeroCounterX >= ZERO_REQUIRED) speedX = 0;
    else speedX = pastSpeedM1; // keep previous
  }

  // --- Combine Y and X axes for differential drive ---
  int speedM1 = speedY + speedX; // Left front
  int speedM2 = speedY + speedX; // Left rear
  int speedM3 = speedY - speedX; // Right front
  int speedM4 = speedY - speedX; // Right rear

  // Clamp speeds
  speedM1 = constrain(speedM1, -255, 255);
  speedM2 = constrain(speedM2, -255, 255);
  speedM3 = constrain(speedM3, -255, 255);
  speedM4 = constrain(speedM4, -255, 255);

  // --- Update motors if speeds changed ---
  if (speedM1 != pastSpeedM1 || speedM2 != pastSpeedM2 || 
      speedM3 != pastSpeedM3 || speedM4 != pastSpeedM4) {
    motorRun(M1_CH1, M1_CH2, speedM1);
    motorRun(M2_CH1, M2_CH2, speedM2);
    motorRun(M3_CH1, M3_CH2, speedM3);
    motorRun(M4_CH1, M4_CH2, speedM4);

    pastSpeedM1 = speedM1;
    pastSpeedM2 = speedM2;
    pastSpeedM3 = speedM3;
    pastSpeedM4 = speedM4;
  }

  Serial.print("Y: "); Serial.print(y);
  Serial.print(" | X: "); Serial.print(x);
  Serial.print(" | Speeds: ");
  Serial.print(speedM1); Serial.print(", ");
  Serial.print(speedM2); Serial.print(", ");
  Serial.print(speedM3); Serial.print(", ");
  Serial.println(speedM4);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // PWM setup
  for (int ch = 0; ch <= 7; ch++) ledcSetup(ch, PWM_FREQ, PWM_RES);

  // Attach pins
  ledcAttachPin(M1_IN1, M1_CH1); ledcAttachPin(M1_IN2, M1_CH2);
  ledcAttachPin(M2_IN1, M2_CH1); ledcAttachPin(M2_IN2, M2_CH2);
  ledcAttachPin(M3_IN1, M3_CH1); ledcAttachPin(M3_IN2, M3_CH2);
  ledcAttachPin(M4_IN1, M4_CH1); ledcAttachPin(M4_IN2, M4_CH2);

  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, HIGH);

  BP32.setup(&onConnectedGamepad, &onDisconnectedGamepad);

  Serial.println("4-MOTOR DIFFERENTIAL DRIVE READY");
}

// ================= LOOP =================
void loop() {
  BP32.update();
  for (int i = 0; i < BP32_MAX_GAMEPADS; i++) {
    if (myGamepads[i] && myGamepads[i]->isConnected()) {
      processGamepad(myGamepads[i]);
    }
  }
  delay(20);
}
