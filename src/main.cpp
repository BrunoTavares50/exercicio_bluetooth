#include <Arduino.h>
#include <BluetoothSerial.h>
#include <Bounce2.h>

#define pinLed 2
#define botao 0

unsigned long tempoA;
unsigned long tempoI;

bool pisca;
bool estLed;
bool estBotao;
bool tempoBotao;

BluetoothSerial BT;
Bounce botaozinho = Bounce();

// F4:65:0B:47:1F:56
uint8_t endSlave[] = {0xF4, 0x65, 0x0B, 0x47, 0x1F, 0x56};

void setup()
{
  Serial.begin(9600);
  Serial.setTimeout(5000);
  pinMode(pinLed, OUTPUT);
  botaozinho.attach(0, INPUT_PULLUP);

  if (BT.begin("EspMasterBrunotp", true))
  {
    Serial.println("Bluetooth iniciado com sucesso");
  }
  else
  {
    Serial.println("Erro ao iniciar o bluetooth");
  }

  if (BT.connect(endSlave))
  {
    Serial.println("Conectado com sucesso");
  }
  else
  {
    Serial.println("Erro ao conectar");
  }
}

void loop()
{
  tempoA = millis();
  botaozinho.update();
  tempoBotao = botaozinho.read();

  if (BT.available())
  {
    String mensagemRecebida = BT.readStringUntil('\n');
    mensagemRecebida.trim();
    Serial.printf("\nMensagem recebida: %s", mensagemRecebida);


    if (mensagemRecebida == "liga")
    {
      digitalWrite(pinLed, HIGH);
    }

    else if (mensagemRecebida == "desliga")
    {
      digitalWrite(pinLed, LOW);
      pisca = 0;
    }
    else if (mensagemRecebida == "pisca")
    {
      pisca = 1;
    }
  }

  if(botaozinho.fell() && estBotao == 0)
  {
    estBotao = 1;
    BT.println("liga");
  }
  else if(botaozinho.fell() && estBotao == 1)
  {
    estBotao = 0;
    BT.println("desliga");
  }


  if(tempoBotao == 0 && botaozinho.currentDuration() == 2000)
  {
    tempoBotao = 1;
    BT.println("pisca");
  }
  
  //Serial.println(botaozinho.currentDuration());

    

  if (pisca)
  {
    if (tempoA - tempoI >= 500)
    {
      estLed = !estLed;
      tempoI = tempoA;
    }
    digitalWrite(pinLed, estLed);
  }

   

  if (Serial.available())
  {
    String mensagemEnviar = Serial.readStringUntil('\n');
    mensagemEnviar.trim();

    
    
    if (!mensagemEnviar.equals(""))
    {
      Serial.printf("Mensagem enviada: %s\n", mensagemEnviar);
      BT.println(mensagemEnviar);
      Serial.println("");
    }
  }
}