#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// Definições
#define ONE_WIRE_BUS 2      // Pino D2 para o DS18B20
#define PWM_PIN 9           // Pino D9 para PWM (ventoinha)
#define TEMP_THRESHOLD_ON 32.0 // Temperatura para ligar a ventoinha
#define TEMP_THRESHOLD_OFF 32.0 // Temperatura para desligar (histerese)
#define MIN_PWM_EFFECTIVE 245 // PWM mínimo efetivo para a ventoinha girar
#define MIN_EFFECTIVE_RPM 1440 // RPM estimado em PWM=245 (ajustado proporcionalmente)
#define MAX_RPM 1500        // RPM máximo da ventoinha (confirmado)
#define PWM_MULTIPLIER 2    // Multiplicador para aumento gradual (10 PWM / 5°C = 2)

// Inicializa o LCD 16x2
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Inicializa o OneWire e DallasTemperature
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// Variável para rastrear estado da ventoinha
bool fanOn = false;

void setup() {
  // Inicia Serial para debug
  Serial.begin(9600);
  Serial.println("Inicializando...");

  // Inicia o sensor DS18B20
  sensors.begin();
  Serial.print("Número de sensores detectados: ");
  Serial.println(sensors.getDeviceCount());

  // Inicia LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Temp: --.- C");
  lcd.setCursor(0, 1);
  lcd.print("RPM: ----");
  Serial.println("LCD OK");

  // Configura PWM
  pinMode(PWM_PIN, OUTPUT);
  analogWrite(PWM_PIN, 0);
  Serial.println("PWM OK");
}

void loop() {
  // Solicita leitura de temperatura do DS18B20
  sensors.requestTemperatures();
  float temp = sensors.getTempCByIndex(0); // Obtém temperatura em °C

  // Verifica se a leitura é válida
  if (temp == DEVICE_DISCONNECTED_C) {
    Serial.println("Erro: Sensor DS18B20 desconectado!");
    lcd.setCursor(0, 0);
    lcd.print("Temp: Erro  ");
    lcd.setCursor(0, 1);
    lcd.print("RPM: ----   ");
    analogWrite(PWM_PIN, 0); // Desliga a ventoinha
    fanOn = false;
    delay(1000);
    return;
  }

  // Calcula PWM alvo com histerese
  int pwm = 0;
  if (fanOn) {
    if (temp <= TEMP_THRESHOLD_OFF) {
      fanOn = false; // Desliga a ventoinha se temperatura cair abaixo de 29°C
    } else {
      pwm = (int)(MIN_PWM_EFFECTIVE + PWM_MULTIPLIER * (temp - TEMP_THRESHOLD_ON)); // Aumenta gradativamente a partir de PWM=245
    }
  } else {
    if (temp > TEMP_THRESHOLD_ON) {
      fanOn = true; // Liga a ventoinha se temperatura ultrapassar 30°C
      pwm = (int)(MIN_PWM_EFFECTIVE + PWM_MULTIPLIER * (temp - TEMP_THRESHOLD_ON));
    }
  }
  pwm = constrain(pwm, 0, 255);

  // Aplica PWM
  analogWrite(PWM_PIN, pwm);

  // Estima RPM com base no estado da ventoinha e PWM
  int rpm = 0; // Inicia em 0
  if (fanOn && pwm >= MIN_PWM_EFFECTIVE) {
    rpm = map(pwm, MIN_PWM_EFFECTIVE, 255, MIN_EFFECTIVE_RPM, MAX_RPM);
  }

  // Atualiza LCD
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temp, 1);
  lcd.print(" C   ");
  lcd.setCursor(0, 1);
  lcd.print("RPM: ");
  lcd.print(rpm);
  lcd.print("    ");

  // Debug no Serial Monitor
  Serial.print("Temp: ");
  Serial.print(temp, 1);
  Serial.print(" C, PWM: ");
  Serial.print(pwm);
  Serial.print(", RPM Estimado: ");
  Serial.println(rpm);
  Serial.print("Estado da ventoinha: ");
  Serial.println(fanOn ? "Ligada" : "Desligada");

  delay(1000);
}