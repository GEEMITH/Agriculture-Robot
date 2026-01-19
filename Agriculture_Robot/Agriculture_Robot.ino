#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(); // Initialize PCA9685

#define servoMIN 150  // Minimum pulse length
#define servoMAX 600  // Maximum pulse length

#define SERVO1 0  // Soil moisture sensor servo
#define SERVO2 1  // Digging servo
#define SERVO3 2  // Seed dropping servo

// Soil Moisture Sensor Pins
#define SOIL_DO 4   // Digital Output Pin (Dry/Wet Indicator)
#define SOIL_AO A2  // Analog Output Pin (Moisture Level)

// Water Pump (Relay Module) Pin
#define WATER_PUMP 3 

// Buzzer pin
#define BUZZER 5 

#define enA 10 // Enable1 L298 Pin enA 
#define in1 9  // Motor1 L298 Pin in1 
#define in2 8  // Motor1 L298 Pin in2 
#define in3 7  // Motor2 L298 Pin in3 
#define in4 6  // Motor2 L298 Pin in4 
#define enB 5  // Enable2 L298 Pin enB 

#define R_S A0 // IR sensor Right
#define L_S A1 // IR sensor Left

int speedA = 60; // Speed for Motor1 (0-255)
int speedB = 60; // Speed for Motor2 (0-255)

void setup() {
    pinMode(R_S, INPUT);  
    pinMode(L_S, INPUT);  
    pinMode(enA, OUTPUT);
    pinMode(in1, OUTPUT);
    pinMode(in2, OUTPUT);
    pinMode(in3, OUTPUT);  
    pinMode(in4, OUTPUT);
    pinMode(enB, OUTPUT);

    analogWrite(enA, speedA); // Set initial speed
    analogWrite(enB, speedB);
    delay(1000);


        Serial.begin(9600);
    pinMode(BUZZER, OUTPUT);
    pinMode(SOIL_DO, INPUT);
    pinMode(SOIL_AO, INPUT);
    pinMode(WATER_PUMP, OUTPUT);

    // Ensure pump is OFF at the start (HIGH for active LOW relays)
    digitalWrite(WATER_PUMP, HIGH);
    
    pwm.begin();
    pwm.setPWMFreq(60); // Set frequency for servos

    Serial.println("Servo Test Initialized...");
}

void loop() {  
    if ((digitalRead(R_S) == 0) && (digitalRead(L_S) == 0)) { 
      forword(); 
      }   
    if ((digitalRead(R_S) == 1) && (digitalRead(L_S) == 0)) { 
      turnRight(); 
      }  
    if ((digitalRead(R_S) == 0) && (digitalRead(L_S) == 1)) { 
      turnLeft(); 
      }  
    if ((digitalRead(R_S) == 1) && (digitalRead(L_S) == 1)) { 
      Stop(); 
      performAgriculturalTasks();
      delay(1000); // Wait before repeating
      
      }
}



void performAgriculturalTasks() {
    Serial.println("Performing Agricultural Tasks...");
    
    // Step 1: Lower Soil Moisture Sensor
    buzz(1);
    Serial.println("Lowering Soil Moisture Sensor...");
    pwm.setPWM(SERVO1, 0, angleToPulse(90));  // Lower sensor
    delay(1000);

    // Step 2: Dig Hole
    buzz(2);
    Serial.println("Digging Hole...");
    pwm.setPWM(SERVO2, 0, angleToPulse(160)); // Move to dig position
    delay(1000);
    pwm.setPWM(SERVO2, 0, angleToPulse(160));  // Reset to neutral position
    delay(1000);

    // Step 3: Drop Seed
    buzz(3);
    Serial.println("Dropping Seed...");
    pwm.setPWM(SERVO3, 0, angleToPulse(60));  // Move to drop position
    delay(1000);
    pwm.setPWM(SERVO3, 0, angleToPulse(60));  // Reset to neutral position
    delay(1000);

    // Step 4: Check Soil Moisture
    buzz(4);
    Serial.println("Checking Soil Moisture...");
    int soilDigital = digitalRead(SOIL_DO);
    int soilAnalog = analogRead(SOIL_AO);

    Serial.print("Soil Moisture Level (Analog): ");
    Serial.println(soilAnalog);

    // If soil is dry, activate the water pump
    if (soilDigital == HIGH || soilAnalog < 400) { 
        Serial.println("Soil is DRY! Starting Water Pump...");
        buzz(2);
        digitalWrite(WATER_PUMP, LOW); // Relay ON (active LOW)
        delay(1000);  // Pump water for 100ms
        digitalWrite(WATER_PUMP, HIGH); // Relay OFF (active LOW)
        Serial.println("Watering Done.");
    } else {
        Serial.println("Soil is already moist. No need to water.");
    }

    // Step 5: *Lifting Soil Moisture Sensor Back (Now at the END)*
    buzz(5);
    Serial.println("Lifting Soil Moisture Sensor...");
    delay(1000);  // Wait for all tasks to complete
    pwm.setPWM(SERVO1, 0, angleToPulse(90)); // Move back *after everything is done*
    delay(1000);

    Serial.println("Agricultural Task Completed.");
}

// Convert angle (0-180) to PCA9685 pulse value
int angleToPulse(int angle) {
    return map(angle, 0, 180, servoMIN, servoMAX);
}

void buzz(int sound) {
    for (int i = 0; i < sound; i++) {
        digitalWrite(BUZZER, HIGH);
        delay(200);
        digitalWrite(BUZZER, LOW);
        delay(200);
    }
}

void forword() {
    analogWrite(enA, speedA); 
    analogWrite(enB, speedB); 
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
}

void turnRight() {
    analogWrite(enA, speedA / 2);  // Reduce speed for smoother turning
    analogWrite(enB, speedB);  
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
}

void turnLeft() {
    analogWrite(enA, speedA);  
    analogWrite(enB, speedB / 2); // Reduce speed for smoother turning
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
}

void Stop() {
    analogWrite(enA, 0);
    analogWrite(enB, 0);
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    
    delay(5000); // Stop for 5 seconds
}
