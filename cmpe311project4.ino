/* The intent of this program is for the student to explore how to do asynchronous
    Non-blocking programming. To this end, this program 
    queries the user across the serial port what LED and what 
    interval should that LED blink with. There are 2 LEDs, and each LED
    can blink at different rates. 
    Additionally, for the second part of the project the student must implement a 
    cyclic executive task manager to provide better scalability for the desgin.
    Additionally, for the third part of the project, the student must implement
    a DC motor-driven fan operated by a PWM signal. 
    For the fourth part of the project, the student must replace the software of the 
    previous design with one that behaves identically but uses the facilities of FreeRTOS.
   Who: Peter Young
   When: 4/23/2026
   */

#include <Arduino_FreeRTOS.h> // including freeRTOS header file

#define LED_1 13 // pin 13 corresponds to LED 1
#define LED_2 12 // pin 12 corresponds to LED 2
#define BUTTON 8 // pin 8 corresponds to the button
#define FAN 3 // pin 3 corresponds to the fan

// setting variables to keep track of how long the user wants certain LEDs to blink for
volatile long intervalLED1 = 500;
volatile long intervalLED2 = 250;

// function prototypes
void userInput(void *pvParameters);
void blinkLED1(void *pvParameters);
void blinkLED2(void *pvParameters);
void fan(void *pvParameters);

void setup() {
  // set pin modes
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  pinMode(FAN, OUTPUT);
  analogWrite(FAN, 0);

  Serial.begin(9600); // set baud rate
  Serial.println("\nWhat LED? (1 or 2) "); // ask initial question to user

  //create tasks
  xTaskCreate(userInput, "userInput", 128, NULL, 0, NULL);
  xTaskCreate(blinkLED1, "blinkLED1", 128, NULL, 0, NULL);
  xTaskCreate(blinkLED2, "blinkLED2", 128, NULL, 0, NULL);
  xTaskCreate(fan, "fan", 128, NULL, 0, NULL);
  vTaskStartScheduler();
}

// take user input to set intervals
void userInput(void *pvParameters) {
  // setting integers to track LED ids and intervals
  int userInt = 0; // user inputted LED id
  int userInt2 = 0; // user inputted LED interval
  // setting boolean to track the last question asked to the user
  bool secondQ = false;

  while (true) {
    // check if the user inputted something, otherwise exit
    if (Serial.available() > 0) {

      // check what the last question asked was to determine which value to change
      if (secondQ == false) {
        // if the first question was last asked update LED number
        userInt = Serial.parseInt();
        // set flag and ask second question
        secondQ = true;
        Serial.println("What interval (in msec)? ");
        // clear newline from input buffer
        Serial.parseInt();
        
      } else {
        // otherwise set the LED interval
        userInt2 = Serial.parseInt();
        // set LED intervals based on the given inputs
        if (userInt == 1) {
          intervalLED1 = userInt2;
        } else if (userInt == 2) {
          intervalLED2 = userInt2;
        } 
        // set flag and ask first question again
        secondQ = false;
        Serial.println("What LED? (1 or 2) ");
        // clear newline from input buffer
        Serial.parseInt();
      }
    }  
  }
}

// blink LEDs based on their respective intervals
// check if enough time has passed (if it has then switch the LED on or off) and repeat
// LED 1
void blinkLED1(void *pvParameters) {
  while (true) {
    // switch from high to low and vice versa after the inputted interval
    digitalWrite(LED_1, LOW);
    vTaskDelay(pdMS_TO_TICKS(intervalLED1));
    digitalWrite(LED_1, HIGH);
    vTaskDelay(pdMS_TO_TICKS(intervalLED1));
  }
}
// LED 2
void blinkLED2(void *pvParameters) {
  while (true) {
    // switch from high to low and vice versa after the inputted interval
    digitalWrite(LED_2, LOW);
    vTaskDelay(pdMS_TO_TICKS(intervalLED2));
    digitalWrite(LED_2, HIGH);
    vTaskDelay(pdMS_TO_TICKS(intervalLED2));
  }
}

// operate fan speed loop based on button input
void fan(void *pvParameters) {
  // setting enum for fan speed
  enum fanSpeeds {OFF, LOWU, MEDU, HIG, MEDD, LOWD};
  // setting variable to track fan state
  fanSpeeds fanState = OFF;
  //setting boolean to track button holding
  bool buttonHeld = false;

  while (true) {
    // check if the button is off or being held for a long time and return if so
    if ((digitalRead(BUTTON) == LOW)) {
      buttonHeld = false;
    // change speed if the button is pressed but not being held
    } else if (buttonHeld == false) {
      // next fan state
      switch (fanState) {
        case OFF:
          fanState = LOWU;
          break;
        case LOWU:
          fanState = MEDU;
          break;
        case LOWD:
          fanState = OFF;
          break;
        case MEDU:
          fanState = HIG;
          break;
        case MEDD:
          fanState = LOWD;
          break;
        case HIG:
          fanState = MEDD;
          break;
      }
      // adjust motor speed based on fan state
      switch (fanState) {
        case OFF:
          analogWrite(FAN, 0);
          break;
        case LOWU:
        case LOWD:
          analogWrite(FAN, 50);
          break;
        case MEDU:
        case MEDD:
          analogWrite(FAN, 100);
          break;
        case HIG:
          analogWrite(FAN, 200);
          break;
      }
      // set button flag
      buttonHeld = true;
      //Serial.println("Button pressed");
      //Serial.println(fanState);
    }
  }
}

void loop() {} // unneeded because using freeRTOS
