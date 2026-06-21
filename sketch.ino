#define red_input 2
#define green_input 3
#define blue_input 4
#define red_output 21
#define green_output 20
#define blue_output 19
bool last_r=HIGH;
bool last_g=HIGH;
bool last_b=HIGH;
bool current_r=HIGH;
bool current_g=HIGH;
bool current_b=HIGH;
int test_r=0;
int test_g=0;
int test_b=0;

void setColor(int out, int state);
void set_0();
void set_test();
void new_valeu();
void chang_value();
void test();
bool second_test();
void RGP(int out);

void setup() {
  Serial.begin(115200);
  Serial.println("We Get started!!");
  pinMode(red_input, INPUT_PULLUP);
  pinMode(green_input, INPUT_PULLUP);
  pinMode(blue_input, INPUT_PULLUP);
  pinMode(red_output, OUTPUT);
  pinMode(green_output, OUTPUT);
  pinMode(blue_output, OUTPUT);
}

void loop() {
  set_0();
  test();

  if(test_r==1){
    RGP(red_output);
    }
  if(test_g==1){
    RGP(green_output);
    }
  if(test_b==1){
    RGP(blue_output);
    }

  delay(10);
}

void setColor(int out, int state){
  analogWrite(out, state);
}

void set_0(){
  setColor(red_output, 0);
  setColor(green_output, 0);
  setColor(blue_output, 0);
}

void set_test(){
  test_r=0;
  test_g=0;
  test_b=0;
}

void new_valeu(){
  current_r=digitalRead(red_input);
  current_g=digitalRead(green_input);
  current_b=digitalRead(blue_input);
}

void chang_value(){
  last_r=current_r;
  last_g=current_g;
  last_b=current_b;

}

void test(){
  new_valeu();
  set_test();
  if(last_r==HIGH && current_r==LOW){
    test_r=1;
    }
  if(last_g==HIGH && current_g==LOW){
    test_g=1;
    }
  if(last_b==HIGH && current_b==LOW){
    test_b=1;
    }
  chang_value();
}

bool second_test(){
  test();
    if(test_r==1){
    setColor(red_output, 0);
    return true;
    }
    else if(test_g==1){
    setColor(green_output, 0);
    return true;
    }
    else if(test_b==1){
    setColor(blue_output, 0);
    return true;
    }
    return false;
}
void RGP(int out){
  for(int i=0; i<=255; i+=5){
    setColor(out, i);
    delay(20);
    if(second_test())
      return;
  }

  for(int i=0; i<=100; i++){
  delay(10);
  if(second_test())
    return;
  }
  
  for(int i=255; i>=0; i-=5){
    setColor(out, i);
    delay(20);
    if(second_test())
      return;
  }
}
