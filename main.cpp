#include <Arduino.h>
#include "internet.h"
#include <WiFi.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>
#include "DHT.h"
#include <LiquidCrystal_I2C.h>

const char *mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char *mqtt_client_id = "senai134_esp_Gus";
const char *mqtt_topic_sub = "senai134/devgoogle/pubgrupo3";
const char *mqtt_topic_pub = "senai134/devgoogle/subgrupo3";
const char *disp;
const char *msg;
unsigned long tempo;

WiFiClient espClient;
PubSubClient client(espClient);

LiquidCrystal_I2C lcd(0x27,20,4);

DHT dht(14, 22);

void conectaMqtt();
void retornoMqtt(char *, byte *, unsigned int);


void setup()
{
  lcd.init();                    
  lcd.backlight();

  dht.begin();

  Serial.begin(115200);

  conectaWiFi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(retornoMqtt);
}

void loop()
{
  checkWiFi();

  client.loop();

  if (!client.connected()) 
  {
    conectaMqtt();  
  }

  
  {
    String textoDigitado = Serial.readStringUntil('\n');
    textoDigitado.trim();

    
    if (textoDigitado.length() == 0)
    {
      Serial.println("Mensagem vazia");
      return;
    }
   
    JsonDocument doc;
    doc["disp"] = "Esp32Gus";
    doc["msg"] = textoDigitado;
    doc["time"] = millis();

    String stringJson;
    serializeJson(doc, stringJson);

     
    client.publish(mqtt_topic_pub, stringJson.c_str());
    Serial.print("Enviado: ");
    Serial.println(stringJson);
  }

float t = dht.readTemperature();


if (isnan(t)) {
    Serial.println(F("Falha ao ler a temperatura"));
    return;
  }

  Serial.print(F("%  Temperatura: "));
  Serial.print(t);
  Serial.print(F("°C "));








}

void conectaMqtt()
{
  while (!client.connected())
  {
    Serial.println("Conectando ao Mqtt...");
    if (client.connect(mqtt_client_id))
    {
      Serial.println("Conectado");
      client.subscribe(mqtt_topic_sub);
    }
    else
    {
      Serial.print("Falha :");
      Serial.print(client.state());
      Serial.print("Tentando novamente em 5s.");
      delay(5000);
    }
  }
}

void retornoMqtt(char *topic, byte *payload, unsigned int length)
{

  Serial.print("Mensagem recebida em: ");
  Serial.print(topic);
  Serial.print(": ");


  String mensagemRecebida = "";
  for (int i = 0; i < length; i++)
  {
    mensagemRecebida += (char)payload[i];
  }

  Serial.print("JSON recebido: ");
  Serial.println(mensagemRecebida);

  
  JsonDocument doc;
  DeserializationError erro = deserializeJson(doc, mensagemRecebida);

  if (erro)
  {
    Serial.print("Erro ao decodificar JSON: ");
    Serial.print(erro.c_str());
    return;
  }

  
  disp = doc["disp"];
  msg = doc["msg"];
  tempo = doc["time"]; 

  Serial.println("Dados recebidos");
  Serial.print("Dispositivo: ");
  Serial.println(disp);
  Serial.print("Mensagem: ");
  Serial.println(msg);
  Serial.print("tempo: ");
  Serial.println(tempo);
  Serial.println("-------------------------");
}