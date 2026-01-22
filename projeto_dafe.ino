#include <Wire.h>

// Definir o endereço do sensor MPU6050 (padrão 0x68)
const int ENDERECO_SENSOR = 0x68;

// Variáveis para armazenar os valores dos sensores
int acelX, acelY, acelZ;
int girX, girY, girZ;
float acelX_g, acelY_g, acelZ_g;  // Valores em g
float girX_dps, girY_dps, girZ_dps;  // Valores em °/s

// Parâmetros de filtragem
#define NUM_READINGS 10
int acelX_values[NUM_READINGS];
int acelY_values[NUM_READINGS];
int acelZ_values[NUM_READINGS];
int girX_values[NUM_READINGS];
int girY_values[NUM_READINGS];
int girZ_values[NUM_READINGS];
int index = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Inicializa o sensor (desativa o sleep mode)
  Wire.beginTransmission(ENDERECO_SENSOR);
  Wire.write(0x6B); // Registro de controle para o modo de energia
  Wire.write(0);    // Desativa o sleep mode
  Wire.endTransmission(true);

  // Configura o acelerômetro para ±2g
  Wire.beginTransmission(ENDERECO_SENSOR);
  Wire.write(0x1C);  // Registro de controle de faixa do acelerômetro
  Wire.write(0x00);  // ±2g
  Wire.endTransmission(true);

  // Configura o giroscópio para ±250°/s
  Wire.beginTransmission(ENDERECO_SENSOR);
  Wire.write(0x1B);  // Registro de controle de faixa do giroscópio
  Wire.write(0x00);  // ±250°/s
  Wire.endTransmission(true);

  // Inicializa as variáveis de leitura para o filtro
  for (int i = 0; i < NUM_READINGS; i++) {
    acelX_values[i] = 0;
    acelY_values[i] = 0;
    acelZ_values[i] = 0;
    girX_values[i] = 0;
    girY_values[i] = 0;
    girZ_values[i] = 0;
  }
}

void loop() {
  // Inicia uma transmissão com o sensor MPU6050
  Wire.beginTransmission(ENDERECO_SENSOR);
  Wire.write(0x3B);  // Começando com o registro 0x3B (ACCEL_XOUT_H)
  Wire.endTransmission(false);  // Não libera o barramento ainda

  // Solicita os dados (14 bytes para Acelerômetro e Giroscópio)
  Wire.requestFrom(ENDERECO_SENSOR, 14, true);  // Libera o barramento

  // Leitura dos dados do acelerômetro
  acelX = (Wire.read() << 8 | Wire.read());  // 0x3B (ACCEL_XOUT_H) & 0x3C (ACCEL_XOUT_L)
  acelY = (Wire.read() << 8 | Wire.read());  // 0x3D (ACCEL_YOUT_H) & 0x3E (ACCEL_YOUT_L)
  acelZ = (Wire.read() << 8 | Wire.read());  // 0x3F (ACCEL_ZOUT_H) & 0x40 (ACCEL_ZOUT_L)

  // Leitura dos dados do giroscópio
  girX = (Wire.read() << 8 | Wire.read());   // 0x43 (GYRO_XOUT_H) & 0x44 (GYRO_XOUT_L)
  girY = (Wire.read() << 8 | Wire.read());   // 0x45 (GYRO_YOUT_H) & 0x46 (GYRO_YOUT_L)
  girZ = (Wire.read() << 8 | Wire.read());   // 0x47 (GYRO_ZOUT_H) & 0x48 (GYRO_ZOUT_L)

  // Adiciona a nova leitura aos arrays para o filtro de média móvel
  acelX_values[index] = acelX;
  acelY_values[index] = acelY;
  acelZ_values[index] = acelZ;
  girX_values[index] = girX;
  girY_values[index] = girY;
  girZ_values[index] = girZ;

  // Calcula a média das últimas leituras para suavizar os dados
  int acelX_avg = 0, acelY_avg = 0, acelZ_avg = 0;
  int girX_avg = 0, girY_avg = 0, girZ_avg = 0;

  for (int i = 0; i < NUM_READINGS; i++) {
    acelX_avg += acelX_values[i];
    acelY_avg += acelY_values[i];
    acelZ_avg += acelZ_values[i];
    girX_avg += girX_values[i];
    girY_avg += girY_values[i];
    girZ_avg += girZ_values[i];
  }

  // Calcula a média
  acelX_avg /= NUM_READINGS;
  acelY_avg /= NUM_READINGS;
  acelZ_avg /= NUM_READINGS;
  girX_avg /= NUM_READINGS;
  girY_avg /= NUM_READINGS;
  girZ_avg /= NUM_READINGS;

  // Converte os valores para g e °/s
  acelX_g = acelX_avg / 16384.0;  // Conversão para g (±2g)
  acelY_g = acelY_avg / 16384.0;
  acelZ_g = acelZ_avg / 16384.0;

  girX_dps = girX_avg / 131.0;  // Conversão para °/s (±250°/s)
  girY_dps = girY_avg / 131.0;
  girZ_dps = girZ_avg / 131.0;

  // Exibe os dados suavizados
  Serial.print("Acelerômetro X = ");
  Serial.print(acelX_g);
  Serial.print("\tY = ");
  Serial.print(acelY_g);
  Serial.print("\tZ = ");
  Serial.println(acelZ_g);

  Serial.print("Giroscópio X = ");
  Serial.print(girX_dps);
  Serial.print("\tY = ");
  Serial.print(girY_dps);
  Serial.print("\tZ = ");
  Serial.println(girZ_dps);

  // Avança para o próximo índice no filtro
  index++;
  if (index >= NUM_READINGS) {
    index = 0;
  }

  // Atraso para evitar sobrecarga de leitura e garantir suavização
  delay(100);
}

