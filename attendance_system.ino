#include <LiquidCrystal.h>
#include <Keypad.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {A0,A1,A2,A3};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String ids[10] = {
  "1001","1002","1003","1004","1005",
  "1006","1007","1008","1009","1010"
};

String names[10] = {
  "Jenee","Durga","Arjun","Priya","Kavin",
  "Hari","Divya","Surya","Nila","Akash"
};

int attendanceCount[10] = {0};
bool markedToday[10] = {false};

String inputID = "";
bool viewMode = false;
bool resetMode = false;

void setup() {
  lcd.begin(16,2);
  Serial.begin(9600);

  lcd.print("Attendance");
  lcd.setCursor(0,1);
  lcd.print("System");

  delay(2000);

  lcd.clear();
  lcd.print("Enter ID:");
}

void loop() {

  char key = keypad.getKey();

  if (!key) return;


  if (key == 'A') {
    int total = 0;

    for(int i=0;i<10;i++) {
      if(markedToday[i]) total++;
    }

    lcd.clear();
    lcd.print("Total Present");
    lcd.setCursor(0,1);
    lcd.print(total);

    delay(3000);

    lcd.clear();
    lcd.print("Enter ID:");
    return;
  }

  
  if (key == 'B') {
    viewMode = true;
    inputID = "";

    lcd.clear();
    lcd.print("View ID:");
    return;
  }

  
  if (key == 'D') {
    resetMode = true;
    inputID = "";

    lcd.clear();
    lcd.print("Password:");
    return;
  }

  
  if (key == '*') {
    inputID = "";

    lcd.clear();
    lcd.print("Enter ID:");
    return;
  }

 
  if (key == '#') {

   
    if(resetMode){

      if(inputID == "9999"){

        for(int i=0;i<10;i++){
          markedToday[i] = false;
        }

        lcd.clear();
        lcd.print("Reset Done");

        Serial.println("Attendance Reset");
      }
      else{
        lcd.clear();
        lcd.print("Wrong Password");
      }

      delay(2000);

      resetMode = false;
      inputID = "";

      lcd.clear();
      lcd.print("Enter ID:");
      return;
    }

   
    if(viewMode){

      bool found = false;

      for(int i=0;i<10;i++){

        if(inputID == ids[i]){

          lcd.clear();
          lcd.print(names[i]);

          lcd.setCursor(0,1);
          lcd.print("Count:");
          lcd.print(attendanceCount[i]);

          found = true;
          break;
        }
      }

      if(!found){
        lcd.clear();
        lcd.print("Invalid ID");
      }

      delay(3000);

      viewMode = false;
      inputID = "";

      lcd.clear();
      lcd.print("Enter ID:");
      return;
    }

   
    bool found = false;

    for(int i=0;i<10;i++){

      if(inputID == ids[i]){

        found = true;

        if(markedToday[i]){

          lcd.clear();
          lcd.print("Already");
          lcd.setCursor(0,1);
          lcd.print("Marked");
        }
        else{

          attendanceCount[i]++;
          markedToday[i] = true;

          lcd.clear();
          lcd.print("Welcome");

          lcd.setCursor(0,1);
          lcd.print(names[i]);

          Serial.print(names[i]);
          Serial.println(" Attendance Marked");
        }

        break;
      }
    }

    if(!found){

      lcd.clear();
      lcd.print("Invalid ID");

      Serial.println("Invalid ID");
    }

    delay(2500);

    inputID = "";

    lcd.clear();
    lcd.print("Enter ID:");
    return;
  }

 
  inputID += key;

  lcd.setCursor(0,1);
  lcd.print("                ");

  lcd.setCursor(0,1);
  lcd.print(inputID);
}