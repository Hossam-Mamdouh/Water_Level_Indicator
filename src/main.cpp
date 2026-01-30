#include "main.h" // Include the main header file

/*
  Arduino IoT Cloud Variables description

  The following variables are automatically generated and updated when changes
  are made to the Thing

  CloudLight Pump;
  int Distance_Value;
  int USG_Value;
  int Water_Level;

  Variables which are marked as READ/WRITE in the Cloud Thing will also have
  functions which are called when their values are changed from the Dashboard.
  These functions are generated with the Thing and added at the end of this
  sketch.
*/

// Variables
char Buffer[5];           // Buffer to hold string values for display.
int Sensor_Value = 18;    // Distance at 100% water level.
int Max_Value = 120;      // Maximum water height in the tank.
int USG = 600;            // Total gallons in the tank.
int duration = 0;         // Variable to store the duration of the echo pulse
float distance = 0.0;     // Variable to store the calculated distance
int Level = 0;            // Current water level.
int Current_Level = 0;    // Current water level.
int Previous_Level = 0;   // Previous water level.
int i;                    // General variable for iteration.
bool Manual_Mode = false; // Manual mode state (enabled/disabled).
bool Pump_State = false;  // Pump state (on/off).
bool Auto_Print = false;  // Control for automatic printing.
bool Manual_Print = true; // Control for manual printing.
double Counter = 0;       // Counter to track time or operations.

LiquidCrystal_I2C lcd(0x27, 20, 4); // Initialize LCD with size 20x4.

void setup() {
  Serial.begin(9600); // Start serial communication.
  delay(1500);        // Delay to allow time for serial monitor to open.
  initProperties();   // Initialize properties for IoT.

  ArduinoCloud.begin(ArduinoIoTPreferredConnection); // Connect to IoT Cloud
  setDebugMessageLevel(2);                           // Set debug message level.
  ArduinoCloud.printDebugInfo();                     // Print debug information.

  pinMode(trig, OUTPUT);              // Set trigger pin as output.
  pinMode(echo, INPUT);               // Set echo pin as input.
  pinMode(Mode_Button, INPUT_PULLUP); // Set mode button with pull-up resistor.
  pinMode(Pump_Button, INPUT_PULLUP); // Set pump button with pull-up resistor.

  // Set LED pins as outputs and turn them off.
  for (i = 2; i <= 8; i++) {
    pinMode(i, OUTPUT);   // Set LED pin as output.
    digitalWrite(i, LOW); // Turn off LED.
  }

  pinMode(Relay_Pin, OUTPUT);       // Set relay pin as output.
  digitalWrite(Relay_Pin, LOW);     // Turn off relay.
  pinMode(Buzzer, OUTPUT);          // Set buzzer pin as output.
  digitalWrite(Buzzer, LOW);        // Turn off buzzer.
  pinMode(INC_Button, INPUT);       // Set increase button as input.
  pinMode(DEC_Button, INPUT);       // Set decrease button as input.
  pinMode(OK_Button, INPUT_PULLUP); // Set OK button with pull-up resistor.

  lcd.init();                // Initialize LCD.
  lcd.backlight();           // Turn on LCD backlight.
  lcd.setCursor(6, 0);       // Move to the beginning of the first line.
  lcd.print("Welcome!");     // Print welcome message.
  lcd.setCursor(5, 1);       // Move to the beginning of the second line.
  lcd.print("XXXXXXXXXX");   // Print project name.
  lcd.setCursor(4, 2);       // Move to the beginning of the third line.
  lcd.print("+11111111111"); // Print phone number.
  delay(2000);               // Delay for 2 seconds.
  lcd.clear();               // Clear the screen.

  // Enter sensor settings using buttons.
  lcd.setCursor(0, 0);       // Set cursor to the beginning of the first line.
  lcd.print("Enter Sensor"); // Print "Enter Sensor"
  lcd.setCursor(0, 1);       // Move to the beginning of the second line.
  lcd.print("Distance:");    // Print "Distance:"
  lcd.setCursor(14, 1);      // Move cursor to position 14.
  lcd.print("Cm");           // Print "Cm"
  sprintf(Buffer, "%03d", Sensor_Value); // Convert sensor distance value to
                                         // string and store in Buffer.
  lcd.setCursor(10, 1);                  // Move cursor to position 10.
  lcd.print(Buffer);                     // Display sensor distance value.

  while (digitalRead(OK_Button) == HIGH) { // Wait for OK button press
    if (digitalRead(INC_Button) == LOW) {  // If increase button is pressed.
      delay(300);                          // Delay 300 milliseconds
      Sensor_Value += 1; // Increase sensor distance value by 1.
      // Convert updated sensor distance value to string and store in Buffer.
      sprintf(Buffer, "%03d", Sensor_Value);
      lcd.setCursor(10, 1); // Move cursor to position 10.
      lcd.print(Buffer);    // Display updated sensor distance value.
    }
    if (digitalRead(DEC_Button) == LOW) { // If decrease button is pressed.
      delay(300);                         // Delay 300 milliseconds
      Sensor_Value -= 1; // Decrease sensor distance value by 1.
      // Convert updated sensor distance value to string and store in Buffer.
      sprintf(Buffer, "%03d", Sensor_Value);

      lcd.setCursor(10, 1); // Move cursor to position 10.
      lcd.print(Buffer);    // Display updated sensor distance value.
    }
  }

  lcd.clear();         // Clear the screen.
  delay(1000);         // Delay for 1 second.
  lcd.setCursor(0, 0); // Move cursor to the beginning of the first line.
  lcd.print("Enter Maximum Water"); // Print "Enter Maximum Water"
  lcd.setCursor(0, 1);              // Move to the beginning of the second line.
  lcd.print("Hight:");              // Print "Height"
  lcd.setCursor(11, 1);             // Move cursor to position 11.
  lcd.print("Cm");                  // Print "Cm"

  // Convert maximum water height value to string and store in Buffer
  sprintf(Buffer, "%03d", Max_Value);
  lcd.setCursor(7, 1); // Move cursor to position 7.
  lcd.print(Buffer);   // Display maximum water height value on the screen

  while (digitalRead(OK_Button) == HIGH) { // Wait for OK button press
    if (digitalRead(INC_Button) == LOW) {  // If increase button is pressed
      delay(300);                          // Delay 300 milliseconds
      Max_Value = Max_Value + 1;          // Increase maximum water height value
      sprintf(Buffer, "%03d", Max_Value); // Update value in Buffer
      lcd.setCursor(7, 1);                // Move cursor to position 7.
      lcd.print(Buffer);                  // Print updated value on screen
    }
    if (digitalRead(DEC_Button) == LOW) { // If decrease button is pressed
      delay(300);                         // Delay 300 milliseconds
      Max_Value = Max_Value - 1;          // Decrease maximum water height value
      sprintf(Buffer, "%03d", Max_Value); // Update value in Buffer
      lcd.setCursor(7, 1);                // Move cursor to position 7.
      lcd.print(Buffer);                  // Print updated value on screen
    }
  }

  lcd.clear();            // Clear the screen.
  delay(1000);            // Delay for 1 second.
  lcd.setCursor(0, 0);    // Move cursor to the beginning of the first line.
  lcd.print("Enter USG"); // Print "Enter USG" message
  lcd.setCursor(0, 1);    // Move cursor to the beginning of the second line.
  lcd.print("Value:");    // Print "Value"
  lcd.setCursor(12, 1);   // Move cursor to position 12.
  lcd.print("USG");       // Print "USG"

  // Convert USG value to text and store in Buffer
  sprintf(Buffer, "%04d", USG);
  lcd.setCursor(7, 1); // Move cursor to position 7.
  lcd.print(Buffer);   // Display USG value on screen

  // Wait for OK button to be pressed
  while (digitalRead(OK_Button) == HIGH) {
    if (digitalRead(INC_Button) == LOW) {
      delay(300);                   // Delay 300 milliseconds
      USG = USG + 1;                // Increase USG value
      sprintf(Buffer, "%04d", USG); // Update value in Buffer
      lcd.setCursor(7, 1);          // Move cursor to position 7.
      lcd.print(Buffer);            // Print updated value on screen
    }
    if (digitalRead(DEC_Button) == LOW) { // If decrease button is pressed
      delay(300);                         // Delay 300 milliseconds
      USG = USG - 1;                      // Decrease USG value
      sprintf(Buffer, "%04d", USG);       // Update value in Buffer
      lcd.setCursor(7, 1);                // Move cursor to position 7.
      lcd.print(Buffer);                  // Print updated value on screen
    }
  }

  lcd.clear();              // Clear the screen.
  lcd.setCursor(0, 0);      // Move cursor to the beginning of the first line.
  lcd.print("Level    : "); // Print "Level"
  lcd.setCursor(0, 1);      // Move cursor to the beginning of the second line.
  lcd.print("Pump     : OFF"); // Print pump state (off)
  lcd.setCursor(0, 2);      // Move cursor to the beginning of the third line.
  lcd.print("Distance : "); // Print "Distance"
  lcd.setCursor(0, 3);      // Move cursor to the beginning of the fourth line.
  lcd.print("Gallons  : "); // Print "Gallons"
}

void loop() {
  ArduinoCloud.update(); // Update cloud state
  // Read mode button state and determine if manual mode is enabled
  Manual_Mode = !(digitalRead(Mode_Button));

  if (Manual_Mode == false) { // If mode is not manual (i.e., automatic)
    if (Auto_Print == true) { // If automatic printing is enabled
      Serial.println("Manual Mode is OFF"); // Print status in Serial Monitor
      lcd.clear();                          // Clear screen
      lcd.setCursor(0, 0); // Move cursor to the beginning of the first line.
      lcd.print("Level    : "); // Print "Level"
      lcd.setCursor(0, 1); // Move cursor to the beginning of the second line.
      lcd.print("Pump     : OFF"); // Print pump: off
      lcd.setCursor(0, 2); // Move cursor to the beginning of the third line.
      lcd.print("Distance : "); // Print "Distance"
      lcd.setCursor(0, 3); // Move cursor to the beginning of the fourth line.
      lcd.print("Gallons  : "); // Print "Gallons"
      Auto_Print = false;       // Disable automatic printing
      Manual_Print = true;      // Enable manual printing
    }

    Get_Distance(); // Call function to get distance

    // Water level 100%
    if (distance <= Sensor_Value) {
      digitalWrite(LED_100, HIGH); // Turn on LED 100%
      digitalWrite(LED_80, HIGH);  // Turn on LED 80%
      digitalWrite(LED_70, HIGH);  // Turn on LED 70%
      digitalWrite(LED_50, HIGH);  // Turn on LED 50%
      digitalWrite(LED_30, HIGH);  // Turn on LED 30%
      digitalWrite(LED_20, HIGH);  // Turn on LED 20%
      digitalWrite(LED_10, HIGH);  // Turn on LED 10%
      Display(100, distance);      // Display 100% level and distance
      Level = 100;                 // Set water level to 100%

      if (Pump_State == true) {              // If pump is running
        Serial.println("Stopping the pump"); // Print "Stopping pump"
        Pump_State = false;                  // Stop pump state
        lcd.setCursor(11, 1);         // Move cursor to appropriate position
        lcd.print("OFF");             // Update screen to show "OFF"
        digitalWrite(Relay_Pin, LOW); // Stop relay operation
      }
    }

    // Water level 80%
    else if (distance <= (Sensor_Value + (0.2 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, HIGH); // Turn on LED 80%
      digitalWrite(LED_70, HIGH); // Turn on LED 70%
      digitalWrite(LED_50, HIGH); // Turn on LED 50%
      digitalWrite(LED_30, HIGH); // Turn on LED 30%
      digitalWrite(LED_20, HIGH); // Turn on LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(80, distance);      // Display 80% level and distance
      Level = 80;                 // Set water level to 80%
    }
    // Water level 70%
    else if (distance <= (Sensor_Value + (0.3 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, HIGH); // Turn on LED 70%
      digitalWrite(LED_50, HIGH); // Turn on LED 50%
      digitalWrite(LED_30, HIGH); // Turn on LED 30%
      digitalWrite(LED_20, HIGH); // Turn on LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(70, distance);      // Display 70% level and distance
      Level = 70;                 // Set water level to 70%
    }
    // Water level 50%
    else if (distance <= (Sensor_Value + (0.5 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, LOW);  // Turn off LED 70%
      digitalWrite(LED_50, HIGH); // Turn on LED 50%
      digitalWrite(LED_30, HIGH); // Turn on LED 30%
      digitalWrite(LED_20, HIGH); // Turn on LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(50, distance);      // Display 50% level and distance
      Level = 50;                 // Set water level to 50%
    }
    // Water level 30%
    else if (distance <= (Sensor_Value + (0.7 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, LOW);  // Turn off LED 70%
      digitalWrite(LED_50, LOW);  // Turn off LED 50%
      digitalWrite(LED_30, HIGH); // Turn on LED 30%
      digitalWrite(LED_20, HIGH); // Turn on LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(30, distance);      // Display 30% level and distance
      Level = 30;                 // Set water level to 30%
    }
    // Water level 20%
    else if (distance <= (Sensor_Value + (0.8 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, LOW);  // Turn off LED 70%
      digitalWrite(LED_50, LOW);  // Turn off LED 50%
      digitalWrite(LED_30, LOW);  // Turn off LED 30%
      digitalWrite(LED_20, HIGH); // Turn on LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(20, distance);      // Display 20% level and distance
      Level = 20;                 // Set water level to 20%
    }
    // Water level 10%
    else if (distance <= (Sensor_Value + (0.9 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, LOW);  // Turn off LED 70%
      digitalWrite(LED_50, LOW);  // Turn off LED 50%
      digitalWrite(LED_30, LOW);  // Turn off LED 30%
      digitalWrite(LED_20, LOW);  // Turn off LED 20%
      digitalWrite(LED_10, HIGH); // Turn on LED 10%
      Display(10, distance);      // Display 10% level and distance
      Level = 10;                 // Set water level to 10%
    }
    // Water level 0% (empty)
    else if (distance <= (Sensor_Value + (1.0 * Max_Value))) {
      digitalWrite(LED_100, LOW); // Turn off LED 100%
      digitalWrite(LED_80, LOW);  // Turn off LED 80%
      digitalWrite(LED_70, LOW);  // Turn off LED 70%
      digitalWrite(LED_50, LOW);  // Turn off LED 50%
      digitalWrite(LED_30, LOW);  // Turn off LED 30%
      digitalWrite(LED_20, LOW);  // Turn off LED 20%
      digitalWrite(LED_10, LOW);  // Turn off LED 10%
      Display(0, distance);       // Display 0% level and distance
      Level = 0;                  // Set water level to 0%
    }

    // If water level <= 10% and pump is stopped
    if ((Level <= 10) && (Pump_State == false)) {
      Serial.println("Starting the pump"); // Print "Starting pump"
      Pump_State = true;                   // Set pump state to running
      lcd.setCursor(11, 1);          // Move cursor to appropriate position
      lcd.print("ON ");              // Update screen to show "ON"
      digitalWrite(Relay_Pin, HIGH); // Turn on relay
      Empty(); // Call function to start process when tank is full
    }

    Previous_Level = Current_Level; // Save previous water level
    Current_Level = Level;          // Update current water level
    Water_Level = Current_Level;    // Save current water level

    // If current water level is different from previous level
    if (Current_Level != Previous_Level) {
      if (Current_Level > Previous_Level)
        Level_Up(); // If level increased
      else
        Level_Down(); // If level decreased
    }
  } else {                               // If mode is manual
    Serial.println("Manual Mode is ON"); // Print "Manual mode is on"
    Auto_Print = true;                   // Enable automatic printing
    if (Manual_Print == true) {          // If manual printing is enabled
      Manual_Print = false;              // Disable manual printing
      lcd.clear();                       // Clear screen
      lcd.setCursor(0, 0); // Move cursor to the beginning of the first line.
      lcd.print("Manual Mode: ON"); // Print "Manual mode: on"
      lcd.setCursor(0, 1); // Move cursor to the beginning of the second line.
      lcd.print("Pump is : OFF"); // Print pump state (off)
    }

    // If pump button is pressed
    if (digitalRead(Pump_Button) == 0) {     // If pump button is pressed
      if (Pump_State == false) {             // If pump is stopped
        Serial.println("Starting the pump"); // Print "Starting pump"
        Pump_State = true;                   // Set pump state to running
        Pump = Pump_State;                   // Update Pump variable
        lcd.setCursor(11, 1);          // Move cursor to appropriate position
        lcd.print("ON ");              // Update screen to show "ON"
        digitalWrite(Relay_Pin, HIGH); // Turn on relay
      }
    } else {                                 // If pump button is not pressed
      if (Pump_State == true) {              // If pump is running
        Serial.println("Stopping the pump"); // Print "Stopping pump"
        digitalWrite(Relay_Pin, LOW);        // Turn off relay
        Pump_State = false;                  // Set pump state to stopped
        Pump = Pump_State;                   // Update Pump variable
        lcd.setCursor(11, 1); // Move cursor to appropriate position
        lcd.print("OFF");     // Update screen to show "OFF"
      }
    }
  }

  delay(140); // Delay 140 milliseconds
  ++Counter;  // Increment counter

  // If counter value equals 12000000 and current water level <= 10%
  if ((Counter == 12000000) && Current_Level <= 10) {
    Counter = 0;                  // Reset counter
    digitalWrite(Relay_Pin, LOW); // Turn off relay
    Pump = false;                 // Set Pump variable to false
    digitalWrite(Buzzer, HIGH);   // Turn on buzzer
    lcd.clear();                  // Clear screen
    lcd.setCursor(4, 0);          // Move cursor to appropriate position
    lcd.print("Please check");    // Print "Please check"
    lcd.setCursor(3, 1);          // Move cursor to appropriate position
    lcd.print("the Water Pump");  // Print "the Water Pump"
  }
}

/*******************************************************/
void Get_Distance(void) {
  // Measure distance and display it on serial monitor
  digitalWrite(trig, HIGH); // Send trigger pulse
  delayMicroseconds(20);    // Wait for short duration
  digitalWrite(trig, LOW);  // Stop trigger pulse

  duration = pulseIn(echo, HIGH);   // Calculate duration of echo pulse
  distance = (duration / 2) / 29.0; // Calculate distance based on time
  Serial.print("Distance = ");      // Print distance label
  Serial.print(distance);           // Print distance value
  Serial.println(" cm");            // Print unit
  Distance_Value = (int)distance;   // Convert distance to integer value
}

void Display(int Level, int Distance) {
  lcd.setCursor(11, 0); // Position cursor at appropriate place on screen
  lcd.print(Level);     // Display water level
  lcd.setCursor(11, 2); // Position cursor to display distance
  lcd.print(Distance);  // Display distance

  // Position percentage symbol based on water level
  if (Level == 100) {      // If level is 100%
    lcd.setCursor(15, 0);  // Position cursor accordingly
    lcd.print("%");        // Print percentage symbol
  } else if (Level == 0) { // If level is 0%
    lcd.setCursor(13, 0);  // Position cursor accordingly
    lcd.print("  %");      // Print percentage symbol with extra space
  } else {                 // For levels between 1% and 99%
    lcd.setCursor(14, 0);  // Position cursor accordingly
    lcd.print(" %");       // Print percentage symbol with single space
  }

  // Position "Cm" display based on distance
  if (Distance >= 100) {  // If distance is 100 cm or more
    lcd.setCursor(15, 2); // Position cursor accordingly
    lcd.print("Cm");      // Print "Cm"
  } else {                // If distance is less than 100 cm
    lcd.setCursor(13, 2); // Position cursor accordingly
    lcd.print(" Cm");     // Print "Cm" with extra space
  }

  lcd.setCursor(11, 3);              // Position cursor to display value
  lcd.print("    ");                 // Clear previous value
  lcd.setCursor(11, 3);              // Position cursor to display value
  int value = (Level / 100.0) * USG; // Calculate amount in USG based on level
  lcd.print(value);                  // Display calculated USG value
  USG_Value = value;                 // Update USG value
}
void Level_Up(void) {
  // Execute action when water level rises
  Serial.println("Level UP"); // Print status in Serial Monitor
  digitalWrite(Buzzer, HIGH); // Turn on buzzer
  delay(500);                 // Wait for 500 milliseconds
  digitalWrite(Buzzer, LOW);  // Turn off buzzer
  delay(500);                 // Wait for 500 milliseconds
  digitalWrite(Buzzer, HIGH); // Turn on buzzer again
  delay(500);                 // Wait for 500 milliseconds
  digitalWrite(Buzzer, LOW);  // Turn off buzzer
  delay(500);                 // Wait for 500 milliseconds
}

void Level_Down(void) {
  // Execute action when water level drops
  Serial.println("Level DOWN"); // Print status in Serial Monitor
  for (i = 0; i < 10; i++)      // Repeat buzzer 10 times
  {
    digitalWrite(Buzzer, HIGH); // Turn on buzzer
    delay(100);                 // Short delay
    digitalWrite(Buzzer, LOW);  // Turn off buzzer
    delay(100);                 // Short delay
  }
  digitalWrite(Buzzer, HIGH); // Turn on buzzer for longer duration
  delay(1000);                // Wait for 1 second
  digitalWrite(Buzzer, LOW);  // Turn off buzzer
}

void Empty(void) {
  // Execute action when tank is empty
  Serial.println("Tank is Empty"); // Print status in Serial Monitor
  digitalWrite(Buzzer, HIGH);      // Turn on buzzer for 5 seconds
  delay(5000);                     // Wait for 5 seconds
  digitalWrite(Buzzer, LOW);       // Turn off buzzer
}