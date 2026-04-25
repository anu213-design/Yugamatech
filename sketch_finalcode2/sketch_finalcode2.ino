#if CONFIG_FREERTOS_UNICORE
  static const BaseType_t app_cpu = 0;
#else
  static const BaseType_t app_cpu = 1;
#endif

// -------- Motor X --------
const int X_IN1 = 23;
const int X_IN2 = 22;

const int X_IN3 = 25;
const int X_IN4 = 26;

// -------- Motor Y --------
const int Y_IN1 = 19;
const int Y_IN2 = 18;
const int Y_IN3 = 5;
const int Y_IN4 = 21;

// -------- Motor Z --------
const int Z_IN1 = 33;
const int Z_IN2 = 32;
const int Z_IN3 = 27;
const int Z_IN4 = 14;

// Step sequence
int steps[8][4] = {
  {1,0,0,0},
  {1,1,0,0},
  {0,1,0,0},
  {0,1,1,0},
  {0,0,1,0},
  {0,0,1,1},
  {0,0,0,1},
  {1,0,0,1}
};

// Control variables
volatile bool isPaused = false;
volatile int speedX = 3;
volatile int speedY = 5;
volatile int speedZ = 4;

// -------- Motor X Task --------
void motorXTask(void *pvParameters) {
  while (1) {
    for (int i = 0; i < 8; i++) {

      if (isPaused) {
        digitalWrite(X_IN1, LOW);
        digitalWrite(X_IN2, LOW);
        digitalWrite(X_IN3, LOW);
        digitalWrite(X_IN4, LOW);

        while (isPaused) {
          vTaskDelay(10 / portTICK_PERIOD_MS);
        }
      }

      digitalWrite(X_IN1, steps[i][0]);
      digitalWrite(X_IN2, steps[i][1]);
      digitalWrite(X_IN3, steps[i][2]);
      digitalWrite(X_IN4, steps[i][3]);

      vTaskDelay(speedX / portTICK_PERIOD_MS);
    }
  }
}

// -------- Motor Y Task --------
void motorYTask(void *pvParameters) {
  while (1) {
    for (int i = 0; i < 8; i++) {

      if (isPaused) {
        digitalWrite(Y_IN1, LOW);
        digitalWrite(Y_IN2, LOW);
        digitalWrite(Y_IN3, LOW);
        digitalWrite(Y_IN4, LOW);

        while (isPaused) {
          vTaskDelay(10 / portTICK_PERIOD_MS);
        }
      }

      digitalWrite(Y_IN1, steps[i][0]);
      digitalWrite(Y_IN2, steps[i][1]);
      digitalWrite(Y_IN3, steps[i][2]);
      digitalWrite(Y_IN4, steps[i][3]);

      vTaskDelay(speedY / portTICK_PERIOD_MS);
    }
  }
}

// -------- Motor Z Task --------
void motorZTask(void *pvParameters) {
  while (1) {
    for (int i = 0; i < 8; i++) {

      if (isPaused) {
        digitalWrite(Z_IN1, LOW);
        digitalWrite(Z_IN2, LOW);
        digitalWrite(Z_IN3, LOW);
        digitalWrite(Z_IN4, LOW);

        while (isPaused) {
          vTaskDelay(10 / portTICK_PERIOD_MS);
        }
      }

      digitalWrite(Z_IN1, steps[i][0]);
      digitalWrite(Z_IN2, steps[i][1]);
      digitalWrite(Z_IN3, steps[i][2]);
      digitalWrite(Z_IN4, steps[i][3]);

      vTaskDelay(speedZ / portTICK_PERIOD_MS);
    }
  }
}

void setup() {
  Serial.begin(115200);

  // X
  pinMode(X_IN1, OUTPUT);
  pinMode(X_IN2, OUTPUT);
  pinMode(X_IN3, OUTPUT);
  pinMode(X_IN4, OUTPUT);

  // Y
  pinMode(Y_IN1, OUTPUT);
  pinMode(Y_IN2, OUTPUT);
  pinMode(Y_IN3, OUTPUT);
  pinMode(Y_IN4, OUTPUT);

  // Z
  pinMode(Z_IN1, OUTPUT);
  pinMode(Z_IN2, OUTPUT);
  pinMode(Z_IN3, OUTPUT);
  pinMode(Z_IN4, OUTPUT);

  xTaskCreatePinnedToCore(motorXTask, "Motor X", 2048, NULL, 1, NULL, app_cpu);
  xTaskCreatePinnedToCore(motorYTask, "Motor Y", 2048, NULL, 1, NULL, app_cpu);
  xTaskCreatePinnedToCore(motorZTask, "Motor Z", 2048, NULL, 1, NULL, app_cpu);

  Serial.println("Commands:");
  Serial.println("p,r,xN,yN,zN");
}

// -------- Serial Control --------
void loop() {
  static String cmd = "";

  while (Serial.available()) {
    char c = Serial.read();

    if (c == '\n') {
      cmd.trim();

      if (cmd == "p") {
        isPaused = true;
        Serial.println("Paused");
      }
      else if (cmd == "r") {
        isPaused = false;
        Serial.println("Resumed");
      }
      else if (cmd.startsWith("x")) {
        speedX = cmd.substring(1).toInt();
      }
      else if (cmd.startsWith("y")) {
        speedY = cmd.substring(1).toInt();
      }
      else if (cmd.startsWith("z")) {
        speedZ = cmd.substring(1).toInt();
      }

      cmd = "";
    } else {
      cmd += c;
    }
  }
}