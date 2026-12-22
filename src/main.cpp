#include <Arduino.h>
#include <string.h>
#include "core.h"
#include "send.h"

// Рукопожатие между ПК и контроллером + Хэндлер работы программы
namespace {
    uint8_t rxBuf[PACKET_SIZE];
    size_t rxIndex = 0;
    bool radioReady = false;

    void sendUartPacket(ControlPacket& pkt) {
        pkt.header1 = HEADER_1;
        pkt.header2 = HEADER_2;
        pkt.updateChecksum();
        Serial.write(reinterpret_cast<const uint8_t*>(&pkt), PACKET_SIZE);
    }

    void handlePacket(const ControlPacket& pkt) {
        if (pkt.type == CMD_PING) {
            ControlPacket pong{};
            pong.type   = CMD_PONG;
            // В leftX можно вернуть статус радиомодуля (1 = ОК, 0 = ошибка SPI)
            pong.leftX  = radioReady ? 1 : 0;
            pong.leftY  = 0;
            pong.rightX = 0;
            pong.rightY = 0;
            sendUartPacket(pong);
        }
        else if (pkt.type == DATA_STICKS) {
            if (radioReady) {
                RadioTx::send(pkt);
            }
        }
    }
}

void setup() {
    pinMode(Pins::STATUS_LED, OUTPUT);
    digitalWrite(Pins::STATUS_LED, LOW);

    Serial.begin(Config::UART_BAUD);

    radioReady = RadioTx::init();
    if (radioReady) {
        digitalWrite(Pins::STATUS_LED, HIGH);
    }
}

// Простой цикл обработки загаловков и простой отправки данных 
// в хендлер который уже работает с данными
void loop() {
    while (Serial.available() > 0) {
        uint8_t incomingByte = Serial.read();

        if (rxIndex == 0) {
            if (incomingByte == HEADER_1) {
                rxBuf[rxIndex++] = incomingByte;
            }
        }
        else if (rxIndex == 1) {
            if (incomingByte == HEADER_2) {
                rxBuf[rxIndex++] = incomingByte;
            } else {
                // Проверка на повтор заголовка 1 байта
                rxIndex = (incomingByte == HEADER_1) ? 1 : 0;
                if (rxIndex == 1) rxBuf[0] = HEADER_1;
            }
        }
        else {
            rxBuf[rxIndex++] = incomingByte;

            if (rxIndex == PACKET_SIZE) {
                ControlPacket pkt;
                memcpy(&pkt, rxBuf, PACKET_SIZE);

                if (pkt.isValid()) {
                    handlePacket(pkt);
                }
                rxIndex = 0;
            }
        }
    }
}
