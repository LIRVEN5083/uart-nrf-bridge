#include "send.h"
#include <SPI.h>
#include <RF24.h>

// Сам только недавно узнал, анонимное пространство имен, только для этого файла
namespace {
    RF24 radio(Pins::NRF_CE, Pins::NRF_CSN);
    bool isInitialized = false;
}

namespace RadioTx {

bool init() {
    if (!radio.begin()) {
        isInitialized = false;
        return false;
    }

    radio.setChannel(Config::RF_CHANNEL);
    radio.setPayloadSize(PACKET_SIZE);
    
    radio.setDataRate(RF24_1MBPS);
    
    radio.setPALevel(RF24_PA_MAX);

    radio.setAutoAck(false);
    radio.setRetries(0, 0);

    radio.openWritingPipe(Config::RF_PIPE);
    radio.stopListening();

    isInitialized = true;
    return true;
}

bool send(const ControlPacket& pkt) {
    if (!isInitialized) {
        return false;
    }

    return radio.write(&pkt, PACKET_SIZE);
}

void setChannel(uint8_t channel) {
    if (isInitialized && channel <= 125) {
        radio.setChannel(channel);
    }
}


} // namespace RadioTx
