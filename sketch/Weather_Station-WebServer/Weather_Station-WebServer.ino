#include <DHT.h>
#include <NewPing.h>

// =========================================================
// BLOCO 1: BIBLIOTECAS, PINOS E CONFIGURAÇÃO DOS SENSORES
// =========================================================
// Bibliotecas para conectar o ESP32 ao Wi-Fi e criar um servidor web local
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>

// Importa o arquivo que guarda o código HTML da página dentro da memória do ESP32 (variável MAIN_page)
#include "index.h"  
#include "style.h"
#include "script.h"
WebServer server(80); // Cria o servidor na porta 80 (padrão HTTP)

// Configura o sensor de Temperatura e Umidade (DHT22) conectado no pino digital 4
#include <DHT.h>
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Configura o sensor ultrassônico (usado aqui para simular um anemômetro/vento) nos pinos 19 e 18
#include <NewPing.h>
#define trigger 19
#define echo 18
#define max_distancia 300 // Distância máxima de leitura em cm
NewPing sonar(trigger, echo, max_distancia);

// =========================================================
// BLOCO 2: CREDENCIAIS WI-FI E ROTAS DO SERVIDOR WEB
// =========================================================
// Nome e senha da rede Wi-Fi onde o ESP32 vai se conectar
const char* ssid = "Rede";
const char* password = "Senha";

// Função chamada quando o usuário acessa o endereço principal (ex: http://192.168.1)
void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", MAIN_page);
}
// =========================================================
// ENVIO DO CSS PARA O NAVEGADOR
// =========================================================
void handleCSS() {
  server.send_P(200, "text/css", STYLE_page);
}

// =========================================================
// ENVIO DO JAVASCRIPT PARA O NAVEGADOR
// =========================================================
void handleJS() {
  server.send_P(200, "application/javascript", SCRIPT_page);
}

// Função chamada automaticamente pelo JavaScript em segundo plano para buscar dados atualizados
void handleADC() {
  XML_response(); // Gera e envia o XML com as leituras atuais dos sensores
}

// =========================================================
// BLOCO 3: INICIALIZAÇÃO DO SISTEMA (EXECUTA UMA VEZ AO LIGAR)
// =========================================================
void setup() {
  Serial.begin(115200); // Inicia a comunicação serial para exibir mensagens de diagnóstico no PC
  Serial.println();
  Serial.println("Inicializando Sketch...");

  // Configura o ESP32 no modo Estação (STA) para se conectar a um roteador Wi-Fi existente
  WiFi.mode(WIFI_STA); 
  WiFi.begin(ssid, password);

  Serial.println("Connecting to ");
  Serial.print(ssid);

  // Trava a execução enquanto o Wi-Fi não conecta, imprimindo pontos na tela
  while (WiFi.waitForConnectResult() != WL_CONNECTED) {      
    Serial.print(".");
  }

  // Exibe no Monitor Serial o IP atribuído ao ESP32 (é esse IP que você digita no navegador)
  Serial.println("");
  Serial.print("Connected to ");
  Serial.println(ssid);
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Associa os endereços URL às suas respectivas funções de resposta
 server.on("/", handleRoot);
server.on("/readADC", handleADC);

// Rotas dos arquivos utilizados pela página HTML
server.on("/css/main.css", handleCSS);
server.on("/js/script.js", handleJS);
  server.begin(); // Liga o servidor web
  Serial.println("HTTP server started");
  dht.begin();    // Inicializa o sensor DHT22
}

// =========================================================
// BLOCO 4: LOOP PRINCIPAL (EXECUTA CONTINUAMENTE)
// =========================================================
void loop() {   
  server.handleClient(); // Fica escutando e respondendo às requisições feitas pelo navegador
  delay(1);              // Pequena pausa de 1ms para estabilidade do processador
}


// =========================================================
// BLOCO 5: LEITURA DOS SENSORES E ENVIO EM XML
// =========================================================
void XML_response() {

  // 1. Lê a temperatura e a umidade do DHT22.
  // Utiliza float para preservar as casas decimais.
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // 2. Verifica se o sensor apresentou erro de leitura.
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Erro na leitura do DHT22!");

    // Envia erro HTTP para o navegador.
    server.send(503, "text/plain",
                "Sensor DHT22 indisponivel");
    return;
  }

  // 3. Realiza cinco medições no ultrassônico.
  unsigned int distancia =
      sonar.convert_cm(sonar.ping_median(5));

  // 4. Calcula a velocidade SIMULADA do vento.
  // 10 cm = 90 km/h
  // 100 cm = 0 km/h
  // Sem eco = 0 km/h

  int velocidadeVento = 0;

  if (distancia > 0) {
    velocidadeVento =
        map(distancia, 10, 100, 90, 0);

    velocidadeVento =
        constrain(velocidadeVento, 0, 90);
  }

  

  // 6. Monta os dados no formato XML.
  // A ordem corresponde aos tres medidores.

  String content = "<?xml version=\"1.0\"?>";
  content += "<inputs>";

  // Medidor 1: Temperatura
  content += "<analog>";
  content += String(temperature, 1);
  content += "</analog>";

  // Medidor 2: Umidade
  content += "<analog>";
  content += String(humidity, 1);
  content += "</analog>";

  // Medidor 3: Vento simulado
  content += "<analog>";
  content += String(velocidadeVento);
  content += "</analog>";


  content += "</inputs>";

  // 7. Exibe os valores no Monitor Serial.
  Serial.print("Temperatura: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Umidade: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Distancia: ");
  Serial.print(distancia);
  Serial.println(" cm");

  Serial.print("Vento simulado: ");
  Serial.print(velocidadeVento);
  Serial.println(" km/h");


  Serial.println("------------------------");

  // 8. Envia os valores para a página web.
  server.send(200, "text/xml", content);
}
