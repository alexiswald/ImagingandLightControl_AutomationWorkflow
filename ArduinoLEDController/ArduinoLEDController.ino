// Receives commands from a Python scheduler (ArduinoDawnDuskScheduler.py, currently supports startdawn/startdusk). 
// Additional commands have been added for use in behavioral experiments (be sure to add them to the Python scheduler).

String command;


#define lightLed 9

//const byte LEDPin = 9;
const byte LowBrightness = 0; // this is 0 brightness
const byte Bright = 25;
const byte DayBright = 255; // this is full brightness

void setup() {
  Serial.begin(9600);
  pinMode(lightLed, OUTPUT);

  delay(2000);

  Serial.println("Type Command (startdawn, daypulse, startdusk, nightpulse, holdnight, holdday)");
}

void loop() {
  if (Serial.available()) {
    command = Serial.readStringUntil('\n');
    command.trim();
    if (command.equals("startdawn")) {
      // at StartDawn instruction, will slowly increase brightness to DayBright over 1hr (3600000ms+/-),
      for (int brightness = LowBrightness; brightness < DayBright; brightness++)
      {
        analogWrite(lightLed, brightness);
        delay(3600000 / (DayBright - LowBrightness));
        }
 
// then hold that value (DayBright) until next time command...
    }

    else if (command.equals("daypulse")) {
      // at DayPulse instruction, will do 5 repeats of 1 sec Bright,1 sec Dark, then hold at DayBright.
      analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
        analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
         analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
          analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
           analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
            analogWrite(lightLed, DayBright);
       
// then hold end value (DayBright) until next time command...  
    }

//hold day light conditions until next command
    else if (command.equals("holdday")) {
      // at HoldDay instruction, will maintain day light intensity (DayBright).
      analogWrite(lightLed, DayBright); delay(1000);
    }

//hold night light conditions until next command
    else if (command.equals("holdnight")) {
      // at HoldNight instruction, will maintain night light intensity (LowBrightness).
      analogWrite(lightLed, LowBrightness); delay(1000);
    }
    
    else if (command.equals("startdusk")) {
      // at StartDusk instruction, will fade to dark (LowBrightness)  over 1hr (3600000ms),
      for (int brightness = DayBright; brightness >= LowBrightness; brightness--)
        {
          analogWrite(lightLed, brightness);
          delay(3600000 / (DayBright - LowBrightness));
        }

// then hold end value (LowBrightness) until next time command...
    }
    else if (command.equals("nightpulse")) {
      // at NightPulse instruction, will do 5 repeats of 1 sec Bright,1 sec Dark
      analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
        analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
         analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
          analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);
           analogWrite(lightLed, Bright); delay(1000);  analogWrite(lightLed, LowBrightness); delay(1000);

 // then hold end value (LowBrightness) until next time command...
    }
    else {
      Serial.println("somefin went wrong");
    }
    Serial.print("Command: ");
    Serial.println(command);
  }
}
