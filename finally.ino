#define vermelho 13
#define amarelo 12
#define verde 11
#define verdesegundo 10
int LED = 8;
// Variáveis para o semáforo
unsigned long previousMillisSemaforo = 0;
const long intervalVermelho = 10000; // 10 segundos
const long intervalVerde = 10000;    // 10 segundos
const long intervalAmarelo = 5000;   // 5 segundos
int estadoSemaforo = 0; // 0: Vermelho, 1: Verde, 2: Amarelo

// Variáveis para o sensor de luz
int luz;
int proto2Data;
const int pinoSensorLuz = A0;
const int pinoSaidaDigital = 2;


void setup() {
  Serial.begin(9600);
  pinMode(pinoSaidaDigital, OUTPUT);
  pinMode(vermelho, OUTPUT);
  pinMode(amarelo, OUTPUT);
  pinMode(verde, OUTPUT);
  pinMode(LED, OUTPUT);
}

void loop() {
  
  unsigned long currentMillis = millis();

  // --- 1. Lógica do Sensor de Luz (Executa constantemente) ---
  luz = analogRead(pinoSensorLuz);
  if (luz < 20) {
    digitalWrite(pinoSaidaDigital, HIGH);
    digitalWrite(LED, HIGH);
    // Usamos Serial.print sem delay para não travar o loop
    Serial.println("Sensor: Abaixo de 20 (B)");
  } else {
    digitalWrite(pinoSaidaDigital, LOW);
    Serial.println("Sensor: Acima de 20 (A)");
  }

  // --- 2. Lógica do Semáforo (Executa em paralelo usando millis) ---
  if (estadoSemaforo == 0) { // Estado: Vermelho
    digitalWrite(vermelho, HIGH);
    digitalWrite(verde, LOW);
    digitalWrite(amarelo, LOW);
    
    if (currentMillis - previousMillisSemaforo >= intervalVermelho) {
      previousMillisSemaforo = currentMillis;
      estadoSemaforo = 1; // Muda para Verde
      Serial.println("Semáforo: MUDOU PARA VERDE");
    }
  } 
  else if (estadoSemaforo == 1) { // Estado: Verde
    digitalWrite(vermelho, LOW);
    digitalWrite(verdesegundo, HIGH);
    digitalWrite(verde, HIGH);
    digitalWrite(amarelo, LOW);
    
    if (currentMillis - previousMillisSemaforo >= intervalVerde) {
      previousMillisSemaforo = currentMillis;
      estadoSemaforo = 2; // Muda para Amarelo
      Serial.println("Semáforo: MUDOU PARA AMARELO");
    }
  } 
  else if (estadoSemaforo == 2) { // Estado: Amarelo
    digitalWrite(vermelho, LOW);
    digitalWrite(verde, LOW);
    digitalWrite(amarelo, HIGH);
    
    if (currentMillis - previousMillisSemaforo >= intervalAmarelo) {
      previousMillisSemaforo = currentMillis;
      estadoSemaforo = 0; // Volta para Vermelho
      Serial.println("Semáforo: MUDOU PARA VERMELHO");
    }
  }
}

