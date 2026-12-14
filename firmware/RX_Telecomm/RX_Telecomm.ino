// **************   LCD   ***************                                                                            
#include "LiquidCrystal.h" 
LiquidCrystal lcd(D6, D5, D1, D2, D3, D4);

// ************** VARIABLES *************** 
int state;
bool state_flag = true ;
int btn = 13;
int count = 0;
int count2 = 0;
int count3 = 0;
int count4 = 0;
int txt=0;

// ************** SETUP ***************
void setup(){
  lcd.begin(16, 2);
  lcd.clear();
  Serial.begin(9600);
  pinMode(btn,INPUT_PULLUP);
  pinMode(LED_BUILTIN,OUTPUT);
}
  
// ************** LOOP ***************  
void loop(){      
  state = digitalRead(btn);  
  
  if(state == 1 && state_flag == true){
    count++;
  } 
  
  if(state_flag == false){
    digitalWrite(LED_BUILTIN,state);  
    switch(count2){
      case 7:
        txt = txt + (state*1);
        break;
      case 6:
        txt = txt + (state*2);
        break; 
      case 5:
        txt = txt + (state*4);
        break;  
      case 4:
        txt = txt + (state*8);
        break;
      case 3:
        txt = txt + (state*16);
        break;
      case 2:
        txt = txt + (state*32);
        break;
      case 1:
        txt = txt + (state*64);
        break;
      case 0:
        txt = txt + (state*128);
        break;               
    }
    count2++;
  }
  
  if(count >= 8){
    state_flag = false;
  } 
    
  if (count2 == 8){
    state_flag = true;
    count2 = 0;
    count = 0;
    Serial.print(char(txt));
    if (count3<16){
      lcd.setCursor(count3,0);
      lcd.print(char(txt));
    } else {
      lcd.setCursor(count4,1);
      lcd.print(char(txt));
      count4++;
    }  
    count3++;
    if ((count3>=16 and count4>=16) or txt == 64  ){
      lcd.clear();
      count3 = 0;
      count4 = 0;
    }
    txt=0;  
  }
  delay(100);   
}

  
