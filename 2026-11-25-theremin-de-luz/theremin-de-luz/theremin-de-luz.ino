// El theremin de luz
// El proyecto de fin de semana · Troxino.com
//
// Acerca la mano a la fotorresistencia y el tono baja; aléjala y sube.
// El botón cambia entre "deslizar" (el tono se desliza) y "escala" (notas de una escala pentatónica).
// Al prender calibra 5 segundos con la luz de tu cuarto: el LED del Nano queda prendido mientras tanto.

const int PIN_LUZ    = A0;  // fotorresistencia a 5V y resistencia de 10k a GND
const int PIN_BUZZER = 8;   // buzzer pasivo, con una resistencia de 100 Ω
const int PIN_BOTON  = 2;   // al otro lado del botón va GND
const int PIN_LED    = 13;  // el LED que ya trae el Nano

const int TONO_GRAVE = 200;   // Hz con la mano casi encima
const int TONO_AGUDO = 1500;  // Hz con toda la luz

// Escala pentatónica de do: con estas notas casi cualquier melodía suena bien.
const int ESCALA[] = {262, 294, 330, 392, 440, 523, 587, 659, 784, 880, 1047};
const int NUM_NOTAS = sizeof(ESCALA) / sizeof(ESCALA[0]);

int luzMin = 1023;
int luzMax = 0;
int umbralSilencio = 0;
bool modoEscala = false;
int tonoActual = 0;
unsigned long ultimoReporte = 0;

// Durante 5 segundos guarda la lectura más oscura y la más clara.
void calibrar() {
  Serial.println("Calibrando: pasa la mano sobre el sensor 5 segundos");
  digitalWrite(PIN_LED, HIGH);
  unsigned long inicio = millis();
  while (millis() - inicio < 5000) {
    int luz = analogRead(PIN_LUZ);
    if (luz < luzMin) {
      luzMin = luz;
    }
    if (luz > luzMax) {
      luzMax = luz;
    }
  }
  digitalWrite(PIN_LED, LOW);

  if (luzMax - luzMin < 50) {
    luzMax = luzMin + 50;  // por si casi no moviste la mano
  }
  umbralSilencio = luzMin + (luzMax - luzMin) / 10;  // tapado por completo: silencio

  Serial.print("Listo. Oscuro: ");
  Serial.print(luzMin);
  Serial.print("  Claro: ");
  Serial.println(luzMax);
}

// Convierte la luz en un tono según el modo (0 = silencio).
int tonoPara(int luz) {
  if (luz <= umbralSilencio) {
    return 0;
  }
  luz = constrain(luz, luzMin, luzMax);
  if (modoEscala) {
    int nota = map(luz, luzMin, luzMax, 0, NUM_NOTAS);
    return ESCALA[constrain(nota, 0, NUM_NOTAS - 1)];
  }
  return map(luz, luzMin, luzMax, TONO_GRAVE, TONO_AGUDO);
}

void revisarBoton() {
  if (digitalRead(PIN_BOTON) == HIGH) {
    return;
  }
  modoEscala = !modoEscala;
  Serial.println(modoEscala ? "Modo: escala" : "Modo: deslizar");
  tone(PIN_BUZZER, 2000, 80);
  delay(150);
  while (digitalRead(PIN_BOTON) == LOW) {
    // espera a que sueltes el botón
  }
  delay(50);
  tonoActual = -1;  // fuerza a volver a sonar
}

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  Serial.begin(9600);
  calibrar();
  Serial.println("Modo: deslizar");
}

void loop() {
  revisarBoton();

  int luz = analogRead(PIN_LUZ);
  int tono = tonoPara(luz);

  if (tono != tonoActual) {
    if (tono == 0) {
      noTone(PIN_BUZZER);
    } else {
      tone(PIN_BUZZER, tono);
    }
    tonoActual = tono;
  }

  // Cada 200 ms manda la lectura al Monitor Serie (sirve para graficar en la feria).
  if (millis() - ultimoReporte >= 200) {
    ultimoReporte = millis();
    if (tono == 0) {
      Serial.print("Silencio");
    } else {
      Serial.print("Tono: ");
      Serial.print(tono);
      Serial.print(" Hz");
    }
    Serial.print("  (luz ");
    Serial.print(luz);
    Serial.println(")");
  }

  delay(10);
}
