// ************** VARIABLES *************** 
const unsigned int txtSize = 100;
int dataPin = 8;
int transmisionTime = 50;
bool flag;

// ************** SETUP ***************
void setup(){
  Serial.begin(9600);
  pinMode(LED_BUILTIN,OUTPUT); 
  pinMode(dataPin,OUTPUT);
}

// ************** LOOP ***************
void loop() {
  
  while (Serial.available() > 0){
    static char message[txtSize];
    static unsigned int posMsg = 0;
    char inByte = Serial.read();
    
    if (inByte != '\n' && posMsg < (txtSize - 1)) {
      message[posMsg] = inByte;
      posMsg++;
    }else{
      message[posMsg]='\0';
      Serial.println(message);
      String myText = message;
      
      for(int i=0; i<myText.length(); i++){
        char miChar = myText.charAt(i); 

        for(int x=0;x<=7;x++){
          digitalWrite(LED_BUILTIN,1);
          delay(transmisionTime);
        }
        
        for(int i=7; i>=0; i--){
          byte bytes = bitRead(miChar,i);
          delay(transmisionTime);
          digitalWrite(LED_BUILTIN,bytes);
          digitalWrite(dataPin,bytes);
          Serial.print(bytes, BIN);
          if(i == 0){
            if(bytes == 0){
              flag = false;
            }else{
              flag = true;
            }
          }
        }
        
        for(int x=0;x<=7;x++){          
          if(x==0){
            if(flag==true){
              digitalWrite(LED_BUILTIN,1);
            }else{
              digitalWrite(LED_BUILTIN,0);
            }
          }else{
            digitalWrite(LED_BUILTIN,0);
          }
          delay(transmisionTime);
        }
      }
    Serial.println();
    posMsg = 0;
    }
  }
}
