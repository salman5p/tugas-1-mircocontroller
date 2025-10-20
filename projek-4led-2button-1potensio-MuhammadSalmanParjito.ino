const int led1 = 10;
const int led2 = 11;
const int led3 = 12;
const int led4 = 13;

const int but1 = 2;
const int but2 = 3;

const int potensio = A0;

int jumlahNyala = 0;

int statusUp = HIGH;
int statusDown = HIGH;

void setup()
{
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  
  pinMode(but1, INPUT_PULLUP);
  pinMode(but2, INPUT_PULLUP);

  Serial.begin(9600);
}

void loop()
{
  int butUp = digitalRead(but1);
  int butDown = digitalRead(but2);
  
  int nilaiPotensio = map(analogRead(potensio), 0, 1023, 1000, 100);

  if(butUp == LOW && statusUp == HIGH){
    if(jumlahNyala < 4){
    	jumlahNyala++;
      	delay(300);
    }
  }
  

  if(butDown == LOW && statusDown == HIGH){
    if(jumlahNyala > 0){
    	jumlahNyala--;
      	delay(300); 
    }
  }
  
  statusUp = butUp;
  statusDown = butDown;
  
  if(jumlahNyala >= 1) digitalWrite(led1, HIGH); else digitalWrite(led1, LOW);
  if(jumlahNyala >= 2) digitalWrite(led2, HIGH); else digitalWrite(led2, LOW);
  if(jumlahNyala >= 3) digitalWrite(led3, HIGH); else digitalWrite(led3, LOW);
  if(jumlahNyala >= 4) digitalWrite(led4, HIGH); else digitalWrite(led4, LOW);
  
  delay(nilaiPotensio);

  if(jumlahNyala >= 1) digitalWrite(led1, LOW);
  if(jumlahNyala >= 2) digitalWrite(led2, LOW);
  if(jumlahNyala >= 3) digitalWrite(led3, LOW);
  if(jumlahNyala >= 4) digitalWrite(led4, LOW);
  
  delay(nilaiPotensio);
  
  Serial.print("Jumlah LED yang menyala: ");
  Serial.println(jumlahNyala);

  Serial.print("Kecepatan berkedip: ");
  Serial.println(nilaiPotensio); 
}