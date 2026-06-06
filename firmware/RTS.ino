 /* Basic RTS Example

   You must select Real-Time Systems from the "Tools > USB Type" menu

   Optional: LEDs, button and potentiometer should be connected to pins mentioned below.

*/

/*****************************************************************************************
					TODO 5 Begin
*****************************************************************************************/

const int boardLed = 13;				// LED on Teensy board
const int redPin = 23;					// Red LED
const int greenPin = 21;				// Green LED
const int yellowPin = 4;				// Yellow LED
const int buttonPin = 2;				// Push Button
const int potentioPin = A8;                             // Pin for Potentiometer

/*****************************************************************************************
					TODO 5 End
*****************************************************************************************/
int val = 0;

void setup() {
/*****************************************************************************************
					TODO 6 Begin
*****************************************************************************************/
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(buttonPin, INPUT);
  pinMode(boardLed, OUTPUT);
/*****************************************************************************************
					TODO 6 End
*****************************************************************************************/
}

void loop() {
  digitalWrite(boardLed, HIGH);
  delay(100);
  digitalWrite(boardLed, LOW);
  delay(100);
}

/*****************************************************************************************
					TODO 7 Begin
*****************************************************************************************/

void read_cmd(uint8_t wValue, uint8_t wIndex)
{
  switch(wIndex)
  {
     case 0:
	analogWrite(redPin,wValue);
	break;
     case 1:
	analogWrite(yellowPin,wValue);
	break;
     case 2:
	analogWrite(greenPin,wValue);
	break;
  }
  
}
void write_cmd(uint8_t *reply_value, uint8_t wIndex)
{
  switch(wIndex)
  {
     case 0:
	int var;
        var=analogRead(buttonPin);
	reply_value=(uint8_t)&var;
	break;
     case 1:
	int potvalue;
        potvalue=analogRead(potentioPin);
	reply_value=(uint8_t *)potvalue;
	break;
  }
}



/*****************************************************************************************
					TODO 7 End
*****************************************************************************************/

