#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// 1. Configuracion general
Adafruit_PWMServoDriver pca(0x40);
const bool SOLO_CALIBRAR = true;
const int SERVO_MIN = 110, SERVO_MAX = 490;
const int trigPin = 4, echoPin = 5;
const int distanciaObstaculo = 20;
const int distanciaLibre = 25;

// 2. Canales: FL, FR, BL, BR (0, 1, 2, 3)
int centro[4] = {90, 90, 90, 90};
int sentido[4] = {1, 1, 1, 1};
bool bloqueado = false;

// 3. Control de los servomotores
void moverServo(int canal, int angulo) {
  angulo = constrain(angulo, 0, 180);
  int pulso = map(angulo, 0, 180, SERVO_MIN, SERVO_MAX);
  pca.setPWM(canal, 0, pulso);
}

void moverPatas(int fl, int fr, int bl, int br) {
  int pasos[4] = {fl, fr, bl, br};
  for (int i = 0; i < 4; i++) {
    moverServo(i, centro[i] + sentido[i] * pasos[i]);
  }
}

void posicionInicial() {
  moverPatas(0, 0, 0, 0);
}

// 4. Movimientos
void caminar() {
  moverPatas(-20, 20, 20, -20);
  delay(250);
  posicionInicial();
  delay(150);
  moverPatas(20, -20, -20, 20);
  delay(250);
  posicionInicial();
  delay(150);
}

void jugar() {
  for (int i = 0; i < 3; i++) {
    moverPatas(-25, 25, 0, 0);
    delay(250);
    moverPatas(25, -25, 0, 0);
    delay(250);
  }
  posicionInicial();
  delay(400);
}

// 5. Medicion de distancia
int leerDistancia() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  unsigned long duracion = pulseIn(echoPin, HIGH, 25000);
  if (duracion == 0) return 0;
  return duracion * 0.0343 / 2;
}

// 6. Configuracion inicial
void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  digitalWrite(trigPin, LOW);
  pca.begin();
  pca.setPWMFreq(50);
  delay(500);
  posicionInicial();
  Serial.println("COBOT DOG iniciado");
}

// 7. Bucle principal
void loop() {
  if (SOLO_CALIBRAR) {
    delay(300);
    return;
  }
  int distancia = leerDistancia();
  Serial.print("Distancia: ");
  Serial.println(distancia);

  if (distancia == 0) {
    posicionInicial();
    delay(300);
    return;
  }
  if (distancia < distanciaObstaculo) {
    posicionInicial();
    if (!bloqueado) jugar();
    bloqueado = true;
  } else if (bloqueado && distancia < distanciaLibre) {
    posicionInicial();
  } else {
    bloqueado = false;
    caminar();
  }
  delay(100);
}
