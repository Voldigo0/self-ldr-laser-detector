
const int LDR=34; 
const int LED_R=2;
const int LED_G=19;
const int LSR=5;
const int SPK=17;
const int sgmPins[7]={32,33,25,26,14,27,13};
const byte numData[10][7] = {
  {0, 0, 0, 0, 0, 0, 1}, // 0
  {1, 0, 0, 1, 1, 1, 1}, // 1
  {0, 0, 1, 0, 0, 1, 0}, // 2
  {0, 0, 0, 0, 1, 1, 0}, // 3
  {1, 0, 0, 1, 1, 0, 0}, // 4
  {0, 1, 0, 0, 1, 0, 0}, // 5
  {0, 1, 0, 0, 0, 0, 0}, // 6
  {0, 0, 0, 1, 1, 1, 1}, // 7
  {0, 0, 0, 0, 0, 0, 0}, // 8
  {0, 0, 0, 0, 1, 0, 0}  // 9
};

int val,TSHD=2500,state=0,detect=0;
void setup() 
{
  pinMode(LDR,INPUT);
  pinMode(LED_R,OUTPUT);
  pinMode(LED_G,OUTPUT);
  pinMode(LSR,OUTPUT);
  pinMode(SPK,OUTPUT);
  digitalWrite(LSR,HIGH);
  for (int i = 0; i < 7; i++)
    pinMode(sgmPins[i], OUTPUT);
}

void loop() 
{
  val=analogRead(LDR);
  Serial.println(val);
  
  if(val<TSHD)
  {
    digitalWrite(LED_R,HIGH);
    detect=1;
    displayDigit(detect);
    tone(SPK,1200);
    delay(150);
    tone(SPK,600);
    delay(150);
    noTone(SPK);
    Serial.print("Laser Interrupted.");
    state=1;
  }
  else 
  {
    if(state==1)
    {
      digitalWrite(LED_R,LOW);
      digitalWrite(LED_G,HIGH);
      detect=0;
      displayDigit(detect);
      delay(300);
      tone(SPK,523);
      delay(150);
      tone(SPK,784);
      delay(300);
      noTone(SPK);
      delay(150);
      digitalWrite(LED_G,LOW);
      state=0;
    }
    else
    {
      digitalWrite(LED_R,LOW);
      detect=0;
      displayDigit(detect);
    }
  }
}

void displayDigit(int num) 
{
  for (int seg=0;seg<7;seg++) 
  {
    digitalWrite(sgmPins[seg], numData[num][seg]);
  }
}
