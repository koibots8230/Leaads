from machine import Pin
from neopixel import NeoPixel

num_leds = 18

pin = Pin(29, Pin.OUT)   
np = NeoPixel(pin, num_leds)   


try:
    while True:
        for i in range(num_leds):
            np[i] = (255, 0, 0)
            print(i)

        np.write()
    
finally:
    for i in range(num_leds):
        np[i] = (0, 0, 0)
        
    np.write()
