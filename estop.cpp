// #define receiver 0

// #define testADC 0

// #define passThroughUART 0

// #define roundTripTime 0

// #define test

#include <stdio.h>
#include "pico/stdlib.h"
#include "LoRa-RP2040.h"
// #include "Adafruit_NeoPixel.hpp"
#include "pico/sleep.h"
#include "hardware/adc.h"
#include "hardware/uart.h"
#include <algorithm>
#include "estop.h"
#include <cstring>
#include "WS2812.hpp"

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
#define BATTERY_GPIO 26
// #define CONFIG_RADIO LoRa.setSpreadingFactor(12); LoRa.setSignalBandwidth(62.5E3); LoRa.setCodingRate4(8);LoRa.setTxPower(17); LoRa.enableCrc();



// #include "blink.pio.h"

// void blink_pin_forever(PIO pio, uint sm, uint offset, uint pin, uint freq) {
//     blink_program_init(pio, sm, offset, pin);
//     pio_sm_set_enabled(pio, sm, true);

//     printf("Blinking pin %d at %d Hz\n", pin, freq);

//     // PIO counter program takes 3 more cycles in total than we pass as
//     // input (wait for n + 1; mov; jmp)
//     pio->txf[sm] = (125000000 / (2 * freq)) - 3;
// }

#ifdef roundTripTime
#ifndef receiver

char msg[255];

void read(){
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        uint8_t i = 0;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            msg[i] = c;
            i++;
            printf("%c", c);
        }
        printf("\n");
        msg[i] = '\0';
    } else {
        msg[0] = '\0';
    }
}

bool send(const char* message){
    printf("Sending packet %s\n", message);
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}


int main() {
    stdio_init_all();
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
    printf("Done Lora\n");
    uint8_t count = 0;
    while (true){
        send("ping1");
        absolute_time_t start = get_absolute_time();
        while (strcmp(msg, "ping2") != 0) {
            read();
            sleep_ms(0.1);
        }
        printf("ms roundTrip: %d \n", absolute_time_diff_us(start, get_absolute_time()));
        sleep_ms(1000);
    }
}



#else

char msg[255];

void read(){
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        uint8_t i = 0;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            msg[i] = c;
            i++;
            printf("%c", c);
        }
        printf("\n");
        msg[i] = '\0';
    } else {
        msg[0] = '\0';
    }
}

bool send(const char* message){
    printf("Sending packet %s\n", message);
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}


int main() {
    stdio_init_all();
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
    printf("Done Lora\n");
    uint8_t count = 0;
    while (true){
        absolute_time_t start = get_absolute_time();
        while (strcmp(msg, "ping1") != 0) {
            read();
            sleep_ms(0.1);
        }
        send("ping2");
        printf("ms onetrip rec: %d \n", absolute_time_diff_us(start, get_absolute_time()));
        sleep_ms(100);
    }
}
#endif

#elifdef test

#ifndef receiver

static void callback_awake(uint alarmNum){
    // printf("Callback awake\n");
    hardware_alarm_cancel(alarmNum);
    hardware_alarm_unclaim(alarmNum);

}

static void sleep(uint32_t ms){
    printf("Sleeping for %d\n", ms);
    sleep_goto_sleep_for(ms, &callback_awake);
    sleep_power_up();
}

bool send(const char* message){
    // absolute_time_t startTime = get_absolute_time();
    // while (!safeToSend()){
    //     printf("Not safe to send yet\n");
    //     if (absolute_time_diff_us(startTime, get_absolute_time()) > timeoutMS * 1000){
    //         printf("Timed out while waiting for receiver\n");
    //         return false;
    //     }
    //     sleep_ms(50);
    // }
    printf("Sending packet %s\n", message);
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}

int main(){
    stdio_init_all();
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
    printf("Done Lora\n");
    uint8_t count = 0;
    while (true){
        send("hi %d");
        count ++;
        sleep_ms(500);
    }
}
#else

void read(){
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        uint8_t i = 0;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            msg[i] = c;
            i++;
            printf("%c", c);
        }
        printf("\n");
        msg[i] = '\0';
    } else {
        msg[0] = '\0';
    }
}

char msg[255];

int main(){
    stdio_init_all();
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

    while (true){
        read();
        printf(msg[0] == "\0" ? "" : msg + "\n");
        sleep_ms(100);
    }
}


#endif

#elifdef passThroughUART
int main(){
    stdio_init_all();

    uart_init(uart0, 115200);
    gpio_set_function(0, GPIO_FUNC_UART);
    gpio_set_function(1, GPIO_FUNC_UART);
    while (true) {
        if (uart_is_readable(uart0)){
            char c = uart_getc(uart0);
            putchar(c);
        }
    }
}
#elifdef testADC
int main() {
    stdio_init_all();
    adc_init();
    adc_gpio_init(26);
    adc_select_input(0);
    while (true) {
        printf("%f\n", adc_read() * 0.00161737f - 0.0511989f);
        sleep_ms(100);
    }
}
#else
#ifndef receiver

WS2812 pixel(STATUS_LED_PIN, 1, pio0, 0, WS2812::FORMAT_GRB);

absolute_time_t lastBlinkTime = get_absolute_time();
absolute_time_t lastReceiveTime = get_absolute_time();
bool LedOn = false;

volatile bool currentlyAwake = false;

static void callback_awake(uint alarmNum){
    // printf("Callback awake\n");
    hardware_alarm_cancel(alarmNum);
    hardware_alarm_unclaim(alarmNum);

}

static void sleep(uint32_t ms){
    printf("Sleeping for %d\n", ms);
    sleep_goto_sleep_for(ms, &callback_awake);
    sleep_power_up();
}

static void estop_hit(uint gpio, uint32_t callbackEvent){
    printf("Estop hit while asleep\n");
    currentlyAwake = true;
}

char msg[255];

// int uart_putchar(char c){
//     uart_putc(uart1, c);
//     return c;
// }

int main()
{
    stdio_init_all();


    // SPI initialisation. This example will use SPI at 1MHz.
    printf("Starting ESTOP Button GPIO\n");
    gpio_init(ESTOP_GPIO);
    gpio_set_dir(ESTOP_GPIO, false);
    gpio_set_pulls(ESTOP_GPIO, true, false);
    gpio_set_irq_enabled_with_callback(ESTOP_GPIO, GPIO_IRQ_EDGE_RISE, true, &estop_hit);

    printf("Starting LED in ESTOP button\n");
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, true);

    printf("Starting BATTERY ADC\n");
    adc_init();
    adc_gpio_init(BATTERY_GPIO);
    adc_select_input(0);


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
    printf("Done Lora\n");

    LoRa.receive();

    // uint8_t counter = 0;

    while (true){
        currentlyAwake = false;
        // if (LedOn){
        gpio_put(LED_PIN, false);
        LedOn = false;
            // LedOn = false;
        // }
        printf("Here\n");
        sleep(2000);
        printf("There\n");
        setStatus(0, 0, 0, false);
        absolute_time_t deadline = make_timeout_time_ms(200);
        while (absolute_time_diff_us(get_absolute_time(), deadline) > 0){
            if (hasMessage()){
                deadline = make_timeout_time_ms(150);
            }
            read();
            if (strcmp(msg, "WAKE") == 0) {
                printf("Received Wake\n");
                sleep_ms(3000);
                absolute_time_t start = get_absolute_time();
                while (strcmp(msg, "PING") != 0 && absolute_time_diff_us(start, get_absolute_time()) < 2000000){
                    send("GOOD");
                    sleep_ms(800);
                    read();                  
                }
                if (absolute_time_diff_us(start, get_absolute_time()) >= 3000000) {
                    continue;
                }
                currentlyAwake = true;
            }
            if (calculate(gpio_get(ESTOP_GPIO))){
                printf("Estop Pressed While Polling\n");
                currentlyAwake = true;
            }
            sleep_ms(10);
        }
        if (!currentlyAwake){
            printf("Sleeping LoRa\n");
            LoRa.sleep();
        } else {
            amCurrentlyAwake();
        }
        setStatus(0, 0, 0, true);
        
    }
    return 0;

}

// absolute_time_t lastSent = get_absolute_time();

void amCurrentlyAwake(){
    printf("Started amCurrentlyAwake\n");
    printf("Started new Connection\n\n\n\n");

    lastReceiveTime = get_absolute_time();
    while (currentlyAwake){
        absolute_time_t currentTime = get_absolute_time();
        if (absolute_time_diff_us(lastReceiveTime, currentTime) > 3000000){
            printf("Timed out connection\n");
            absolute_time_t stopTime = delayed_by_us(currentTime, 10000000);
            while (absolute_time_diff_us(get_absolute_time(), stopTime) > 0){
                printf("Stopping due to timeout\n");
                stop();
                blinkESTOP();
                sleep_ms(100);
            }
            currentlyAwake = false;
            break;
        }
        if (calculate(gpio_get(ESTOP_GPIO))){
            stop();
            blinkESTOP();
        }
        sleep_ms(100);
        read();
        if (strcmp(msg, "DONE") == 0){
            printf("Received Done\n");
            send("DONE");
            currentlyAwake = false;
        } else if (strcmp(msg, "PING") == 0) {
            printf("Received Ping\n");
            lastReceiveTime = get_absolute_time();
            if (!calculate(gpio_get(ESTOP_GPIO))){
                // send("GOOD");
                sleep_ms(400);
                printf("GOOD");
                send("GOOD");
                setStatus(0, 100, 0);
                // if (LedOn){
                gpio_put(LED_PIN, false);
                LedOn = false;
                // }
            } else {
                absolute_time_t stopTime = delayed_by_us(currentTime, 1000000);
                while (absolute_time_diff_us(get_absolute_time(), stopTime) > 0){
                    printf("Stopping due to Estop Button\n");
                    stop();
                    blinkESTOP();
                    sleep_ms(100);
                }
                // stop();
                // blinkESTOP();
            }
        } else if (strcmp(msg, "ESTOP") == 0) {
            printf("Received remote EStop\n");
            setStatus(255, 0, 0, true);
        }
    }
    setStatus(0, 0, 0);
}

void blinkESTOP(){
    if (absolute_time_diff_us(lastBlinkTime, get_absolute_time()) > 1000000){
        gpio_put(LED_PIN, LedOn);
        LedOn = !LedOn;
        lastBlinkTime = get_absolute_time();
    }
}

void stop(){
    printf("STOP\n");
    send("STOP");
    setStatus(255, 0, 0);
}

void setStatus(int r, int g, int b, bool force){
    if (!force && lowBattery()){
        printf("Color set: %d %d %d\n", std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b);
        // if (pixel.getPixelColor(0) == pixel.Color(std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b)) {
        //     return;
        // }
        pixel.fill(WS2812::RGB(std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b));
        pixel.show();
    } else {
        printf("Color set: %d %d %d\n", r, g, b);
        // if (pixel.getPixelColor(0) == pixel.Color(r, g, b)) {
        //     return;
        // }
        pixel.fill(WS2812::RGB(r, g, b));
        pixel.show();
    }
    
}

bool lowBattery(){
    adc_select_input(0);
    return ((adc_read() * 0.00161737f - 0.0511989f) < 3.3);
}

bool send(const char* message, int timeoutMS){
    absolute_time_t startTime = get_absolute_time();
    while (!safeToSend()){
        printf("Not safe to send yet\n");
        if (absolute_time_diff_us(startTime, get_absolute_time()) > timeoutMS * 1000){
            printf("Timed out while waiting for receiver\n");
            return false;
        }
        sleep_ms(50);
    }
    printf("Sending packet %s\n", message);
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}

bool safeToSend(){
    
    return true;
}

bool hasMessage(){
    uint8_t s = LoRa.readRegister(0x18);
    bool signalDetected    = s & (1 << 0);
    bool signalSynchronized = s & (1 << 1);
    bool headerValid       = s & (1 << 3);

    return (signalSynchronized || headerValid);
}

void read(){
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        uint8_t i = 0;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            msg[i] = c;
            i++;
            printf("%c", c);
        }
        printf("\n");
        msg[i] = '\0';
    } else {
        msg[0] = '\0';
    }
}

absolute_time_t lastChangeTime = get_absolute_time();
bool lastChange = false;
bool calculate(bool debounce) {
    uint32_t debounce_time = debounce ? 20000 : 1000000;
    if (debounce != lastChange) {
        if (absolute_time_diff_us(lastChangeTime, get_absolute_time()) > debounce_time){
            lastChange = debounce;
            lastChangeTime = get_absolute_time();
            return debounce;
        }
        return lastChange;
    } else {
        lastChangeTime = get_absolute_time();
    }
    return lastChange;
}
#else
#define RELAY_GPIO 14
char msg[255];
void setUp(){
    // SPI initialisation. This example will use SPI at 1MHz.
    printf("Starting LORA Receiver\n");

    LoRa.setPins(PIN_CS, PIN_RESET, PIN_DIO0);

    if (!LoRa.begin(FREQUENCY)){
        printf("JK! LoRa starting failed!\n");
        return;
    }
    LoRa.setSpreadingFactor(SPREADING_FACTOR);      // max reliability
    LoRa.setSignalBandwidth(BANDWIDTH);  // or lower
    LoRa.setCodingRate4(CODING_RATE_4);           // max redundancy
    LoRa.setTxPower(17);   
    LoRa.enableCrc();

    printf("Starting Relay Switch GPIO");
    gpio_init(RELAY_GPIO);
    gpio_set_dir(RELAY_GPIO, true);
    gpio_put(RELAY_GPIO, false);
}

absolute_time_t lastSent = get_absolute_time();
absolute_time_t lastReceived = get_absolute_time();
bool stopped = false;

int main()
{
    stdio_init_all();
    setUp();
    bool connected = false;
    while (!connected){
        absolute_time_t lastBroadcast = get_absolute_time();
        while (absolute_time_diff_us(lastBroadcast, get_absolute_time()) < 3000000) {
            send("WAKE");
            sleep_ms(50);
        }
        lastBroadcast = get_absolute_time();
        while (absolute_time_diff_us(lastBroadcast, get_absolute_time()) < 2000000){
            read();
            printf("%s", msg);
            if (strcmp(msg, "GOOD") == 0) {
                send("PING");
                connected = true;
                stopped = false;
                gpio_put(RELAY_GPIO, false);
                setStatus(0, 50, 0, true);
                lastReceived = get_absolute_time();
            } else if (strcmp(msg, "STOP") == 0) {
                connected = true;
                stopped = true;
                gpio_put(RELAY_GPIO, true);
                setStatus(50, 0, 0, true);
                lastReceived = get_absolute_time();
            }
            sleep_ms(100);
        }        
    }
    lastReceived = get_absolute_time();
    LoRa.receive();
    while (!stopped) {
        if (absolute_time_diff_us(lastSent, get_absolute_time()) > 1000000){
            printf("Sending Ping");
            send("PING");
            lastSent = get_absolute_time();
        }
        if (absolute_time_diff_us(lastReceived, get_absolute_time()) > 5000000){
            send("ESTOP");
            stopped = true;
            gpio_put(RELAY_GPIO, true);
            setStatus(50, 50, 0);
        }
        // LoRa.receive();
        read();
        if (strcmp(msg, "GOOD") == 0){
            lastReceived = get_absolute_time();
            setStatus(0, 50, 0);
        } else if (strcmp(msg, "STOP") == 0){
            stopped = true;
            gpio_put(RELAY_GPIO, true);
            setStatus(50, 0, 0);
            lastReceived = get_absolute_time();
        }
        sleep_ms(20);
    }
    return 0;
}

bool send(const char* message, int timeoutMS){
    absolute_time_t startTime = get_absolute_time();
    while (!safeToSend()){
        printf("Not safe to send yet\n");
        if (absolute_time_diff_us(startTime, get_absolute_time()) > timeoutMS * 1000){
            printf("Timed out while waiting for receiver\n");
            return false;
        }
        sleep_ms(50);
    }
    printf("Sending packet %s\n", message);
    LoRa.beginPacket();
    LoRa.print(message);
    LoRa.endPacket();
    LoRa.receive();
    return true;
}

bool safeToSend(){
    // uint8_t s = LoRa.readRegister(0x18);
    // bool signalDetected    = s & (1 << 0);
    // bool signalSynchronized = s & (1 << 1);
    // bool headerValid       = s & (1 << 3);

    // return !(signalDetected || signalSynchronized || headerValid);
    return true;
}

void read(){
    // LoRa.receive();
    int packetSize = LoRa.parsePacket();
    if (packetSize){
        printf("Received packet \n");
        uint8_t i = 0;
        while (LoRa.available()) {
            char c = (char)LoRa.read();
            msg[i] = c;
            i++;
            printf("%c", c);
        }
        printf("\n");
        msg[i] = '\0';
    } else {
        msg[0] = '\0';
    }
}

WS2812 pixel(STATUS_LED_PIN, 1, pio0, 0, WS2812::FORMAT_GRB);

void setStatus(int r, int g, int b, bool force){
    // if (!force && lowBattery()){
    //     printf("Color set: %d %d %d\n", std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b);
    //     // if (pixel.getPixelColor(0) == pixel.Color(std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b)) {
    //     //     return;
    //     // }
    //     pixel.fill(WS2812::RGB(std::clamp(r+50, 0, 255), std::clamp(g+50, 0, 255), b));
    //     pixel.show();
    // } else {
    printf("Color set: %d %d %d\n", r, g, b);
    // if (pixel.getPixelColor(0) == pixel.Color(r, g, b)) {
    //     return;
    // }
    pixel.fill(WS2812::RGB(r, g, b));
    pixel.show();
    // }
    
}
#endif

#endif