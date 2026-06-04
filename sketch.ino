// Project 2: Smart Traffic Light Controller
// Simulated on Wokwi | ESP32 + LEDs + Push Button

#define RED1    26
#define YELLOW1 25
#define GREEN1  33
#define RED2    14
#define YELLOW2 12
#define GREEN2  13
#define PED_BTN 4

#define GREEN_TIME   5000
#define YELLOW_TIME  2000
#define PED_TIME     4000

bool pedRequest = false;

void checkButton() {
  if (digitalRead(PED_BTN) == LOW) {
    delay(50);
    if (digitalRead(PED_BTN) == LOW && !pedRequest) {
      pedRequest = true;
      Serial.println("Pedestrian request received!");
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(RED1,    OUTPUT);
  pinMode(YELLOW1, OUTPUT);
  pinMode(GREEN1,  OUTPUT);
  pinMode(RED2,    OUTPUT);
  pinMode(YELLOW2, OUTPUT);
  pinMode(GREEN2,  OUTPUT);
  pinMode(PED_BTN, INPUT_PULLUP);

  setLights(LOW, LOW, HIGH, HIGH, LOW, LOW);
  Serial.println("Traffic light started");
}

void loop() {
  checkButton();

  Serial.println("Phase 1: Dir1 GREEN");
  setLights(LOW, LOW, HIGH, HIGH, LOW, LOW);
  waitAndCheck(GREEN_TIME);

  Serial.println("Phase 1: Dir1 YELLOW");
  setLights(LOW, HIGH, LOW, HIGH, LOW, LOW);
  delay(YELLOW_TIME);

  if (pedRequest) {
    Serial.println("Pedestrian crossing - ALL RED");
    setLights(HIGH, LOW, LOW, HIGH, LOW, LOW);
    delay(PED_TIME);
    pedRequest = false;
  }

  Serial.println("Phase 2: Dir2 GREEN");
  setLights(HIGH, LOW, LOW, LOW, LOW, HIGH);
  waitAndCheck(GREEN_TIME);

  Serial.println("Phase 2: Dir2 YELLOW");
  setLights(HIGH, LOW, LOW, LOW, HIGH, LOW);
  delay(YELLOW_TIME);

  if (pedRequest) {
    Serial.println("Pedestrian crossing - ALL RED");
    setLights(HIGH, LOW, LOW, HIGH, LOW, LOW);
    delay(PED_TIME);
    pedRequest = false;
  }
}

void setLights(int r1, int y1, int g1,
               int r2, int y2, int g2) {
  digitalWrite(RED1,    r1);
  digitalWrite(YELLOW1, y1);
  digitalWrite(GREEN1,  g1);
  digitalWrite(RED2,    r2);
  digitalWrite(YELLOW2, y2);
  digitalWrite(GREEN2,  g2);
}

void waitAndCheck(int duration) {
  long start = millis();
  while (millis() - start < duration) {
    checkButton();
    delay(100);
  }
}
