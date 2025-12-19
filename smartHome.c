#include <Arduino.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include <MFRC522_I2C.h>
#include <Adafruit_Sensor.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <DHT.h>

String item = "0";
const char* ssid = "Mannie";
const char* password = "GodDID.";

WiFiServer server(80);
volatile int wifi_mark = 0, wifi_time = 0;
volatile int RGB_RED = 0, RGB_GREEN = 0, RGB_BLUE = 0;
bool wifimode_flag = 1;

MFRC522_I2C mfrc522(0x28, -1);
String rfid_str = "";
Servo servo_18;
const int door_close = 5;
const int door_open = 100;

const int i2cAddress = 0x27;
const int numRows = 2;
const int numCols = 16;
hd44780_I2Cexp lcd(i2cAddress, numRows, numCols);

DHT dht25(25, DHT11);
volatile int button = 0;
volatile int LED_flag = 0;
const int buzzerPin = 23;
bool gas_flag = 0;
unsigned long lastDHTRead = 0;
const unsigned long DHT_READ_INTERVAL = 2000;
float cachedTemp = -999;
float cachedHum = -999;

#define C3 131
#define D3 147
#define E3 165
#define F3 175
#define G3 196
#define A3 221
#define B3 248
#define C4 262
#define D4 294
#define E4 330
#define F4 350
#define G4 393
#define A4 441
#define B4 495
#define C5 525
#define D5 589
#define E5 661
#define F5 700
#define G5 786
#define A5 882
#define B5 990
#define N 0

int length0;
int length1;
int length2;
int length3;

int tune0[] = { C4, N, C4, G4, N, G4, A4, N, A4, G4, N, F4, N, F4, E4, N, E4, D4, N, D4, C4 };
float durt0[] = { 0.99, 0.01, 1, 0.99, 0.01, 1, 0.99, 0.01, 1, 1.95, 0.05, 0.99, 0.01, 1, 0.99, 0.01, 1, 0.99, 0.01, 1, 2 };

int tune1[] = { E4, N, E4, N, E4, N, E4, N, E4, N, E4, N, E4, G4, C4, D4, E4 };
float durt1[] = { 0.49, 0.01, 0.49, 0.01, 0.99, 0.01, 0.49, 0.01, 0.49, 0.01, 0.99, 0.01, 0.5, 0.5, 0.75, 0.25, 1, 2 };

int tune2[] = { C5, N, C5, N, C5, G4, E5, N, E5, N, E5, C5, N, C5, E5, G5, N, G5, F5, E5, D5, N };
float durt2[] = { 0.49, 0.01, 0.49, 0.01, 1, 1, 0.49, 0.01, 0.49, 0.01, 1, 0.99, 0.01, 0.5, 0.5, 0.99, 0.01, 1, 0.5, 0.5, 1, 1 };

int tune3[] = { C4, N, C4, N, C4, G3, A3, N, A3, G3, E4, N, E4, D4, N, D4, C4 };
float durt3[] = { 0.99, 0.01, 0.99, 0.01, 1, 1, 0.99, 0.01, 1, 2, 0.99, 0.01, 1, 0.99, 0.01, 1, 1 };

const int notes[] = {
  262, 262, 392, 392, 440, 440, 392,
  349, 349, 330, 330, 294, 294, 262
};
const int noteDuration = 300;
void wifi_controll01() {
  if ((wifi_time != 0) && ((millis() - wifi_time) > 2000)) {
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Auto_mode");
    Serial.println("Auto_mode");
    wifi_mark = 0;
    wifi_time = 0;
  }
  WiFiClient client = server.available();
  if (!client) {
    return;
  }
  while (client.connected() && !client.available()) {
    delay(1);
  }
  String req = client.readStringUntil('\r');
  int addr_start = req.indexOf(' ');
  int addr_end = req.indexOf(' ', addr_start + 1);
  if (addr_start == -1 || addr_end == -1) {
    Serial.print("Invalid request: ");
    Serial.println(req);
    return;
  }
  req = req.substring(addr_start + 1, addr_end);
  item = req;
  wifi_mark = 1;
  wifi_time = millis();
  if (wifimode_flag == 1) {
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Wifi_mode");
  }
  Serial.println(item);
  String s;
  if (req == "/") {
    IPAddress ip = WiFi.localIP();
    String ipStr = String(ip[0]) + '.' + String(ip[1]) + '.' + String(ip[2]) + '.' + String(ip[3]);
    float temp = getTemperature();
    float hum = getHumidity();
    int gas = analogRead(32);
    int pir = digitalRead(14);
    
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    s += "<!DOCTYPE HTML><html><head><meta charset='UTF-8'>";
    s += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
    s += "<title>Smart Home Dashboard</title>";
    s += "<style>body{font-family:Arial,sans-serif;background:#f0f0f0;margin:0;padding:20px;}";
    s += ".container{max-width:800px;margin:0 auto;background:white;padding:30px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1);}";
    s += "h1{color:#333;text-align:center;margin-bottom:30px;}";
    s += ".sensor-grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:20px;margin-bottom:30px;}";
    s += ".sensor-card{background:linear-gradient(135deg,#667eea 0%,#764ba2 100%);color:white;padding:20px;border-radius:10px;text-align:center;}";
    s += ".sensor-card.temp{background:linear-gradient(135deg,#f093fb 0%,#f5576c 100%);}";
    s += ".sensor-card.humid{background:linear-gradient(135deg,#4facfe 0%,#00f2fe 100%);}";
    s += ".sensor-card.gas{background:linear-gradient(135deg,#43e97b 0%,#38f9d7 100%);}";
    s += ".sensor-card.pir{background:linear-gradient(135deg,#fa709a 0%,#fee140 100%);}";
    s += ".sensor-label{font-size:14px;opacity:0.9;margin-bottom:10px;}";
    s += ".sensor-value{font-size:36px;font-weight:bold;margin:10px 0;}";
    s += ".sensor-unit{font-size:18px;opacity:0.8;}";
    s += ".controls{display:grid;grid-template-columns:repeat(auto-fit,minmax(150px,1fr));gap:10px;margin-top:30px;}";
    s += "button{background:#667eea;color:white;border:none;padding:15px;border-radius:5px;cursor:pointer;font-size:16px;transition:background 0.3s;}";
    s += "button:hover{background:#5568d3;}";
    s += ".status{text-align:center;margin-top:20px;color:#666;font-size:14px;}";
    s += "@media (max-width:600px){.sensor-grid{grid-template-columns:1fr;}}</style>";
    s += "<script>setTimeout(function(){location.reload();},3000);</script></head><body>";
    s += "<div class='container'><h1>🏠 Smart Home Dashboard</h1>";
    s += "<div class='sensor-grid'>";
    s += "<div class='sensor-card temp'><div class='sensor-label'>Temperature</div><div class='sensor-value'>";
    if (temp != -999) {
      s += String(temp, 1);
    } else {
      s += "N/A";
    }
    s += "<span class='sensor-unit'>°C</span></div></div>";
    s += "<div class='sensor-card humid'><div class='sensor-label'>Humidity</div><div class='sensor-value'>";
    if (hum != -999) {
      s += String(hum, 1);
    } else {
      s += "N/A";
    }
    s += "<span class='sensor-unit'>%</span></div></div>";
    s += "<div class='sensor-card gas'><div class='sensor-label'>Gas Level</div><div class='sensor-value'>";
    s += String(gas);
    s += "<span class='sensor-unit'></span></div></div>";
    s += "<div class='sensor-card pir'><div class='sensor-label'>Motion</div><div class='sensor-value'>";
    s += (pir == 1 ? "Detected" : "None");
    s += "</div></div></div>";
    s += "<div class='controls'>";
    s += "<button onclick=\"fetch('/LED_on')\">LED ON</button>";
    s += "<button onclick=\"fetch('/LED_off')\">LED OFF</button>";
    s += "<button onclick=\"fetch('/door_on')\">Door OPEN</button>";
    s += "<button onclick=\"fetch('/door_off')\">Door CLOSE</button>";
    s += "</div>";
    s += "<div class='status'>IP: " + ipStr + " | Auto-refresh: 3s</div>";
    s += "</div></body></html>";
    client.println(s);
  }
  if (req == "/Test") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    s += "Test_OK";
    s += "\r\n\r\n";
    client.println(s);
  }
  if (req == "/LED_on") {
    digitalWrite(5, HIGH);
    client.println("Turn on the LED");
  }
  if (req == "/LED_off") {
    digitalWrite(5, LOW);
    client.println("Turn off the LED");
  }
  if (req == "/door_on") {
    servo_18.attach(18, 500, 2500);
    servo_18.write(door_open);
    client.println("Turn on the door");
  }
  if (req == "/door_off") {
    servo_18.attach(18, 500, 2500);
    servo_18.write(door_close);
    client.println("Turn off the door");
  }
  if (req == "/Buzzer_c4") {
    pinMode(18, INPUT);
    tone(buzzerPin, 261.63, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_d4") {
    pinMode(18, INPUT);
    tone(buzzerPin, 293.66, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_e4") {
    pinMode(18, INPUT);
    tone(buzzerPin, 329.63, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_f4") {
    pinMode(18, INPUT);
    tone(buzzerPin, 349.23, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_g4") {
    pinMode(18, INPUT);
    tone(buzzerPin, 392.00, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_a5") {
    pinMode(18, INPUT);
    tone(buzzerPin, 440.00, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/Buzzer_b5") {
    pinMode(18, INPUT);
    tone(buzzerPin, 493.88, 250);
    noTone(buzzerPin);
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
  }
  if (req == "/PIR_req") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    s += "PIR_" + String(digitalRead(14));
    s += "\r\n\r\n";
    client.println(s);
  }
  if (req == "/temperature_req") {
    float temp = getTemperature();
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    if (temp != -999) {
      s += "temperature_" + String(temp, 2);
    } else {
      s += "temperature_ERROR";
    }
    s += "\r\n\r\n";
    client.println(s);
  }
  if (req == "/humidity_req") {
    float hum = getHumidity();
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    if (hum != -999) {
      s += "humidity_" + String(hum, 2);
    } else {
      s += "humidity_ERROR";
    }
    s += "\r\n\r\n";
    client.println(s);
  }
  if (req == "/gas_req") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    s += "gas_" + String(analogRead(32));
    s += "\r\n\r\n";
    client.println(s);
  }
  if (req == "/Music_01") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
    pinMode(18, INPUT);
    for (int x = 0; x < length0; x++) {
      tone(buzzerPin, tune0[x]);
      delay(500 * durt0[x]);
      noTone(buzzerPin);
    }
  }
  if (req == "/Music_02") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
    pinMode(18, INPUT);
    for (int x = 0; x < length1; x++) {
      tone(buzzerPin, tune1[x]);
      delay(500 * durt1[x]);
      noTone(buzzerPin);
    }
  }
  if (req == "/Music_03") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
    pinMode(18, INPUT);
    for (int x = 0; x < length2; x++) {
      tone(buzzerPin, tune2[x]);
      delay(500 * durt2[x]);
      noTone(buzzerPin);
    }
  }
  if (req == "/Music_04") {
    s = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\n";
    client.println(s);
    pinMode(18, INPUT);
    for (int x = 0; x < length3; x++) {
      tone(buzzerPin, tune3[x]);
      delay(300 * durt3[x]);
      noTone(buzzerPin);
    }
  }
  client.stop();
}

void Button_buzzer() {
  if (digitalRead(26) == 0) {
    pinMode(18, INPUT);
    button++;
    if ((long)(button) % (long)(2) == 1) {
      lcd.setCursor(0, 1);
      lcd.print("               ");
      lcd.setCursor(0, 1);
      lcd.print("Little star");
      for (int x = 0; x < length0; x++) {
        tone(buzzerPin, tune0[x]);
        delay(500 * durt0[x]);
        noTone(buzzerPin);
      }
    } else if ((long)(button) % (long)(2) == 0) {
      noTone(buzzerPin);
    }
  }
}

void Human_led() {
  if (LED_flag == 0 && digitalRead(14) == 1) {
    digitalWrite(5, HIGH);
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Human_LED_on");
    LED_flag = 1;
  } else if (LED_flag == 1 && digitalRead(14) == 0) {
    LED_flag = 0;
    digitalWrite(5, LOW);
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Human_LED_off");
  }
}

void updateDHTReadings() {
  if (millis() - lastDHTRead > DHT_READ_INTERVAL) {
    lastDHTRead = millis();
    float temp = dht25.readTemperature();
    float hum = dht25.readHumidity();
    if (isnan(temp)) {
      cachedTemp = -999;
    } else {
      cachedTemp = temp;
    }
    if (isnan(hum)) {
      cachedHum = -999;
    } else {
      cachedHum = hum;
    }
  }
}

float getTemperature() {
  updateDHTReadings();
  return cachedTemp;
}

float getHumidity() {
  updateDHTReadings();
  return cachedHum;
}

void LCD_TEMP_HUMI() {
  float temp = getTemperature();
  float hum = getHumidity();
  
  lcd.setCursor(0, 0);
  lcd.print("T:   ");
  lcd.setCursor(2, 0);
  if (temp != -999) {
    lcd.print(int(temp));
  } else {
    lcd.print("ERR");
  }
  lcd.setCursor(5, 0);
  lcd.print("H:   ");
  lcd.setCursor(7, 0);
  if (hum != -999) {
    lcd.print(int(hum));
  } else {
    lcd.print("ERR");
  }
}

void LCD_GAS() {
  lcd.setCursor(10, 0);
  lcd.print("G:    ");
  lcd.setCursor(12, 0);
  lcd.print(analogRead(32));
  if (analogRead(32) >= 2000) {
    pinMode(18, INPUT);
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Gas_alarm");
    tone(buzzerPin, 1000);
    delay(1000);
    gas_flag = 1;
  } else if (gas_flag == 1 && analogRead(32) < 2000) {
    noTone(buzzerPin);
    gas_flag = 0;
  }
}

void RFID_door() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }
  rfid_str = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    rfid_str = rfid_str + String(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.print("UID: ");
  Serial.println(rfid_str);
  servo_18.attach(18, 500, 2500);
  servo_18.write(door_open);
  lcd.setCursor(0, 1);
  lcd.print("               ");
  lcd.setCursor(0, 1);
  lcd.print("Door_open");
  delay(2000);
  lcd.setCursor(0, 1);
  lcd.print("               ");
  lcd.setCursor(0, 1);
  lcd.print("Door_close");
  servo_18.write(door_close);
}
void setup() {
  Serial.begin(115200);
  
  pinMode(5, OUTPUT);
  pinMode(14, INPUT);
  pinMode(32, INPUT);
  pinMode(26, INPUT);
  button = 0;

  Wire.begin();
  mfrc522.PCD_Init();
  lcd.begin(numCols, numRows);
  lcd.backlight();
  delay(500);
  lcd.clear();

  pinMode(25, INPUT);
  dht25.begin();
  delay(2000);

  servo_18.attach(18, 500, 2500);
  servo_18.write(door_close);
  delay(500);

  WiFi.begin(ssid, password);
  int wifiAttempts = 0;
  while (WiFi.status() != WL_CONNECTED && wifiAttempts < 20) {
    delay(500);
    Serial.print(".");
    wifiAttempts++;
  }
  Serial.println();

  length0 = sizeof(tune0) / sizeof(tune0[0]);
  length1 = sizeof(tune1) / sizeof(tune1[0]);
  length2 = sizeof(tune2) / sizeof(tune2[0]);
  length3 = sizeof(tune3) / sizeof(tune3[0]);

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("");
    Serial.print("Connected to ... ");
    Serial.println(ssid);
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print(WiFi.localIP());
    server.begin();
    Serial.println("TCP server started");
    MDNS.addService("http", "tcp", 80);
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("");
    Serial.print("Wifi failed!");
    lcd.setCursor(0, 1);
    lcd.print("               ");
    lcd.setCursor(0, 1);
    lcd.print("Wifi Failed!");
  }
}

void loop() {
  while (millis() > 7000) {
    if (wifi_mark == 0) {
      Button_buzzer();
      Human_led();
      LCD_TEMP_HUMI();
      LCD_GAS();
      RFID_door();
    }
    wifi_controll01();
  }
}
