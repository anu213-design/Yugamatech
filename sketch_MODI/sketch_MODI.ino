#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

#define MySerial Serial

// -------- Motor Pins --------
// X
const int X_IN1 = 23;
const int X_IN2 = 22;
const int X_IN3 = 25;
const int X_IN4 = 26;

// Y
const int Y_IN1 = 19;
const int Y_IN2 = 18;
const int Y_IN3 = 5;
const int Y_IN4 = 21;

// Z
const int Z_IN1 = 33;
const int Z_IN2 = 32;
const int Z_IN3 = 27;
const int Z_IN4 = 14;

// Step sequence
int steps[8][4] = {
  {1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},
  {0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}
};

// -------- Control --------
volatile bool isPaused = false;
volatile bool moveActive = false;

// Position tracking (accuracy)
volatile long currentX = 0;
volatile long currentY = 0;
volatile long currentZ = 0;

// Target
volatile long targetX = 0;
volatile long targetY = 0;
volatile long targetZ = 0;

// Speed
volatile int stepDelay = 3;

// -------- Step Function --------
void stepMotor(int IN1, int IN2, int IN3, int IN4, volatile long &pos) {

  int idx = pos % 8;

  digitalWrite(IN1, steps[idx][0]);
  digitalWrite(IN2, steps[idx][1]);
  digitalWrite(IN3, steps[idx][2]);
  digitalWrite(IN4, steps[idx][3]);

  pos++;
}

// -------- Motion Task --------
void motionTask(void *pvParameters) {

  while (1) {

    if (moveActive) {

      long dx = abs(targetX - currentX);
      long dy = abs(targetY - currentY);
      long dz = abs(targetZ - currentZ);

      long maxSteps = max(dx, max(dy, dz));

      float incX = dx / (float)maxSteps;
      float incY = dy / (float)maxSteps;
      float incZ = dz / (float)maxSteps;

      float accX = 0, accY = 0, accZ = 0;

      for (long i = 0; i < maxSteps; i++) {

        if (isPaused) {
          MySerial.println("Paused");

          while (isPaused) {
            vTaskDelay(10 / portTICK_PERIOD_MS);
          }

          MySerial.println("Resumed");
        }

        accX += incX;
        accY += incY;
        accZ += incZ;

        if (accX >= 1) {
          stepMotor(X_IN1, X_IN2, X_IN3, X_IN4, currentX);
          accX -= 1;
        }

        if (accY >= 1) {
          stepMotor(Y_IN1, Y_IN2, Y_IN3, Y_IN4, currentY);
          accY -= 1;
        }

        if (accZ >= 1) {
          stepMotor(Z_IN1, Z_IN2, Z_IN3, Z_IN4, currentZ);
          accZ -= 1;
        }

        vTaskDelay(stepDelay / portTICK_PERIOD_MS);
      }

      moveActive = false;

      // -------- Accuracy Display --------
      MySerial.print("Stopped at Steps -> X:");
      MySerial.print(currentX);
      MySerial.print(" Y:");
      MySerial.print(currentY);
      MySerial.print(" Z:");
      MySerial.println(currentZ);
    }

    vTaskDelay(1);
  }
}

// -------- Command --------
void processCommand(String cmd) {

  cmd.trim();

  if (cmd == "p") {
    isPaused = true;
  }
  else if (cmd == "r") {
    isPaused = false;
  }
  else if (cmd.startsWith("MOVE")) {

    long x, y, z;
    sscanf(cmd.c_str(), "MOVE X%ld Y%ld Z%ld", &x, &y, &z);

    targetX = currentX + x;
    targetY = currentY + y;
    targetZ = currentZ + z;

    moveActive = true;

    MySerial.println("Motion Started");
  }
}

// -------- Setup --------
void setup() {

  MySerial.begin(115200);

  pinMode(X_IN1, OUTPUT);
  pinMode(X_IN2, OUTPUT);
  pinMode(X_IN3, OUTPUT);
  pinMode(X_IN4, OUTPUT);

  pinMode(Y_IN1, OUTPUT);
  pinMode(Y_IN2, OUTPUT);
  pinMode(Y_IN3, OUTPUT);
  pinMode(Y_IN4, OUTPUT);

  pinMode(Z_IN1, OUTPUT);
  pinMode(Z_IN2, OUTPUT);
  pinMode(Z_IN3, OUTPUT);
  pinMode(Z_IN4, OUTPUT);

  xTaskCreatePinnedToCore(motionTask, "Motion", 4096, NULL, 1, NULL, app_cpu);

  delay(2000);

  MySerial.println("Synchronized Robot Ready");
  MySerial.println("Command: MOVE X100 Y100 Z100");
}

// -------- Loop --------
void loop() {

  static String cmd = "";

  while (MySerial.available()) {
    char c = MySerial.read();

    if (c == '\n' || c == '\r') {
      processCommand(cmd);
      cmd = "";
    } else {
      cmd += c;
    }
  }
}