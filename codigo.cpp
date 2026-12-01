#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte PINO_TENSAO = A1;

const float VREF         = 5.0;
const float RAZAO_TENSAO = 5.0;

float fatorTensao = 1.0;

const int   AMOSTRAS     = 200;
const byte  N_MEDIA      = 5;
const float ZONA_MORTA_V = 0.05;
const float LIMITE_ADC   = 1018;

float hist[N_MEDIA];
byte  posicao = 0, preenchidos = 0;
float tensaoMax = 0;

int lerADC(byte pino) {
  analogRead(pino);
  return analogRead(pino);
}

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Medidor tensao  ");
  lcd.setCursor(0, 1);
  lcd.print("Max permitido 25");
  delay(2000);
  lcd.clear();
}

void loop() {
  float somaADC = 0;
  for (int n = 0; n < AMOSTRAS; n++) {
    somaADC += lerADC(PINO_TENSAO);
    delayMicroseconds(200);
  }
  float mediaADC = somaADC / AMOSTRAS;
  float tensao = mediaADC * VREF / 1023.0 * RAZAO_TENSAO * fatorTensao;

  hist[posicao] = tensao;
  posicao = (posicao + 1) % N_MEDIA;
  if (preenchidos < N_MEDIA) preenchidos++;

  float media = 0;
  for (byte k = 0; k < preenchidos; k++) media += hist[k];
  media /= preenchidos;

  if (media < ZONA_MORTA_V) media = 0;
  if (media > tensaoMax) tensaoMax = media;

  char bv[10], bm[10], linha[17];
  dtostrf(media, 6, 2, bv);
  dtostrf(tensaoMax, 6, 2, bm);

  lcd.setCursor(0, 0);
  snprintf(linha, sizeof(linha), "Tensao:%s V ", bv);
  lcd.print(linha);

  lcd.setCursor(0, 1);
  if (mediaADC >= LIMITE_ADC) {
    lcd.print("ACIMA DE 25 V!  ");
  } else {
    snprintf(linha, sizeof(linha), "Max:%s V    ", bm);
    lcd.print(linha);
  }

  Serial.print(F("ADC="));   Serial.print(mediaADC, 1);
  Serial.print(F("  V="));   Serial.print(media, 2);
  Serial.print(F(" V  Max=")); Serial.print(tensaoMax, 2);
  Serial.println(F(" V"));
}
