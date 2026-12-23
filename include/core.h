#pragma once

#include <Arduino.h>
#include <stdint.h>
#include <stddef.h>

namespace Pins {
    constexpr uint8_t NRF_CE   = 9;   // Chip Enable (активация RX/TX)
    constexpr uint8_t NRF_CSN  = 10;  // SPI Chip Select Not
    constexpr uint8_t STATUS_LED = 4; // Внешний светодиод статуса (вместо D13)
}

// Настройки радио
namespace Config {
    constexpr uint32_t UART_BAUD   = 115200;
    constexpr uint8_t  RF_CHANNEL  = 108; // 2.508 ГГц
    constexpr uint8_t  RF_PIPE[6]  = "RC_01"; // 5-байтный адрес трубы + '\0'
}

// ПРОТОКОЛ UART / RF
constexpr uint8_t HEADER_1     = 0x55;
constexpr uint8_t HEADER_2     = 0xAA;
constexpr uint8_t STICK_CENTER = 127;
constexpr size_t  PACKET_SIZE  = 8;

enum PacketType : uint8_t {
    CMD_PING    = 0x01, // Запрос проверки связи от ПК
    CMD_PONG    = 0x02, // Ответ от Arduino Nano
    CMD_SET_FREQ = 0x03,  // Смена канала NRF24
    DATA_STICKS = 0x10  // Рабочий пакет с координатами стиков
};

// Сам протокол
// pack(push) и pack(pop) позволяет меня правила выравнивания, в нашем случае по 1 байту
#pragma pack(push, 1)
struct ControlPacket {
    uint8_t header1;
    uint8_t header2;
    uint8_t type;
    uint8_t leftX;
    uint8_t leftY;
    uint8_t rightX;
    uint8_t rightY;
    uint8_t checksum;

    void updateChecksum() {
        checksum = header1 ^ header2 ^ type ^ leftX ^ leftY ^ rightX ^ rightY;
    }

    bool isValid() const {
        uint8_t expected = header1 ^ header2 ^ type ^ leftX ^ leftY ^ rightX ^ rightY;
        return (header1 == HEADER_1) &&
               (header2 == HEADER_2) &&
               (checksum == expected);
    }
};
#pragma pack(pop)

static_assert(sizeof(ControlPacket) == PACKET_SIZE, "ControlPacket must be exactly 8 bytes");
