#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Pines I2C
#define SDA_PIN 25
#define SCL_PIN 26

// LEDs
#define LED_ROJO 17
#define LED_AZUL 16
#define LED_AMARILLO 27

// BUZZER
#define BUZZER 12   // <-- NUEVO

// Crear objeto U8G2 para pantalla SSD1306 128x64 I2C
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

// Duración de cada clase (segundos)
const unsigned long classDuration = 10; // prueba rápida
unsigned long remainingTime = classDuration;

// Tiempo para mostrar mensaje (ms)
const unsigned long messageDuration = 5000;
bool showMessage = false;
unsigned long messageStart = 0;

// Materias y salones
const char* materias[] = {"Matemáticas", "Física", "Química", "Historia", "Biología", "Inglés"};
const char* salones[]  = {"101", "102", "103", "104", "105", "106"};
const int totalCiclos = sizeof(materias)/sizeof(materias[0]);
int currentCycle = 0;

// Texto desplazable
char scrollingText[40];
char salonText[20];
int16_t text_x_pos;
int16_t text_width;

unsigned long lastUpdate = 0;

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);
  u8g2.begin();

  // LEDs configurados
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);

  // BUZZER configurado
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_AMARILLO, LOW);

  // Texto inicial
  u8g2.setFont(u8g2_font_ncenB08_tr);
  sprintf(scrollingText, "Hora de la clase de %s", materias[currentCycle]);
  sprintf(salonText, "Ir al salon %s", salones[currentCycle]);
  text_width = u8g2.getStrWidth(scrollingText);
  text_x_pos = u8g2.getDisplayWidth();
}

// ------------------------
// EFECTO DE BUZZER + LUCES
// ------------------------
void ejecutarPatronLuces() {

  // BEEP 1
  digitalWrite(BUZZER, HIGH);
  delay(80);
  digitalWrite(BUZZER, LOW);

  // efecto 1
  digitalWrite(LED_ROJO, HIGH);
  delay(150);

  // BEEP 2
  digitalWrite(BUZZER, HIGH);
  delay(80);
  digitalWrite(BUZZER, LOW);

  // efecto 2
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AZUL, HIGH);
  delay(150);

  // BEEP 3
  digitalWrite(BUZZER, HIGH);
  delay(80);
  digitalWrite(BUZZER, LOW);

  // efecto 3
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_AMARILLO, HIGH);
  delay(150);

  // efecto 4 – rojo + amarillo
  digitalWrite(LED_ROJO, HIGH);
  delay(150);

  // efecto 5 – azul + amarillo
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AZUL, HIGH);
  delay(150);

  // efecto 6 – solo amarillo
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_AMARILLO, HIGH);
  delay(150);

  // efecto 7 – todo apagado
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_AMARILLO, LOW);
  delay(150);
}

void loop() {
  unsigned long currentMillis = millis();
  u8g2.clearBuffer();

  if (showMessage) {

    u8g2.drawStr(text_x_pos, 15, scrollingText);
    u8g2.drawStr(text_x_pos, 30, salonText);

    text_x_pos -= 4;
    if (text_x_pos < -text_width) text_x_pos = u8g2.getDisplayWidth();

    if (currentMillis - messageStart >= messageDuration) {
      showMessage = false;
      remainingTime = classDuration;
      lastUpdate = currentMillis;

      currentCycle++;
      if (currentCycle >= totalCiclos) currentCycle = 0;

      sprintf(scrollingText, "Hora de la clase de %s", materias[currentCycle]);
      sprintf(salonText, "Ir al salon %s", salones[currentCycle]);
      text_width = u8g2.getStrWidth(scrollingText);
      text_x_pos = u8g2.getDisplayWidth();
    }

  } else {

    if (currentMillis - lastUpdate >= 1000) {
      lastUpdate = currentMillis;

      if (remainingTime > 0) {
        remainingTime--;
      } else {
        ejecutarPatronLuces();   // <-- AHORA INCLUYE BUZZER
        showMessage = true;
        messageStart = currentMillis;
      }
    }

    unsigned long minutes = remainingTime / 60;
    unsigned long seconds = remainingTime % 60;
    char timerText[16];
    sprintf(timerText, "%02lu:%02lu", minutes, seconds);

    u8g2.setFont(u8g2_font_ncenB14_tr);
    int16_t textWidth = u8g2.getStrWidth(timerText);
    int16_t xPos = (u8g2.getDisplayWidth() - textWidth) / 2;
    u8g2.drawStr(xPos, 30, timerText);

    int barWidth = u8g2.getDisplayWidth() - 20;
    int barHeight = 8;
    int filledWidth = (barWidth * (classDuration - remainingTime)) / classDuration;

    u8g2.drawFrame(10, 40, barWidth, barHeight);
    u8g2.drawBox(10, 40, filledWidth, barHeight);
  }

  u8g2.sendBuffer();
  delay(50);
}
