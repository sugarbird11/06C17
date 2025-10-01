#define LED_PIN 7
#define INTERVAL 5000 // 1초간의 삼각형 구간을 200등분 하여 한 구간을 5000으로 잡음, unit : us

int stage = 0; // INTERVAL 값이 지날때마다 +=1
int duty = 0; // 0~100 값으로 stage 값 조정
int period = 1000;

unsigned long last_sampling_time; // unit : us

void set_duty() {
  stage++;
  duty = 100 - abs((stage % 200) - 100);
}

void set_period() {
  if (!Serial.available()) {
    return;
  }
  // 시리얼 모니터에 integer 형태로 입력
  int temp = Serial.parseInt();
  if (temp < 100 || temp > 10000) {
    Serial.println("unavailable value");
    return;
  }
  Serial.print("period set : "); Serial.print(temp); Serial.print("us\n");
  Serial.println("");
  period = temp;
}

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(115200);

  last_sampling_time = micros();
}

void loop() {
  set_period();
  while (micros() - last_sampling_time >= INTERVAL) {
    set_duty();
    last_sampling_time += INTERVAL;
    /*
    Serial.print("duty : "); Serial.print(duty);
    Serial.println("");
    */
  }

  int turnON, turnOFF;
  turnON = period * duty / 100;
  turnOFF = period - turnON;

  // analogWrite
  digitalWrite(LED_PIN, HIGH);
  delayMicroseconds(turnON);
  digitalWrite(LED_PIN, LOW);
  delayMicroseconds(turnOFF);  
}
