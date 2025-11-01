/*
Robocar: desvia de obstaculos usando sensor ultrassonico e servo
motor para distinguir qual o melhor lado para virar
*/

// ---------- SERVO MOTOR ---------------
#include <Servo.h>     // Importando a biblioteca do servo motor
Servo servoSensor;       // Crie um objeto Servo para controlar o Servo.

//---------- SENSOR ULTRASSONICO ------------------
#define trigPin 3     //Pino TRIG do sensor no pino D3
#define echoPin 2     //Pino ECHO do sensor no pino D2
//função para ler a distância 
int Procurar (void) {
  float duracao = 0.0;              // variável para guardar a duração do retorno do som
  float CM = 0.0;                   // variável para guardar a distancia
  digitalWrite(trigPin, LOW);       //não envia som
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);      //envia som
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);       //não envia o som e espera o retorno do som enviado
  duracao = pulseIn(echoPin, HIGH); //Captura a duração em tempo do retorno do som.
  CM = (duracao / 58.8);            //Calcula a distância em centimetros
  return CM;                        // Return to CM.
}
int DistanciaDireita, DistanciaEsquerda;  // variavel de Distâncias de ambos os lados
float Distancia = 0.00;                   // variavel para guardar a distancia

// ------------- DEFINIÇÕES PARA OS MOTORES ----------------------------
//Definições dos motores com a placa shield que controla motores
int motorBDir = 8;  // direcao do motor B - HIGH ou LOW - DIREITA
int motorBVel = 9;  // velocidade motor B - de 0 a 255 - DIREITA
int motorADir = 12; // direcao do motor A - HIGH ou LOW - ESQUERDA
int motorAVel = 11; // velocidade motor A - de 0 a 255 - ESQUERDA

void setup() {
  Serial.begin(9600); // inicializa a comunicação serial para mostrar dados
  servoSensor.attach(5); //Identifica a porta que o servo motor irá atuar

  pinMode(motorBDir, OUTPUT); // Declarando a porta do motor da direita como saída
  pinMode(motorBVel, OUTPUT); // Declarando a porta do motor da direita como saída
  pinMode(motorADir, OUTPUT); // Declarando a porta do motor da esquerda como saída
  pinMode(motorAVel, OUTPUT); // Declarando a porta do motor da esquerda como saída

  //Configuraçõs do sensor ultrassonico
  pinMode(trigPin, OUTPUT);     //define o pino TRIG como saída
  pinMode(echoPin, INPUT);      //define o pino ECHO como entrada
}

//------------------------------------------------------------------------------------------------
// Função principal do Arduino
void loop() {
  servoSensor.write (90);// Gira o Servo para frente do carrinho
  Parar(); //permanece com carrinho desligado por um tempo
  delay (3000);
  Distancia = Procurar(); //pegando os dados do sensor de distancia e guardando na variável Distancia

  // Fazendo a comparação principal
  if (Distancia < 55) {  //Se a distancia na frente do carrinho for menor que 55cm mude a direção
    direcao ();   //Chama a função que muda a direção

  }
  else if (Distancia >= 55)  { //Se a distancia na frente do carrinho for maior que 55cm ande para frente
    Frente();   //chama a função que controla o carrinho para ir para frente
  }
}

// -------------------------- FUNÇÕES DE CONTROLE DO CARRINHO -------------------------------------------------------

// Função ver as distancias em cada direção e escolher uma correta
void direcao () {
  Parar();
  delay(1000);
  ParaTras();
  delay(150);
  Parar();
  delay(1000);
  
  servoSensor.write (180); //olha para um lado
  delay (800);
  DistanciaEsquerda = Procurar(); //le a distancia e guarda na variável
  delay(100);
   
  servoSensor.write(0); //olha para o outro lado
  delay(800);
  DistanciaDireita = Procurar(); //le a distancia nesse outro lado e guarda o valor na variável
  delay(100);
  servoSensor.write (90);  //volta a olhar para frente
  delay (500);
  
  CompareDistance (); //chama uma função que vai escolher qual o melhor lado para virar
  
}

// Função para decidir qual a melhor direção para virar
void CompareDistance () {
  if (DistanciaDireita > DistanciaEsquerda) {  // Se a direita estiver com mais caminho livre
    Vireadireita ();                           // O robô vai virar a direita
    Parar();
    delay(1000);
  }
  else if (DistanciaEsquerda > DistanciaDireita) {  // Se esquerda estiver com mais caminho livre
    VireaEsquerda ();                               // Robô vai virar a esquerda.
    Parar();
    delay(1000);
  }
}

//-------------------- FUNÇÕES QUE MOVIMENTAM O CARRINHO -------------------
// Função para fazer o carro parar
void Parar() {
  digitalWrite(motorADir, LOW);  // | Quando os pinos de direcao estao em LOW
  digitalWrite(motorBDir, LOW);  // | e os pinos de velocidade em 0, os motores
  analogWrite(motorAVel, 0);     // | vao ficar parado, pois nao esta chegando
  analogWrite(motorBVel, 0);     // | tensao nos motores.
}
// Função para fazer o robô andar para frente
void Frente() {
  digitalWrite(motorADir, HIGH); // | Quando os pinos de direcao estao em HIGH
  digitalWrite(motorBDir, HIGH); // | e os pinos de velocidade em 0, os motores
  analogWrite(motorAVel, 100);   // | vao girar em sua velocidade maxima no
  analogWrite(motorBVel, 100);   // | sentido horario. (neste caso colocamos "100" para a velocidade ser controlada
}
// Função que faz o robô andar para trás e emite som quando ele dá ré
void ParaTras() {
  digitalWrite(motorADir, LOW);  // | Quando os pinos de direcao estao em LOW
  digitalWrite(motorBDir, LOW);  // | e os pinos de velocidade em 255,os motores
  analogWrite(motorAVel, 255);   // | vao girar em sua velocidade maxima no
  analogWrite(motorBVel, 255);   // | sentido anti-horario.  
}
// Função que faz o robô virar à direita
void Vireadireita() {
  digitalWrite(motorADir, LOW); // | Quando os pinos de direcao estao em HIGH
  digitalWrite(motorBDir, LOW); // | e os pinos de velocidade em 0, os motores
  analogWrite(motorAVel, 120);  // | vao girar em sua velocidade maxima no
  analogWrite(motorBVel, 0);    // | sentido horario.
  delay(250);
}
// Função que faz o robô virar à esquerda
void VireaEsquerda() {
  digitalWrite(motorADir, LOW); // | Quando os pinos de direcao estao em HIGH
  digitalWrite(motorBDir, LOW); // | e os pinos de velocidade em 0, os motores
  analogWrite(motorAVel, 0);     // | vao girar em sua velocidade maxima no
  analogWrite(motorBVel, 255);     // | sentido horario.
  delay(150);
}

// Motor B é da Direita e motor A é da esquerda