// 腳位設定
const int buttonPin = 7;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

// 按鈕去彈跳設定
int buttonState = 0;
int lastButtonState = 0;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

// LED 模式
int mode = 0; // 0: 常亮, 1: 閃爍, 2: 漸亮漸暗

// 閃爍控制
unsigned long lastBlinkTime = 0;
bool ledOn = false;
unsigned long blinkInterval = 500; // 500ms

// 漸亮漸暗控制
int brightness = 0;
int fadeAmount = 5;
unsigned long lastFadeTime = 0;
unsigned long fadeInterval = 30; // 30ms 更新一次

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // 內建上拉
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  // ===== 按鈕讀取 + 去彈跳 =====
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { // 按下按鈕
        mode++;
        if (mode > 2) mode = 0; // 循環模式
      }
    }
  }
  lastButtonState = reading;

  // ===== 根據模式控制 LED =====
  switch (mode) {
    case 0: // 常亮橘色
      setColor(255, 30, 0);
      break;
    case 1: // 閃爍橘色
      blinkOrange();
      break;
    case 2: // 漸亮漸暗橘色
      fadeOrange();
      break;
  }
}

// ===== 共陽 RGB LED 顏色設定 =====
void setColor(int r, int g, int b) {
  analogWrite(redPin, 255 - r);
  analogWrite(greenPin, 255 - g);
  analogWrite(bluePin, 255 - b);
}

// ===== 閃爍模式 =====
void blinkOrange() {
  if (millis() - lastBlinkTime >= blinkInterval) {
    lastBlinkTime = millis();
    ledOn = !ledOn;
    if (ledOn) {
      setColor(255, 30, 0);
    } else {
      setColor(0, 0, 0);
    }
  }
}

// ===== 漸亮漸暗模式 =====
void fadeOrange() {
  if (millis() - lastFadeTime >= fadeInterval) {
    lastFadeTime = millis();
    setColor(brightness, (brightness * 30) / 255, 0);
    brightness += fadeAmount;
    if (brightness <= 0 || brightness >= 255) {
      fadeAmount = -fadeAmount;
    }
  }
}
