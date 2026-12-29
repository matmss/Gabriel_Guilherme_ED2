// Gabriel Mendes
// Guilherme Matheus
// https://www.tinkercad.com/things/9P35mbB5jUz/editel


bool PTS_1;
bool cicloAtivo = false;  // Controle do ciclo
int potenciometro = 0;
int velocidade = 0;
int contadorPecas = 0;  // Contador de peças retiradas da esteira

const int botaoEmergenciaPin = 10;  // Pino para o botão de emergência

void setup() {
  pinMode(6, INPUT_PULLUP);  
  pinMode(botaoEmergenciaPin, INPUT_PULLUP);  // Botão de emergência
  
  pinMode(11, OUTPUT);  
  pinMode(12, OUTPUT);  
  pinMode(13, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  
  digitalWrite(11, LOW);
  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
  digitalWrite(5, LOW);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);
  
  Serial.begin(9600);  // Inicializa a comunicação serial
}

void loop() {
  PTS_1 = digitalRead(6);  
  bool botaoEmergencia = digitalRead(botaoEmergenciaPin) == LOW;  // Verifica se o botão de emergência foi pressionado
  
  // Se o botão de emergência for pressionado, apaga todos os LEDs e reinicia o ciclo
  if (botaoEmergencia) {
    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    digitalWrite(13, LOW);
    digitalWrite(5, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
    
    cicloAtivo = false;  
    return; 
  }
  
  if (PTS_1 == LOW && !cicloAtivo) {
    cicloAtivo = true;  

    potenciometro = analogRead(A0);  // Leitura do potenciômetro
    velocidade = map(potenciometro, 0, 1023, 0, 255);  
    
    // Ativa os LEDs e motores
    digitalWrite(13, HIGH);
    delay(1000);
    digitalWrite(12, HIGH);
    delay(1000);
    digitalWrite(11, HIGH);
    delay(1000);
    
    digitalWrite(5, HIGH);
    digitalWrite(3, HIGH);
    delay(1000);
    digitalWrite(5, LOW);
    delay(1000);
    digitalWrite(4, HIGH);
    delay(1000);
    
    digitalWrite(11, LOW);
    digitalWrite(12, LOW);
    digitalWrite(13, LOW);
    digitalWrite(5, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);

    contadorPecas++;  // Incrementa o contador de peças retiradas
    Serial.print("+1 Peças retiradas: ");
    Serial.println(contadorPecas);  // Envia o contador pela porta serial

    delay(1000);  // Pausa antes de verificar o botão novamente
  }

  // Quando o ciclo terminar, aguarda pressionar o botão novamente para reiniciar
  if (PTS_1 == HIGH && cicloAtivo) {
    cicloAtivo = false;  // Finaliza o ciclo
  }
}