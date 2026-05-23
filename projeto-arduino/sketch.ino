#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define PINO_LDR     A0
#define PINO_DHT     2
#define LED_VERDE    5
#define LED_AMARELO  8
#define LED_VERMELHO 7
#define BUZZER       6

#define DHTTYPE DHT22
DHT dht(PINO_DHT, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

const float TEMP_MIN = 10.0;
const float TEMP_MAX = 15.0;
const float UMID_MIN = 50.0;
const float UMID_MAX = 70.0;
const int LUX_ESCURO = 33;
const int LUX_MEIA   = 66;

const unsigned long INTERVALO = 5000;
unsigned long tempoAnterior = 0;
const int N_LEITURAS = 5;
const int DELAY_LEITURA = 800;
int telaAtual = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  lcd.init();
  lcd.backlight();

  pinMode(LED_VERDE,    OUTPUT);
  pinMode(LED_AMARELO,  OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BUZZER,       OUTPUT);

  digitalWrite(LED_VERDE,    LOW);
  digitalWrite(LED_AMARELO,  LOW);
  digitalWrite(LED_VERMELHO, LOW);
  noTone(BUZZER);

  lcd.setCursor(0, 0);
  lcd.print("Vinheria Agnello");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");
  delay(2000);
  lcd.clear();
}

void atualizarLEDs(bool escuro, bool meiaLuz, bool muitoClaro,
                   bool tempForaFaixa, bool umidForaFaixa) {
  digitalWrite(LED_VERDE,    (escuro && !tempForaFaixa && !umidForaFaixa));
  digitalWrite(LED_AMARELO,  (meiaLuz || tempForaFaixa));
  digitalWrite(LED_VERMELHO, (muitoClaro || umidForaFaixa));

  if (muitoClaro || tempForaFaixa || umidForaFaixa) {
    tone(BUZZER, 1000);
  } else {
    noTone(BUZZER);
  }
}

void mostrarDisplay(bool escuro, bool meiaLuz, bool muitoClaro,
                    bool tempForaFaixa, bool umidForaFaixa,
                    float temperatura, float umidade) {
  lcd.clear();

  switch (telaAtual) {

    case 0:
      if (escuro) {
        lcd.setCursor(0, 0);
        lcd.print("Ambiente");
        lcd.setCursor(0, 1);
        lcd.print("Escuro");
      } else if (meiaLuz) {
        lcd.setCursor(0, 0);
        lcd.print("Ambiente a meia");
        lcd.setCursor(0, 1);
        lcd.print("luz");
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Ambiente muito");
        lcd.setCursor(0, 1);
        lcd.print("CLARO");
      }
      break;

    case 1:
      if (!tempForaFaixa) {
        lcd.setCursor(0, 0);
        lcd.print("Temperatura OK");
      } else if (temperatura > TEMP_MAX) {
        lcd.setCursor(0, 0);
        lcd.print("Temp. Alta");
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Temp. Baixa");
      }
      lcd.setCursor(0, 1);
      lcd.print("Temp. = ");
      lcd.print(temperatura, 1);
      lcd.print("C");
      break;

    case 2:
      if (!umidForaFaixa) {
        lcd.setCursor(0, 0);
        lcd.print("Umidade OK");
      } else if (umidade > UMID_MAX) {
        lcd.setCursor(0, 0);
        lcd.print("Umidade. Alta");
      } else {
        lcd.setCursor(0, 0);
        lcd.print("Umidade. Baixa");
      }
      lcd.setCursor(0, 1);
      lcd.print("Umidade = ");
      lcd.print((int)umidade);
      lcd.print("%");
      break;
  }

  telaAtual = (telaAtual + 1) % 3;
}

void loop() {
  unsigned long agora = millis();

  if (agora - tempoAnterior >= INTERVALO) {
    tempoAnterior = agora;

    float somaTemp = 0, somaUmid = 0;
    long  somaLux  = 0;
    int   leituras = 0;

    for (int i = 0; i < N_LEITURAS; i++) {
      float t = dht.readTemperature();
      float u = dht.readHumidity();
      int   l = analogRead(PINO_LDR);

      if (!isnan(t) && !isnan(u)) {
        somaTemp += t;
        somaUmid += u;
        somaLux  += l;
        leituras++;
      }
      delay(DELAY_LEITURA);
    }

    if (leituras == 0) {
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Erro sensor DHT");
      Serial.println("ERRO: DHT sem leitura valida");
      return;
    }

    float temperatura  = somaTemp / leituras;
    float umidade      = somaUmid / leituras;
    int   luxBruto     = somaLux  / leituras;
    int   luminosidade = map(luxBruto, 0, 1023, 100, 0);

    bool tempForaFaixa = (temperatura < TEMP_MIN || temperatura > TEMP_MAX);
    bool umidForaFaixa = (umidade < UMID_MIN     || umidade > UMID_MAX);
    bool muitoClaro    = (luminosidade > LUX_MEIA);
    bool meiaLuz       = (luminosidade > LUX_ESCURO && luminosidade <= LUX_MEIA);
    bool escuro        = (luminosidade <= LUX_ESCURO);

    atualizarLEDs(escuro, meiaLuz, muitoClaro, tempForaFaixa, umidForaFaixa);
    mostrarDisplay(escuro, meiaLuz, muitoClaro, tempForaFaixa, umidForaFaixa, temperatura, umidade);

    Serial.print("Lux: ");      Serial.print(luminosidade);
    Serial.print("% | Temp: "); Serial.print(temperatura, 1);
    Serial.print("C | Umid: "); Serial.print(umidade, 0);
    Serial.println("%");
  }
}