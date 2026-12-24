#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#define DP_BIT (1 << PD2)
#define DM_BIT (1 << PD3)
#define LED_BIT (1 << PB5)
#define USB_KEY 0x16EFu

static uint8_t sense_dp(void) {
    // Scarica capacità parassita per 2 us poi campiona in ingresso
    DDRD |= DP_BIT;
    PORTD &= ~DP_BIT;
    _delay_us(2);
    DDRD &= ~DP_BIT;
    _delay_us(5);
    return (PIND & DP_BIT) != 0;
}

static void send_key_packet(void) {
    DDRD |= (DP_BIT | DM_BIT);
    PORTD &= ~(DP_BIT | DM_BIT);
    _delay_us(4);
    for (int8_t bit = 15; bit >= 0; bit--) {
        uint8_t val = ((USB_KEY >> bit) & 1u) ? DM_BIT : 0u;
        PORTD = (PORTD & ~(DP_BIT | DM_BIT)) | val;
        _delay_us(8);
        PORTD |= DP_BIT;
        if (bit != 0) _delay_us(12);
        else _delay_us(10);
    }
    PORTD &= ~(DP_BIT | DM_BIT);
    DDRD &= ~(DP_BIT | DM_BIT);
}

static void run_calibration(void) {
    uint8_t lows = 0;
    for (uint16_t ms = 0; ms < 6000; ms++) {
        DDRD |= DP_BIT;
        PORTD &= ~DP_BIT;
        _delay_us(4);
        DDRD &= ~DP_BIT;
        for (uint8_t i = 0; i < 9; i++) {
            _delay_us(100);
            if ((PIND & DP_BIT) == 0) {
                lows++;
                if (lows >= 3 && ms >= 1000) {
                    DDRD &= ~(DP_BIT | DM_BIT);
                    return;
                }
            } else {
                lows = 0;
            }
        }
    }
}

int main(void) {
    DDRB |= LED_BIT;
    DDRD &= ~(DP_BIT | DM_BIT);
    PORTD &= ~(DP_BIT | DM_BIT);

    PORTB &= ~LED_BIT;
    while (1) {
        send_key_packet();
        _delay_us(140);
        if (sense_dp()) {
            _delay_us(40);
            if (sense_dp()) break;
        }
    }

    PORTB |= LED_BIT;
    run_calibration();

    while (1) {
        PORTB |= LED_BIT;
        _delay_ms(120);
        PORTB &= ~LED_BIT;
        _delay_ms(120);
    }
}
