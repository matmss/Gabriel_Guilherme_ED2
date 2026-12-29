// Gabriel Mendes
// Guilherme Matheus
// https://www.tinkercad.com/things/9P35mbB5jUz/editel


bool PTS_1;
bool cicloAtivo = false;  // Controle do ciclo
int potenciometro = 0;
int velocidade = 0;
bool motor5Ligado = false;
bool motor3Ligado = false;
bool motor9Ligado = false;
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
  pinMode(9, OUTPUT);
  
  digitalWrite(11, LOW);
  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
  digitalWrite(5, LOW);
  digitalWrite(3, LOW);
  digitalWrite(9, LOW);
  
  Serial.begin(9600);  // Inicializa a comunicação serial
}

// Apaga todos os LEDs e desliga os motores
void desligaSaidas() {
  motor5Ligado = false;
  motor3Ligado = false;
  motor9Ligado = false;
  digitalWrite(11, LOW);
  digitalWrite(12, LOW);
  digitalWrite(13, LOW);
  digitalWrite(5, LOW);
  digitalWrite(3, LOW);
  digitalWrite(9, LOW);
}

// Lê o potenciômetro e aplica a velocidade (PWM) aos motores ligados.
void atualizaMotores() {
  potenciometro = analogRead(A0);  // Leitura do potenciômetro
  velocidade = map(potenciometro, 0, 1023, 0, 255);
  analogWrite(5, motor5Ligado ? velocidade : 0);
  analogWrite(3, motor3Ligado ? velocidade : 0);
  analogWrite(9, motor9Ligado ? velocidade : 0);
}

bool emergenciaPressionada() {
  return digitalRead(botaoEmergenciaPin) == LOW;
}

// Espera o tempo indicado atualizando a velocidade e verificando o botão de emergência.
// Se ele for pressionado, desliga tudo na hora e retorna false.
bool espera(unsigned long ms) {
  unsigned long inicio = millis();
  while (millis() - inicio < ms) {
    if (emergenciaPressionada()) {
      desligaSaidas();
      return false;
    }
    atualizaMotores();
  }
  return true;
}

void loop() {
  PTS_1 = digitalRead(6);  
  
  // Se o botão de emergência for pressionado, apaga todos os LEDs e reinicia o ciclo
  if (emergenciaPressionada()) {
    desligaSaidas();
    cicloAtivo = true;  // Exige soltar o botão de início antes de um novo ciclo
    return; 
  }
  
  if (PTS_1 == LOW && !cicloAtivo) {
    cicloAtivo = true;  

    // Ativa os LEDs e motores (a emergência interrompe o ciclo em qualquer etapa)
    digitalWrite(13, HIGH);
    if (!espera(1000)) return;
    digitalWrite(12, HIGH);
    if (!espera(1000)) return;
    digitalWrite(11, HIGH);
    if (!espera(1000)) return;
    
    motor5Ligado = true;
    motor3Ligado = true;
    if (!espera(1000)) return;
    motor5Ligado = false;
    if (!espera(1000)) return;
    motor9Ligado = true;
    if (!espera(1000)) return;
    
    desligaSaidas();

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