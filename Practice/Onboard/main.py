from machine import Pin, PWM
from time import sleep

led_r = PWM(Pin(16))
led_g = PWM(Pin(17))
led_b = PWM(Pin(18))

for led in (led_r, led_g, led_b):
    led.freq(1000)

def set_onboard_rgb(r, g, b):
    led_r.duty_u16(65535 - int(r * 257))
    led_g.duty_u16(65535 - int(g * 257))
    led_b.duty_u16(65535 - int(b * 257))

try:
    while True:
        set_onboard_rgb(255, 0, 0)  # Red
        sleep(0.5)
        set_onboard_rgb(0, 255, 0)  # Green
        sleep(0.5)
        set_onboard_rgb(0, 0, 255)  # Blue
        sleep(0.5)

finally:
    set_onboard_rgb(0, 0, 0)        # Turn off when stopped

