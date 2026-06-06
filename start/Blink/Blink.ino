/* 
	LED Blink, Teensyduino 
*/

// Teensy 3.0 has the LED on pin 13 (digital)
const int ledPin = 13;
const int yellow = 4;
const int red = 23;
const int green = 21;
const int switch1 = 2;

// the setup() method runs once, when the sketch starts

void setup() {
  // initialize the digital pin as an output.
  pinMode(ledPin, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(switch1, INPUT_PULLUP);
  pinMode(red , OUTPUT);
  pinMode(green , OUTPUT);
}

// the loop() methor runs over and over again, as long as the board has power
 
void loop() {
  
  // change brightness with pot red
  int switchState = digitalRead(switch1);
  int potvalue = analogRead(A8);
  int brightness = map(potvalue , 0 , 1023 , 0 , 255 );
  analogWrite(red , brightness);
  
  //switch between green and yellow
  if(switchState == LOW){
  digitalWrite(green, HIGH);
  digitalWrite(yellow, LOW);
  }
  else{  
  digitalWrite(yellow, HIGH);
  digitalWrite(green, LOW);  // set the LED off
  }
  
 //internal led 
  digitalWrite(ledPin, HIGH);
  delay(1000);
  digitalWrite(ledPin, LOW);
  delay(1000);
}

