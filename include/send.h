#pragma once

#include "core.h"

namespace RadioTx {
    // NRF24L01 initialization
    bool init();

    // Отправка бинарного 8 байтного пакета
    bool send(const ControlPacket& pkt);

    void setChannel(uint8_t channel);
}
