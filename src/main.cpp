/*
void setup() {
  // Serial.begin(9600);

  // float umidade = 60.3;
  // float tempC = 20.5;
  // float tempF = 33.7;

  // JsonDocument doc;

  // doc["umidade"] = umidade;
  // doc["tempC"] = tempC;
  // doc["tempF"] = tempF;

  // String JsonString;
  // serializeJson(doc, JsonString);

  // Serial.println("JSON gerado");
  // Serial.println(JsonString);

  // RECEBIMENTO DOS DADOS;

  Serial.begin(9600);

  String mensagemRecebida = "{\"umidade\":60.3, \"tempC\":20.5, \"tempF\":33.7}";
  
  JsonDocument doc;

  DeserializationError erro = deserializeJson(doc, mensagemRecebida);

  if (erro)
  {
    Serial.print("Erro ao interpretar JSON: ");
    Serial.println(erro.c_str());
    return;
  }
  
  float umidade  = doc["umidade"];
  float tempC  = doc["tempC"];
  float tempF  = doc["tempF"];
  
  Serial.println("JSON interpretado com sucesso!");
  Serial.print("Umidade: "); Serial.println(umidade);
  Serial.print("temp (C): "); Serial.println(tempC);
  Serial.print("temp (F): "); Serial.println(tempF);

}

void loop() {
}*/

#include <Arduino.h>
#include <ArduinoJson.h>

#include <Arduino.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>
#include <BluetoothSerial.h>

LiquidCrystal_I2C lcd(0x27, 16, 4); 
BluetoothSerial BT;

void setup() {
  lcd.init();                   
  lcd.backlight();
  Serial.begin(9600);

  if (BT.begin("EspSamuelJr", false)) {
    Serial.println("Bluetooth iniciado (SLAVE)");
    Serial.print("Endereço Bluetooth: ");
    Serial.println(BT.getBtAddressString());
  } else {
    Serial.println("Erro ao iniciar Bluetooth!");
    while (true);

  }

  lcd.setCursor(0, 0);
  lcd.print("Aguardando dados");
}

void loop() {
  if (BT.available()) {
    String mensagemRecebida = BT.readString();
    JsonDocument doc;

    DeserializationError erro = deserializeJson(doc, mensagemRecebida);
if(erro){
  Serial.print("Erro ao ler JSON: ");
      Serial.println(erro.f_str());
      return;
}
    float umidade = doc["umidade"];
    float temperatura = doc["temperaturaC"];
    float fahrenheit = doc["fahrenheit"];
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperatura);
    lcd.print("C");
    
    lcd.setCursor(0, 1);
    lcd.print("Umid: ");
    lcd.print(umidade);
    lcd.print("%");
    lcd.print("TempFh: ");
    lcd.print(fahrenheit);
    lcd.print("C");
}
}
