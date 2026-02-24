#define LED_1 13 // pin 13 coorresponds to the left LED
#define LED_2 12 // pin 12 cooresponds to the right LED

// setting variables to keep track of the time between blinks
unsigned long prevLED1 = millis();
unsigned long prevLED2 = millis();
unsigned long currTime = millis();

// setting variables to keep track of how long the user wants certain LEDs to blink for
unsigned long intervalLED1 = 500;
unsigned long intervalLED2 = 250;

void setup() {
  pinMode(LED_1, OUTPUT);
  pinMode(LED_2, OUTPUT);
  Serial.begin(9600);
  Serial.println("\nWhat LED? (1 or 2) ");
}

void loop() {
  // multitask between checking for user input and blinking the LEDs
  userInput();
  blink();
}

// take user input to set intervals
void userInput() {
  // check if the user inputted something, otherwise exit
  if (Serial.available() > 0) {

    // take user input
    int userInt = Serial.parseInt();
    // clear newline
    int userInt2 = Serial.parseInt();
    Serial.println("What interval (in msec)? ");

    // wait until user input
    while (Serial.available() <= 0) {
      delay(10);
    }
    if (Serial.available() > 0) {
      // take user input
      userInt2 = Serial.parseInt();
    }

    // set LED intervals based on the given inputs
    if (userInt == 1) {
      intervalLED1 = userInt2;
    } else if (userInt == 2) {
      intervalLED2 = userInt2;
    } 
    // clear newline
    userInt2 = Serial.parseInt();

    // resend original question
    Serial.println("What LED? (1 or 2) ");
  }  
}

// blink LEDs based on their respective intervals
// check if enough time has passed (if it has then switch the LED on or off) and repeat
void blink() {
  currTime = millis();
  // LED 1
  if ((currTime - prevLED1) > intervalLED1) {
    if (digitalRead(LED_1) == HIGH) {
      digitalWrite(LED_1, LOW);
    } else {
      digitalWrite(LED_1, HIGH);
    }
    prevLED1 = prevLED1 + intervalLED1;
  }
  // LED 2
  if ((currTime - prevLED2) > intervalLED2) {
    if (digitalRead(LED_2) == HIGH) {
      digitalWrite(LED_2, LOW);
    } else {
      digitalWrite(LED_2, HIGH);
    }
    prevLED2 = prevLED2 + intervalLED2;
  }
}
