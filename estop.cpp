#include <stdio.h>
#include "pico/stdlib.h"
#include <string>
#include <iostream>
// #include "hardware/spi.h"
#include "LoRa-RP2040.h"
#include "Adafruit_NeoPixel.hpp"
#include "pico/sleep.h"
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
#define SPREADING_FACTOR 9
#define LED_PIN 13
#define STATUS_LED_PIN 16
// #define CONFIG_RADIO LoRa.setSpreadingFactor(12); LoRa.setSignalBandwidth(62.5E3); LoRa.setCodingRate4(8);LoRa.setTxPower(17); LoRa.enableCrc();

// #define receiver 0

// #include "blink.pio.h"

// void blink_pin_forever(PIO pio, uint sm, uint offset, uint pin, uint freq) {
//     blink_program_init(pio, sm, offset, pin);
//     pio_sm_set_enabled(pio, sm, true);

//     printf("Blinking pin %d at %d Hz\n", pin, freq);

//     // PIO counter program takes 3 more cycles in total than we pass as
//     // input (wait for n + 1; mov; jmp)
//     pio->txf[sm] = (125000000 / (2 * freq)) - 3;
// }


#ifndef receiver
int main()
{
    stdio_init_all();
    uint64_t lastBlinkTime = get_absolute_time();
    bool LedOn = false;
    bool currentlyAwake = true;

    // SPI initialisation. This example will use SPI at 1MHz.
    printf("Starting ESTOP Button GPIO");
    gpio_init(ESTOP_GPIO);
    gpio_set_dir(ESTOP_GPIO, false);
    gpio_set_pulls(ESTOP_GPIO, true, false);

    printf("Starting LED in ESTOP button");
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, true);

    printf("Starting NEOPIXEL");
    Adafruit_NeoPixel pixel (1, STATUS_LED_PIN, NEO_RGB + NEO_KHZ800);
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

    uint8_t counter = 0;

    while (true){
        gpio_acknowledge_irq(PIN_DIO0, GPIO_IRQ_EDGE_RISE);
        gpio_set_dormant_irq_enabled(PIN_DIO0, GPIO_IRQ_EDGE_RISE, true);
        sleep_run_from
        // std::string message = "Sending: Hello" + std::to_string(counter);
        // printf("%s\n", message.c_str());
        LoRa.beginPacket();
        if (!gpio_get(ESTOP_GPIO)){
            LoRa.print("GOOD");
            LoRa.print(counter);
            if (LedOn){
                gpio_put(LED_PIN, false);
                LedOn = false;
            }
            pixel.setPixelColor(0, pixel.Color(0, 255, 0));
            pixel.show();
        } 
        else {
            LoRa.print("BAD");
            LoRa.print(counter);
            uint64_t currentTime = get_absolute_time();
            if (lastBlinkTime - currentTime > 1000000){
                LedOn = !LedOn;
                gpio_put(LED_PIN, LedOn);
                lastBlinkTime = currentTime;
            }
            pixel.setPixelColor(0, pixel.Color(255, 0, 0));
            pixel.show();
        }
        LoRa.endPacket();
        counter++;
        sleep_ms(100);
    }
    return 0;

    // spi_init(SPI_PORT, 1000*1000);
    // gpio_set_function(PIN_MISO, GPIO_FUNC_SPI);
    // gpio_set_function(PIN_CS,   GPIO_FUNC_SIO);
    // gpio_set_function(PIN_SCK,  GPIO_FUNC_SPI);
    // gpio_set_function(PIN_MOSI, GPIO_FUNC_SPI);
    
    // Chip select is active-low, so we'll initialise it to a driven-high state
    // gpio_set_dir(PIN_CS, GPIO_OUT);
    // gpio_put(PIN_CS, 1);
    // For more examples of SPI use see https://github.com/raspberrypi/pico-examples/tree/master/spi

    // PIO Blinking example
    // PIO pio = pio0;
    // uint offset = pio_add_program(pio, &blink_program);
    // printf("Loaded program at %d\n", offset);
    
    // #ifdef PICO_DEFAULT_LED_PIN
    // blink_pin_forever(pio, 0, offset, PICO_DEFAULT_LED_PIN, 3);
    // #else
    // blink_pin_forever(pio, 0, offset, 6, 3);
    // #endif
    // For more pio examples see https://github.com/raspberrypi/pico-examples/tree/master/pio

    // while (true) {
    //     printf("Hello, world!\n");
    //     sleep_ms(1000);
    // }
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