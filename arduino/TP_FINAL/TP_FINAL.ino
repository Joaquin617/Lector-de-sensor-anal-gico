/*Objetivo: Desarrollar un programa Arduino que permita la compilación de mediciones de un sensor, simulado mediante un potenciómetro, a intervalos de tiempo configurables por el usuario.

Requisitos del Proyecto:

    1) Configuración de Intervalos de Tiempo:
El usuario final debe poder configurar el intervalo de tiempo entre mediciones utilizando un teclado (keypad).              LISTO
El intervalo debe ser ajustable en cualquier momento durante la operación del dispositivo.                                  LISTO
    2) Visualización del Tiempo Real:
El dispositivo debe mostrar la hora actual en tiempo real.                                                                  LISTO
La hora debe ser ajustable por el usuario utilizando el teclado (keypad).                                                   LISTO

    3) Almacenamiento de Mediciones:
Las mediciones deben almacenarse en la memoria EEPROM del dispositivo.
Cada registro debe incluir la hora exacta (hora, minuto y segundo) en que se tomó la medición.
    4) Revisión de Mediciones Anteriores:
El usuario debe poder acceder y visualizar las mediciones pasadas a través del teclado (keypad).

Entregables:
Código fuente del programa Arduino.
Diagrama de conexión de componentes (potenciómetro, keypad, display LCD, y EEPROM).

Materiales:
Arduino UNO
Display LCD 16x2
Keypad*/
#include <LiquidCrystal.h> //Librería del Display LCD 16x2
#include <EEPROM.h> //Librería de EEPROM
#include <Keypad.h> //Librería del Keypad
#include <EEPROM.h>

#define CANTSUPERINDICES 4
#define DIRSI 0

unsigned long refm = 0; //Referencia tasa
unsigned long refTiempo  = 0;
unsigned long tasaSensor = 1000; //Tiempo entre mediciones en milisegundos

int segundo;
int minuto;
int hora;
int datoSensor; //Valor del potenciometro 
int pinSensor = A5; //Linea para pines
int cantRegistros=0;
int SI = EEPROM.read(DIRSI);
int I = EEPROM.read(SI);

char tecla;

bool tTasa = true;

LiquidCrystal lcd(2, 3, 4, 5, 6, 7); //Setup del display

//Setup del keypad:

  const byte ROWS = 4;
  const byte COLS = 4;

  char keys [ROWS][COLS] = { //Asigna el caracter que corresponde a que fila y columna.

    {'1','2','3','A'},
    {'4','5','6','B'},
    {'7','8','9','C'},
    {'*','0','#','D'}

  };

  byte rowPins[ROWS] = {13, 12, 11, 10};
  byte colPins[COLS] = {A0, A1, A2, A3};

  Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );
//---------------------------------------------------------------------------------------------------

void borrarTodasLasMediciones(){
  EEPROM.write(DIRSI, 1);
  EEPROM.write(1, 5);
}

void setup() {

  Serial.begin(9600); //Tasa de refresco del monitor
  lcd.begin(16,2); //Tamaño del display

  if(EEPROM.read(DIRSI) == 255){
    EEPROM.write(DIRSI,1);
    EEPROM.write(1,5);
  }

  borrarTodasLasMediciones();
  EEPROM.write(DIRSI, 1);
  EEPROM.write(1, 5);
  //Borra todas las mediciones.

  lcd.setCursor(0,0);
  lcd.print("TP Integrador");

  lcd.setCursor(0,1);
  lcd.print("de Lucio");

  delay(4000);
  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Tomas Consoli");

  lcd.setCursor(0,1);
  lcd.print("Joaquin R.T.");

  delay(4000);
  lcd.clear();

  configReloj();
  configurarTasa();
}
//---------------------------------------------------------------------------------------------------
void loop() {
  
  reloj();
  mostrarReloj_LCD(0,0);
  mostrarReloj_Serial();

  medicion();
  mostrarMedicion_LCD(9,1);
  mostrarMedicion_Serial();

  mostrar_tasaSensor(9,0);

  tecla = keypad.getKey();

  switch(tecla){
    case 'A':
      configReloj();
        break;
    case 'B':
      configurarTasa();
        break;
    case 'C':
      verRegistrosMediciones(0,0);
        break;
  }
}
//---------------------------------------------------------------------------------------------------
void reloj(){

  if(millis() - refTiempo >= 1000){

    refTiempo += 1000;
    segundo++;

    if(segundo >= 60){
      segundo = 0;
      minuto++;
    }

    if(minuto >= 60){
      minuto = 0;
      hora++;
    }

    if(hora >= 24){
      hora = 0;
    }
  }
}
//---------------------------------------------------------------------------------------------------

void mostrarReloj_Serial(){

  Serial.print(" "); //Separo la hora de la medicion.
  Serial.print(hora);
  Serial.print(":");
  Serial.print(minuto);
  Serial.print(":");
  Serial.print(segundo);
  Serial.print(" - ");
  Serial.print(tasaSensor);
  Serial.print(" - ");
  Serial.print(tecla);
  Serial.println("------"); //Hago el intro para que se escriba uno abajo del otro.
}

void mostrarReloj_LCD(int posX, int posY){

  lcd.setCursor(posX, posY);

  if(hora < 10) lcd.print("0");
    lcd.print(hora);
    lcd.print(":");

  if(minuto < 10) lcd.print("0");
    lcd.print(minuto);
    lcd.print(":");

  if(segundo < 10) lcd.print("0");
    lcd.print(segundo);
}
//---------------------------------------------------------------------------------------------------
void medicion(){

  if (millis() - refm >= tasaSensor){
    refm += tasaSensor; //Suma e iguala: refm = refm + tasaSensor
    datoSensor = analogRead(pinSensor);
    escribirRegistroEEPROM(hora, minuto, segundo, datoSensor);
    int SI = EEPROM.read(DIRSI);//
    int I = EEPROM.read(SI);

    Serial.print("SI: ");
    Serial.println(SI);
    Serial.print("I: ");
    Serial.println(I);
  }
}

void mostrarMedicion_LCD(int posX, int posY){

  lcd.setCursor(posX, posY); 
  lcd.print("SR ");

  if(datoSensor >= 1000){
    lcd.print(datoSensor);
  }
  else if(datoSensor >= 100){
    lcd.print("0");
    lcd.print(datoSensor);
  }
  else if(datoSensor >= 10){
    lcd.print("00");
    lcd.print(datoSensor);
  }
  else{
    lcd.print("000");
    lcd.print(datoSensor);
  }
}

void mostrarMedicion_Serial(){

  Serial.print("ValPot = ");
  Serial.print(datoSensor);
}

void mostrar_tasaSensor(int posX, int posY){

  if(tTasa == true){ //Muestra tasaSensor en milisegundos

    lcd.setCursor(posX, posY); 
    lcd.print("ts ");

    if(tasaSensor >= 1000){
      lcd.print(tasaSensor);
    }
    else if(tasaSensor >= 100){
      lcd.print("0");
      lcd.print(tasaSensor);
    }
    else if(tasaSensor >= 10){
      lcd.print("00");
      lcd.print(tasaSensor);
    }
    else{
      lcd.print("000");
      lcd.print(tasaSensor);
    }
  }
  else if(tTasa == false){ //Muestra tasaSensor en segundos

    lcd.setCursor(posX, posY); 
    lcd.print("TS ");

    if(tasaSensor/1000 >= 1000){
      lcd.print(tasaSensor/1000);
    }
    else if(tasaSensor/1000 >= 100){
      lcd.print("0");
      lcd.print(tasaSensor/1000);
    }
    else if(tasaSensor/1000 >= 10){
      lcd.print("00");
      lcd.print(tasaSensor/1000);
    }
    else{
      lcd.print("000");
      lcd.print(tasaSensor/1000);
    }
  }
}
//---------------------------------------------------------------------------------------------------

unsigned long leerKeypad(int digitosMax, int posX, int posY, bool D){

  unsigned long valorFinal = 0;
  int digitosIntroducidos = 0;

  while (digitosIntroducidos < digitosMax){

    lcd.setCursor(posX + digitosIntroducidos, posY);
    lcd.blink();

    tecla = keypad.getKey();

    if (tecla >= '0' && tecla <= '9'){
      int digito = tecla - '0';
      valorFinal = valorFinal * 10 + digito;
      lcd.print(tecla);
      digitosIntroducidos++;
    }
    else if (tecla == 'D' && D == true){
      break;
    }
  }

  lcd.noBlink();
  tecla = NO_KEY;
  return valorFinal;
}
//---------------------------------------------------------------------------------------------------

void configurarTasa(){

  while(keypad.getKey() != NO_KEY);
  tecla = NO_KEY;

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("'A' para ms (ts)");
  lcd.setCursor(0,1);
  lcd.print("'B' para Seg(TS)");

  while(tecla != 'A' && tecla != 'B'){

    tecla = keypad.getKey();

    if(tecla == 'A'){

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Editar ts(ms):");
      tTasa = true;

      unsigned long nuevaTasa = leerKeypad(4, 0, 1, true);

      if(nuevaTasa > 0){
        tasaSensor = nuevaTasa;
      }

      break;
    }

    if(tecla == 'B'){

      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Editar TS(Seg):");
      tTasa = false;

      unsigned long nuevaTasa = leerKeypad(4, 0, 1, true);

      if(nuevaTasa > 0){
        tasaSensor = nuevaTasa * 1000;
      }

      break;
    }

    if (tecla == 'D') break;
  }
  
  lcd.clear();
}
//---------------------------------------------------------------------------------------------------

void configReloj(){

  bool valido = false;

  while(!valido){

    lcd.clear();

    lcd.setCursor(0,0);
    lcd.print("Editar Hora:");

    lcd.setCursor(0,1);
    lcd.print("__:__:__");

    hora    = leerKeypad(2,0,1,false);
    minuto  = leerKeypad(2,3,1,false);
    segundo = leerKeypad(2,6,1,false);

    if(hora < 24 && minuto < 60 && segundo < 60){
      valido = true;
    }
    else{
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Hora invalida");
      delay(2000);
    }
  }

  refTiempo = millis();
  lcd.clear();
}
//---------------------------------------------------------------------------------------------------

int escribirRegistroEEPROM(int hora, int minuto, int segundo, uint16_t datoSensor){
  uint8_t datoSensorByH = datoSensor >> 8;
  uint8_t datoSensorByL = datoSensor & 0xFF;
    
  int SI = EEPROM.read(DIRSI);//
  int I = EEPROM.read(SI);

  EEPROM.write(I, hora);
  I++;
  EEPROM.write(I, minuto);
  I++;
  EEPROM.write(I, segundo);
  I++;
  EEPROM.write(I, datoSensorByH);
  I++;
  EEPROM.write(I, datoSensorByL);
  I++;
  EEPROM.write(SI, I);

  if(I >= 255){
    SI++;
    EEPROM.write(DIRSI, SI);
    EEPROM.write(SI, 5);
  }

  if(SI >= 4){
    EEPROM.write(DIRSI, 1);
    EEPROM.write(1, 5);
  }
  cantRegistros=cantRegistros+1;
  if (cantRegistros>=45){
    cantRegistros=0;
  }
  return I;
}
//---------------------------------------------------------------------------------------------------
void leerRegistro(int registroALeer){

  if(registroALeer < 0 || registroALeer >= cantRegistros){
    return;
  }

  int direccion = registroALeer * 5;

  hora    = EEPROM.read(direccion++);
  minuto  = EEPROM.read(direccion++);
  segundo = EEPROM.read(direccion++);

  byte datoSensorByH = EEPROM.read(direccion++);
  byte datoSensorByL = EEPROM.read(direccion++);

  datoSensor = ((uint16_t)datoSensorByH << 8) | datoSensorByL;
}
//---------------------------------------------------------------------------------------------------

void verRegistrosMediciones(int posX, int posY){

  lcd.clear();

  if(cantRegistros == 0){

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Sin registros");
    delay(1500);
    lcd.clear();
    return;
  }

  int registroActual = 1;

  while(keypad.getKey() != NO_KEY);
  tecla = NO_KEY;

  while(tecla != 'D'){

    leerRegistro(registroActual);
    lcd.setCursor(0,0);
    lcd.print("Registro ");
    lcd.print(registroActual);
    lcd.print("/");
    lcd.print(cantRegistros);
    
    mostrarReloj_LCD(0,1);
    mostrarMedicion_LCD(9,1);

    tecla = keypad.getKey();

    if(tecla == 'A' && registroActual < cantRegistros){
      registroActual++;
      delay(200);
    }

    if(tecla == 'B' && registroActual > 1){
      registroActual--;
      delay(200);
    }

    lcd.setCursor(8,1);
    lcd.print(" ");
  }

  lcd.clear();
}