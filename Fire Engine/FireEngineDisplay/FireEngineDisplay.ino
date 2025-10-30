#define BLYNK_TEMPLATE_ID "TMPL3SDWqyNPr" // Replace with your template ID
#define BLYNK_TEMPLATE_NAME "Fire Engine" // Replace with your template name
#define BLYNK_AUTH_TOKEN "sHhplNcnhrASiGR8vvr1ZluiZ7Wkh0hT" // Replace with your auth token

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

// LCD Setup (Set the correct I2C address, columns, and rows)
LiquidCrystal_I2C lcd(0x27, 16, 2); // I2C address 0x27, 16 columns, 2 rows

char ssid[] = "IAAP-2.4G";          // WiFi SSID
char pass[] = "mapping8812";        // WiFi Password

String incomingMessage = "";
bool messageReceived = false;
unsigned long previousMillis = 0;  // Variable for blink effect
bool isBlank = false;
int ambulanceScreen = 0;           // To toggle ambulance screens

// Default messages
String defaultMessages[] = {
  "Please wear Helmet !!",
  "Drive safely !!",
  "Follow traffic rules !!",
  "Avoid distractions !!"
};
int defaultIndex = 0;

BLYNK_WRITE(V0) {
  incomingMessage = param.asStr();  // Read the string from V0
  messageReceived = !incomingMessage.isEmpty();
}

void setup() {
  Serial.begin(9600);

  // LCD Initialization
  lcd.init();  // Correct initialization for LiquidCrystal_I2C
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Connecting...");

  // WiFi Connection
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }
  Serial.println("WiFi Connected");

  // Blynk Initialization
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Blynk Connected");
  delay(2000);
}

void loop() {
  Blynk.run();

  if (incomingMessage == "ambulance") {
    handleAmbulanceMessage();
  }else if (incomingMessage == "FireEngine") {
    handleFireEngineMessage();
  }else if (messageReceived) {
    // If message received, split into two lines
    displayMessage(incomingMessage);
    messageReceived = false;  // Reset flag
  } else {
    // Show default messages when no incoming message
    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate > 3000) {  // Change every 3 seconds
      displayMessage(defaultMessages[defaultIndex]);
      defaultIndex = (defaultIndex + 1) % 4;  // Cycle through default messages
      lastUpdate = millis();
    }
  }
}

void displayMessage(String message) {
  lcd.clear();
  int splitIndex = message.lastIndexOf(' ', 16); // Find the last space within the first line
  if (splitIndex == -1) splitIndex = 16;        // If no space, force split

  lcd.setCursor(0, 0);
  lcd.print(message.substring(0, splitIndex)); // Display first part
  if (message.length() > splitIndex) {
    lcd.setCursor(0, 1);
    lcd.print(message.substring(splitIndex + 1)); // Display second part
  }
}

void handleAmbulanceMessage() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= 2000) { // Blink every 500ms
    previousMillis = currentMillis;
    lcd.clear();
    if (ambulanceScreen == 0) {
      lcd.setCursor(0, 0);
      lcd.print("Ambulance on");
      lcd.setCursor(0, 1);
      lcd.print("signal !!!");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Please give");
      lcd.setCursor(0, 1);
      lcd.print("Way !!!");
    }
    ambulanceScreen = 1 - ambulanceScreen; // Toggle between screens
  }
}
void handleFireEngineMessage() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= 2000) { // Blink every 500ms
    previousMillis = currentMillis;
    lcd.clear();
    if (ambulanceScreen == 0) {
      lcd.setCursor(0, 0);
      lcd.print("Fire Engine");
      lcd.setCursor(0, 1);
      lcd.print("on signal !!!");
    } else {
      lcd.setCursor(0, 0);
      lcd.print("Please give");
      lcd.setCursor(0, 1);
      lcd.print("Way !!!");
    }
    ambulanceScreen = 1 - ambulanceScreen; // Toggle between screens
  }
}
