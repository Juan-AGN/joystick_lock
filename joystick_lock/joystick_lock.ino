const int sticky = 0;
const int stickx = 1;

int lecturax = 0;
int lecturay = 0;

bool beaten = true;

const int ledg1 = 8;
const int ledg2 = 9;
const int ledg3 = 10;
const int ledg4 = 11;
const int ledb = 12;
const int ledr = 13;
const int button = 2;

const int up = 0;
const int down = 2;
const int left = 1;
const int right = 3;
const int undefined = -1;

const int delay_joystick = 300;

int current_comb[4] = {undefined, undefined, undefined, undefined};

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(ledg1, OUTPUT);
  pinMode(ledg2, OUTPUT);
  pinMode(ledg3, OUTPUT);
  pinMode(ledg4, OUTPUT);
  pinMode(ledb, OUTPUT);
  pinMode(ledr, OUTPUT);
  pinMode(button, INPUT_PULLUP);
}

int readstick() {
  int x = analogRead(stickx);
  int y = analogRead(sticky);

  if (y >= 900 && x >= 400 && x <= 600)
    return (up);
  else if (y <= 100 && x >= 400 && x <= 600)
    return (down);
  else if (x >= 900 && y >= 400 && y <= 600)
    return (right);
  else if (x <= 100 && y >= 400 && y <= 600)
    return (left);
  return (undefined);
}

void turnonled(int led) {
  if (led == ledg1)
    digitalWrite(ledg1, HIGH);
  else if (led == ledg2)
    digitalWrite(ledg2, HIGH);
  else if (led == ledg3)
    digitalWrite(ledg3, HIGH);
  else if (led == ledg4)
    digitalWrite(ledg4, HIGH);
  else if (led == ledb)
    digitalWrite(ledb, HIGH);
  else if (led == ledr)
    digitalWrite(ledr, HIGH);
}

void turnoffled(int led) {
  if (led == ledg1)
    digitalWrite(ledg1, LOW);
  else if (led == ledg2)
    digitalWrite(ledg2, LOW);
  else if (led == ledg3)
    digitalWrite(ledg3, LOW);
  else if (led == ledg4)
    digitalWrite(ledg4, LOW);
  else if (led == ledb)
    digitalWrite(ledb, LOW);
  else if (led == ledr)
    digitalWrite(ledr, LOW);
}

void turnonled_array(int array_element) {
  if (array_element == 0)
    digitalWrite(ledg1, HIGH);
  else if (array_element == 1)
    digitalWrite(ledg2, HIGH);
  else if (array_element == 2)
    digitalWrite(ledg3, HIGH);
  else if (array_element == 3)
    digitalWrite(ledg4, HIGH);
}

void turnoffled_all() {
  digitalWrite(ledg1, LOW);
  digitalWrite(ledg2, LOW);
  digitalWrite(ledg3, LOW);
  digitalWrite(ledg4, LOW);
  digitalWrite(ledb, LOW);
  digitalWrite(ledr, LOW);
}

void turnoffled_all_green() {
  digitalWrite(ledg1, LOW);
  digitalWrite(ledg2, LOW);
  digitalWrite(ledg3, LOW);
  digitalWrite(ledg4, LOW);
}

void reset_array(int array[4]) {
  for (int i = 0; i < 4; i++) {
    array[i] = undefined;
  }
}

int setnewcode() {
  bool cod_set = false;
  int current = undefined;
  int i = 0;

  while (cod_set == false)
  {
    current = readstick();
    if (digitalRead(button) == LOW)
    {
      turnoffled_all_green();
      i = 0;
      reset_array(current_comb);
      turnonled(ledr);
      delay(50);
      turnoffled(ledr);
      delay(50);
    }
    else if (current != undefined)
    {
      current_comb[i] = current;
      turnonled_array(i);
      delay(delay_joystick);
      if (i >= 3)
        cod_set = true;
      i ++;
    }
  } 
}

int guesscode() {
  bool cod_guess = false;
  int current = undefined;
  int i = 0;

  while (cod_guess == false)
  {
    current = readstick();
    if (current == current_comb[i])
    {
      if (i >= 3)
        cod_guess = true;
      turnonled_array(i);
      delay(delay_joystick);
      i ++;
    }
    else if (digitalRead(button) == LOW || current != undefined)
    {
      turnoffled_all_green();
      i = 0;
      turnonled(ledr);
      delay(50);
      turnoffled(ledr);
      delay(50);
    }
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  if (beaten == false)
  {
    guesscode();
    turnoffled_all_green();
    beaten = true;
  }
  else
  {
    turnoffled(ledb);
    setnewcode();
    turnoffled_all_green();
    turnonled(ledb);
    beaten = false;
  }
}
