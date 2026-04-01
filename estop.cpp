#include <stdio.h>
#include "pico/stdlib.h"
#include <string>
#include <iostream>
// #include "hardware/spi.h"
#include "LoRa-RP2040.h"
#include "Adafruit_NeoPixel.hpp"
#include "pico/sleep.h"
#include "hardware/adc.h"
// #include "hardware/pio.h"

// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments

#define PIN_CS 1
#define PIN_RESET 8
#define PIN_DIO0 7
#define FREQUENCY 433E6
#define BANDWIDTH 62.5E3
#define ESTOP_GPIO 14
#define CODING_RATE_4 5
#define SPREADING_FACTOR 7
#define LED_PIN 13
#define STATUS_LED_PIN 16
#define BATTERY_GPIO 26
// #define CONFIG_RADIO LoRa.setSpreadingFactor(12); LoRa.setSignalBandwidth(62.5E3); LoRa.setCodingRate4(8);LoRa.setTxPower(17); LoRa.enableCrc();

// #define receiver 0

#define testADC 0

// #include "blink.pio.h"

// void blink_pin_forever(PIO pio, uint sm, uint offset, uint pin, uint freq) {
//     blink_program_init(pio, sm, offset, pin);
//     pio_sm_set_enabled(pio, sm, true);

//     printf("Blinking pin %d at %d Hz\n", pin, freq);

//     // PIO counter program takes 3 more cycles in total than we pass as
//     // input (wait for n + 1; mov; jmp)
//     pio->txf[sm] = (125000000 / (2 * freq)) - 3;
// }
#ifdef testADC


#else
#ifndef receiver

Adafruit_NeoPixel pixel;

bool currentlyAwake = false;

static void callback_awake(uint alarmNum){

}

static void sleep(uint32_t ms){
    sleep_goto_sleep_for(ms, &callback_awake);
}

static void estop_hit(uint gpio, uint32_t callbackEvent){
    stop();
    if (!currentlyAwake){
        currentlyAwake = true;
        amCurrentlyAwake();
    }
}

int main()
{
    stdio_init_all();
    bool currentlyAwake = true;

    // SPI initialisation. This example will use SPI at 1MHz.
    printf("Starting ESTOP Button GPIO");
    gpio_init(ESTOP_GPIO);
    gpio_set_dir(ESTOP_GPIO, false);
    gpio_set_pulls(ESTOP_GPIO, true, false);
    gpio_set_irq_enabled_with_callback(ESTOP_GPIO, GPIO_IRQ_EDGE_RISE, true, &estop_hit);

    printf("Starting LED in ESTOP button");
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, true);

    printf("Starting BATTERY ADC");
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);

    printf("Starting NEOPIXEL");
    pixel = Adafruit_NeoPixel(1, STATUS_LED_PIN, NEO_RGB + NEO_KHZ800);
    pixel.begin();
    pixel.clear();

    printf("Starting LORA\n");
    

    LoRa.setPins(PIN_CS, PIN_RESET, PIN_DIO0);

    if (!LoRa.begin(FREQUENCY)){
        printf("JK! LoRa starting failed!\n");
        return -1;
    }

    
    LoRa.setSpreadingFactor(SPREADING_FACTOR);      // max reliability
    LoRa.setSignalBandwidth(BANDWIDTH);   // or lower
    LoRa.setCodingRate4(CODING_RATE_4);           // max redundancy
    LoRa.setTxPower(17);   
    LoRa.enableCrc();

    // uint8_t counter = 0;

    while (true){
        currentlyAwake = false;
        sleep(1000);
        LoRa.receive();
        
        absolute_time_t deadline = make_timeout_time_ms(150);
        while (absolute_time_diff_us(get_absolute_time(), deadline) > 0){
            int packetSize = LoRa.parsePacket();
            if (packetSize){
                if (read() == "wake") {
                    currentlyAwake = true;
                }
            }
        }
        if (!currentlyAwake){
            LoRa.sleep();
        } else {
            amCurrentlyAwake();
        }
        
    }
    return 0;

}

uint64_t lastBlinkTime = get_absolute_time();
uint64_t lastReceiveTime = 0;
bool LedOn = false;

void amCurrentlyAwake(){
    lastReceiveTime = get_absolute_time();
    while (currentlyAwake){
        uint64_t currentTime = get_absolute_time();
        if (currentTime - lastReceiveTime > 3000000){
            uint64_t stopTime = currentTime + 10000000;
            while (get_absolute_time() < stopTime){
                stop();
            }
        }
        if (!gpio_get(ESTOP_GPIO)){
            send("GOOD");
            setStatus(0, 100, 0);
            if (LedOn){
                gpio_put(LED_PIN, false);
                LedOn = false;
            }
        } 
        else {
            stop();
        }
        sleep_ms(100);
        std::string message = read();
        if (message == "DONE"){
            send("DONE");
            currentlyAwake = false;
        } else if (message == "PING") {
            lastReceiveTime = get_absolute_time();
        } else if (message == "ESTOP") {
            setStatus(255, 0, 0);
        }
    }
    setStatus(0, 0, 0);
}

void stop(){
    send("STOP");
    setStatus(255, 0, 0);
}

void setStatus(int r, int g, int b){
    pixel.setPixelColor(0, pixel.Color(r, g, b));
    pixel.show();
}

bool send(const char* message, int timeoutMS = 1000){
    uint64_t startTime = get_absolute_time();
    while (!safeToSend()){
        if (get_absolute_time() - startTime > timeoutMS * 1000){
            return false;
        }
        sleep_ms(50);
    }
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}

bool safeToSend(){
    uint8_t s = LoRa.readRegister(0x18);
    bool signalDetected    = s & (1 << 0);
    bool signalSynchronized = s & (1 << 1);
    bool headerValid       = s & (1 << 3);

    return !(signalDetected || signalSynchronized || headerValid);
}

std::string read(){
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        std::string message;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            message += c;
            printf("%c", c);
        }
        printf("\n");
        return message;
    }
    return "";
}
#else
int main()
{
    stdio_init_all();

    // SPI initialisation. This example will use SPI at 1MHz.
    printf("Starting LORA Receiver\n");

    LoRa.setPins(PIN_CS, PIN_RESET, PIN_DIO0);

    if (!LoRa.begin(FREQUENCY)){
        printf("JK! LoRa starting failed!\n");
        return -1;
    }
    LoRa.setSpreadingFactor(SPREADING_FACTOR);      // max reliability
    LoRa.setSignalBandwidth(BANDWIDTH);  // or lower
    LoRa.setCodingRate4(CODING_RATE_4);           // max redundancy
    LoRa.setTxPower(17);   
    LoRa.enableCrc();

    uint8_t counter = 0;

    while (true){
        int packetSize = LoRa.parsePacket();
        if (packetSize){
            printf("Received packet \n");
            while (LoRa.available()) {
                char c = (char)LoRa.read();
                printf("%c", c);
            }
            printf("\n");
        }
    }
    return 0;
}
#endif

#endif