#include <LiquidCrystal.h>

// ========================================
// LCD
// ========================================

LiquidCrystal lcd(7, 6, 5, 4, 3, 2);


// ========================================
// PINOS
// ========================================

const int SENSOR_TEMPERATURA = A0;
const int BUZZER = 8;

const int LED_VERMELHO = 9;
const int LED_VERDE = 10;

const int BOTAO_RESET = 11;


// ========================================
// LIMITES DE TEMPERATURA
// ========================================

const float TEMP_MINIMA = 84.0;
const float TEMP_ALTA = 100.0;
const float TEMP_CRITICA = 120.0;

// Temperatura máxima para permitir religamento
const float TEMP_REARME = 100.0;


// ========================================
// ESTADOS
// ========================================

// 0 = NORMAL
// 1 = NAO AQUECENDO
// 2 = TEMPERATURA ALTA
// 3 = SUPERAQUECIMENTO

int estadoAtual = 0;


// ========================================
// ESTADO DA MÁQUINA
// ========================================

bool maquinaFuncionando = true;


// ========================================
// CONTROLE DO BUZZER
// ========================================

unsigned long ultimoAlerta = 0;

const unsigned long INTERVALO_ALERTA = 3000;


// ========================================
// LER TEMPERATURA
// ========================================

float lerTemperatura() {

  int leitura = analogRead(SENSOR_TEMPERATURA);

  float tensao = leitura * (5.0 / 1023.0);

  float temperatura = (tensao - 0.5) * 100.0;

  return temperatura;
}


// ========================================
// LED VERDE
// ========================================

void ledVerde() {

  digitalWrite(LED_VERDE, HIGH);
  digitalWrite(LED_VERMELHO, LOW);
}


// ========================================
// LED VERMELHO
// ========================================

void ledVermelho() {

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_VERMELHO, HIGH);
}


// ========================================
// BIP RÁPIDO
// ========================================

void bipRapido() {

  tone(BUZZER, 1000);

  delay(120);

  noTone(BUZZER);

  delay(120);
}


// ========================================
// BIP LENTO
// ========================================

void bipLento() {

  tone(BUZZER, 1000);

  delay(350);

  noTone(BUZZER);

  delay(500);
}


// ========================================
// ALERTA: NÃO AQUECENDO
// ========================================

void alertaNaoAquecendo() {

  bipRapido();
  bipRapido();
}


// ========================================
// ALERTA: TEMPERATURA ALTA
// ========================================

void alertaTemperaturaAlta() {

  bipLento();
  bipLento();
}


// ========================================
// ALERTA: SUPERAQUECIMENTO
// ========================================

void alertaSuperaquecimento() {

  bipRapido();
  bipRapido();

  delay(300);

  bipLento();
}


// ========================================
// IDENTIFICAR ESTADO
// ========================================

int identificarEstado(float temperatura) {

  // Superaquecimento
  if (temperatura > TEMP_CRITICA) {

    return 3;
  }

  // Temperatura alta
  else if (temperatura > TEMP_ALTA) {

    return 2;
  }

  // Temperatura baixa
  else if (temperatura < TEMP_MINIMA) {

    return 1;
  }

  // Normal
  else {

    return 0;
  }
}


// ========================================
// LCD NORMAL
// ========================================

void mostrarNormal(float temperatura) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("TEMP:");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);

  lcd.print("MAQ: FUNCIONANDO");
}


// ========================================
// LCD NÃO AQUECENDO
// ========================================

void mostrarNaoAquecendo(float temperatura) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("TEMP:");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);

  lcd.print("NAO AQUECENDO");
}


// ========================================
// LCD TEMPERATURA ALTA
// ========================================

void mostrarTemperaturaAlta(float temperatura) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("TEMP:");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);

  lcd.print("TEMP. ALTA!");
}


// ========================================
// LCD MÁQUINA DESLIGADA
// ========================================

void mostrarMaquinaDesligada(float temperatura) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("TEMP:");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);

  lcd.print("MAQ: DESLIGADA");
}


// ========================================
// LCD AGUARDANDO TEMPERATURA
// ========================================

void mostrarAguardando(float temperatura) {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("TEMP:");
  lcd.print(temperatura, 1);
  lcd.print(" C");

  lcd.setCursor(0, 1);

  lcd.print("AGUARDE <100C");
}


// ========================================
// SETUP
// ========================================

void setup() {

  lcd.begin(16, 2);

  pinMode(BUZZER, OUTPUT);

  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);

  pinMode(BOTAO_RESET, INPUT_PULLUP);

  noTone(BUZZER);

  // Máquina começa funcionando
  maquinaFuncionando = true;

  ledVerde();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("SLEAP OVEN");

  lcd.setCursor(0, 1);
  lcd.print("SISTEMA OK");

  delay(2000);

  lcd.clear();
}


// ========================================
// LOOP
// ========================================

void loop() {

  // ========================================
  // LER TEMPERATURA
  // ========================================

  float temperatura = lerTemperatura();


  // ========================================
  // MÁQUINA DESLIGADA
  // ========================================

  if (!maquinaFuncionando) {

    ledVermelho();

    // ====================================
    // BOTÃO DE RESET
    // ====================================

    if (digitalRead(BOTAO_RESET) == LOW) {

      // Só permite religar abaixo de 100°C

      if (temperatura < TEMP_REARME) {

        maquinaFuncionando = true;

        ledVerde();

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("MAQUINA");

        lcd.setCursor(0, 1);
        lcd.print("RELIGADA!");

        delay(1500);

        return;
      }

      else {

        mostrarAguardando(temperatura);

        delay(500);

        return;
      }
    }


    // ====================================
    // CONTINUA DESLIGADA
    // ====================================

    mostrarMaquinaDesligada(temperatura);

    noTone(BUZZER);

    delay(500);

    return;
  }


  // ========================================
  // IDENTIFICAR ESTADO
  // ========================================

  estadoAtual = identificarEstado(temperatura);


  // ========================================
  // SUPERAQUECIMENTO
  // ========================================

  if (estadoAtual == 3) {

    // Desliga máquina

    maquinaFuncionando = false;

    // LED vermelho

    ledVermelho();

    // LCD

    mostrarMaquinaDesligada(temperatura);

    // Alerta crítico

    alertaSuperaquecimento();

    delay(1000);

    return;
  }


  // ========================================
  // MÁQUINA NORMAL
  // ========================================

  ledVerde();


  // ========================================
  // LCD
  // ========================================

  if (estadoAtual == 0) {

    mostrarNormal(temperatura);

  }

  else if (estadoAtual == 1) {

    mostrarNaoAquecendo(temperatura);

  }

  else if (estadoAtual == 2) {

    mostrarTemperaturaAlta(temperatura);
  }


  // ========================================
  // BUZZER
  // ========================================

  if (millis() - ultimoAlerta >= INTERVALO_ALERTA) {

    ultimoAlerta = millis();


    // Abaixo de 84°C
    // 2 bips rápidos

    if (estadoAtual == 1) {

      alertaNaoAquecendo();
    }


    // Acima de 100°C
    // 2 bips lentos

    else if (estadoAtual == 2) {

      alertaTemperaturaAlta();
    }


    // Normal

    else {

      noTone(BUZZER);
    }
  }


  delay(200);
}