#include <LiquidCrystal_I2C.h>

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver srituhobby = Adafruit_PWMServoDriver();

#define servo1 0
#define servo2 1
#define servo3 2
#define servo4 3

LiquidCrystal_I2C lcd(0x27, 16, 2);

int arm=1; //Activates arm

void setup()
{
  //Motor control
  pinMode(8, OUTPUT);//Input 1
  pinMode(7, OUTPUT);//Input 2
  pinMode(9, OUTPUT);//Enable 1&2
  pinMode(11, OUTPUT);//Input 3
  pinMode(12, OUTPUT);//Input 4
  pinMode(10, OUTPUT);//Enable 3&4

  // IR sensors
  pinMode(22, INPUT); 
  pinMode(24, INPUT); 
  pinMode(26, INPUT);
  pinMode(28, INPUT);
  pinMode(30, INPUT);
  pinMode(31, INPUT);
  pinMode(33, INPUT);
  pinMode(35, INPUT);
  pinMode(38, INPUT);
  pinMode(40, INPUT);


  //Buttons
  pinMode(48, INPUT_PULLUP); //Button 1
  pinMode(50, INPUT_PULLUP); //Button 2
  pinMode(52, INPUT_PULLUP); //Button 3

  //Serial comms
  Serial.begin(9600);

  //LCD
  lcd.init(); // initialize the lcd
  lcd.backlight();

  //Arm
  srituhobby.begin();
  srituhobby.setPWMFreq(60);

}

void loop()
{
  int i = 0; // counter

  int button1 = digitalRead(48);
  int button2 = digitalRead(50);
  int button3 = digitalRead(52);

  String Item1[3] = {"Sugar","Salt","Potato"};
  String Item2[5] = {"Salt","Pepper","Tomato","Chilli","Onion"};
  String Item3[4] = {"Onion","Sugar","Lettuce","Pepper"};
  
  if(button1 == LOW){
    
    Serial.println(Item1[i]);
    Serial.write(i);

    lcd.clear();                 // clear display
    lcd.setCursor(4, 0);         // move cursor to   (0, 0)
    lcd.print(Item1[i]);        // print message at (0, 0)     // move cursor to   (2, 1)
    delay(2000);                 // display the above for two seconds

    M_Forward();
  
}

    int Sugar = digitalRead(22);
    int Salt = digitalRead(24);
    int Pepper = digitalRead(26);
    int Chilli = digitalRead(28);
    int Egg = digitalRead(30);
    int Potato = digitalRead(32);
    int Tomato = digitalRead(34);
    int Turmeric = digitalRead(36);
    int Garlic = digitalRead(38);
    int Onion = digitalRead(40);

    if (Sugar == LOW && Item1[i] == "Sugar") {
        Serial.println("Match: Sugar detected!");
        M_Stop();
        delay(2000);
        Serial.write(arm);
        delay(4000);
        M_Backward();
        stop=1;
    }

    if (Salt == LOW && Item1[i] == "Salt") {
        Serial.println("Match: Salt detected!");
    }
    if (Pepper == LOW && Item1[i] == "Pepper") {
        Serial.println("Match: Pepper detected!");
    }
    if (Chilli == LOW && Item1[i] == "Chilli") {
        Serial.println("Match: Chilli detected!");
    }
    if (Egg == LOW && Item1[i] == "Egg") {
        Serial.println("Match: Egg detected!");
    }
    if (Potato == LOW && Item1[i] == "Potato") {
        Serial.println("Match: Potato detected!");
    }
    if (Tomato == LOW && stop == 1) {
        Serial.println("Match: Tomato detected!");
        M_Stop();
    }
    if (Turmeric == LOW && Item1[i] == "Turmeric") {
        Serial.println("Match: Turmeric detected!");
    }
    if (Garlic == LOW && Item1[i] == "Garlic") {
        Serial.println("Match: Garlic detected!");
    }
    if (Onion == LOW && Item1[i] == "Onion") {
        Serial.println("Match: Onion detected!");
    }
    delay(500);
    
}

void M_Forward() //Moves motors forward
{
    digitalWrite(8,LOW);
    digitalWrite(7,HIGH);
    analogWrite(9, 100);

    digitalWrite(11, LOW);
    digitalWrite(12, HIGH);
    analogWrite(10, 100);
}

void M_Stop() //Stops motors
{
    digitalWrite(8,LOW);
    digitalWrite(7,LOW);
    analogWrite(9, 0);

    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    analogWrite(10, 0);
}

void M_Backward() //Moves motor backwards
{
    digitalWrite(8,HIGH);
    digitalWrite(7,LOW);
    analogWrite(9, 100);

    digitalWrite(11, HIGH);
    digitalWrite(12, LOW);
    analogWrite(10, 100);
}




