#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Servo.h>

//Conexion Wifi
const char* ssid = "********";
const char* password = "*******";

// Parámetros del servidor MQTT
const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;
const char* mqtt_user = "";
const char* mqtt_password = "";

// SERVO
const int servoPin = D4;  // Pin donde se conecta el servo
Servo myServo;

// Cliente WiFi y MQTT
WiFiClient espClient;
PubSubClient client(espClient);

// Flag para indicar si se ha realizado la conexión WiFi y MQTT
bool connected = false;

// Función para conectar al servidor MQTT
void connectToMqtt() {
  Serial.println("Conectando al servidor MQTT...");
  if (client.connect("  ", mqtt_user, mqtt_password)) {
    Serial.println("Conexión exitosa al servidor MQTT");
    client.subscribe("jack");
    connected = true;
  } else {
    Serial.print("Error al conectar al servidor MQTT. Código de error: ");
    Serial.println(client.state());
  }
}

// Función para manejar los mensajes MQTT recibidos
void callback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.print("Mensaje recibido: ");
  Serial.println(message);
  
  // ACCION SEGUN MENSAJE
  if (message == "on") {
    myServo.write(120);
    client.publish("jack", "SE ENTREGO COMIDA");
    Serial.println("Moviendo el servo a 180 grados");
    delay(400);
    myServo.write(0); 
   }
}

void setup() {
  Serial.begin(115200);
  //Iniciamos el servo
  myServo.attach(servoPin);3
  //iniciamos en la posicion 0
  myServo.write(0);
  
  WiFi.begin(ssid, password);
  Serial.println("Conectando al WiFi...");
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  
  Serial.println("Conexión WiFi exitosa");
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  connectToMqtt(); // Conectarse al servidor MQTT después de la conexión WiFi
}

void loop() {
  if (!client.connected()) {
    connectToMqtt();
  }
  
  client.loop();
  
}
