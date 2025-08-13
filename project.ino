#define BLYNK_TEMPLATE_ID "TMPL2tEq1kx3c"
#define BLYNK_TEMPLATE_NAME "Smart Window and Door Protection  For Rain System"
#define BLYNK_AUTH_TOKEN "Haib3Nd0OMB_9Yb_uFpWXaPXjpehYHj1"


#define BLYNK_PRINT Serial
#include <WiFi.h>
// #include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

BlynkTimer timer;

//BLYNK APP AND INTENET CONNECTIONS
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "iphone 16";
char pass[] = "cuuke51159";


////////////////
#include <ESP32Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // Change address if needed

// Initialize Servo Motors
Servo servo2;
Servo servo3;
Servo servo1;

#include <DHT.h>
 #include <DHT_U.h>
 #define DHTPIN 15
#define DHTTYPE DHT11   
DHT dht(DHTPIN, DHTTYPE);

// Pin Definitions
 #define rainSensorPin  25 // Rain sensor analog pin
const int relayPin = 32;      // Relay pin
const int buzzerPin = 2;      // Buzzer pin
const int redLedPin = 4;      // Red LED pin
const int greenLedPin = 5;    // Green LED pin


#define VPIN_BUTTON_1    V1

BLYNK_WRITE(VPIN_BUTTON_1) {
  int toggleState_1 = param.asInt();
  if(toggleState_1 == 1){
    digitalWrite(relayPin, HIGH);

  }
  else { 
        digitalWrite(relayPin, LOW);
  }
}

#define VPIN_BUTTON_1  V4

BLYNK_WRITE(VPIN_BUTTON_1) {
  int toggleState_1 = param.asInt();
  if(toggleState_1 == 1){
    servo1.write(0);
    servo2.write(0);
    servo3.write(90);

  }
  else { 
     servo1.write(90);
    servo2.write(90);
    servo3.write(0);

  }
}
 


const int switchPin = 19; // The pin number where your switch is connected
void setup() {
  servo1.attach(12);
  servo2.attach(33);
  servo3.attach(14);

  // Set Pin Modes
  pinMode(rainSensorPin,INPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  Serial.begin(9600);
  pinMode(switchPin, INPUT); // Set the switch pin as input with internal pull-up resistor

    servo1.write(0);
    servo2.write(0);
    servo3.write(90);
  // Initialize LCD
  lcd.init(); // Initialize the LCD
  lcd.backlight(); // Turn on the backlight
  lcd.print("Rain Sensor");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
 
 Serial.begin(9600);
 dht.begin();
  // Set Initial State
  digitalWrite(relayPin, HIGH); // Relay OFF initially
  digitalWrite(buzzerPin, LOW); // Buzzer OFF
  digitalWrite(redLedPin, LOW); // Red LED OFF
  digitalWrite(greenLedPin, HIGH); // Green LED ON

  delay(2000); // Initial delay


   Blynk.begin(auth, ssid, pass);

  WiFi.begin(ssid, pass);
  {
    delay(1000);
    Serial.print(".");
//    lcd.clear();
  }
  Serial.println("WiFi connected");
  
    Serial.println("Ready");    //Test the serial monitor
  //  timer.setInterval(100L, maprain);
  timer.setInterval(200L,temp);
    
}

void loop() {
  int switchRead = digitalRead(switchPin); // Read the state of the switch
  //Serial.println(switchRead); // Print the state to serial monitor
     
   if (switchRead == 1) { // If using INPUT_PULLUP, pressed is usually LOW
   Blynk.run();
    timer.run();
   }
   else if(switchRead == 0){ 
      maprain();
   }
//   temp()  

  // digitalWrite(green,HIGH);
// rain();
 //float temperature = dht.readTemperature();  // read temperature in Celsius  // temperature in Celsius
 // float humidity = dht.readHumidity(); //read humidity //humidity declaration
}

void maprain(){
int rainSensorValue = digitalRead(rainSensorPin);
int maprain=map(rainSensorValue,1,0,0,1);
Serial.println(maprain);
 Blynk.virtualWrite(V0, maprain);
  Serial.println(rainSensorValue);

  // Check if Rain is Detected (Analog value threshold can be adjusted)
  if (maprain ==1) { // Rain detected (value == 1)
    // Move Servo Motors to 90 degrees
     Blynk.virtualWrite(V3, "rain started");
    Blynk.logEvent("rain","WARNNG! Roobaa imaaday "); //Enter your Event 


    servo1.write(0);
    servo2.write(0);
    servo3.write(90);

    // Turn Relay OFF (LOW)
    // digitalWrite(relayPin, LOW);

    // Turn ON Buzzer and Red LED
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);

    // Display Message on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Rain Detected!");
    lcd.setCursor(0, 1);
    lcd.print("Rain is started");
        delay(500);

  } else { // No Rain Detected
    // Move Servo Motors to 0 degrees
    Blynk.virtualWrite(V3, " NO rain");
    servo1.write(90);
    servo2.write(90);
    servo3.write(0);

    // Turn Relay ON (HIGH)

    // Turn OFF Buzzer and Red LED
    digitalWrite(buzzerPin, LOW);
    digitalWrite(redLedPin, LOW);
    digitalWrite(greenLedPin, HIGH);

    // Display Message on LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("No Rain");
    lcd.setCursor(0, 1);
    lcd.print("All Systems OK");
    delay(900);
  }

}

void temp(){  
  float temperature = dht.readTemperature(); // Read temperature in Celsius
  int humidity = dht.readHumidity();
   Blynk.virtualWrite(V2, temperature);
   Blynk.virtualWrite(V3, humidity);

    lcd.setCursor(9, 0);
  lcd.print("T: ");
  lcd.setCursor(11, 0);
  lcd.print(temperature);   
  Serial.print("T: ");
  Serial.println(temperature);
  Serial.println(" °C"); 
    delay (1000);
  if (temperature < 31) {
    // Increase motor speed
    // Blynk.logEvent("rain","WARNNG! Roobaa imaa rabo "); //Enter your Event 
 
    //digitalWrite(relay1, HIGH);  // Set motor direction (forward)
  }

  else {
    // Decrease motor speed

  //  digitalWrite(relay1, LOW);  // Set motor direction (forward)

  }

}