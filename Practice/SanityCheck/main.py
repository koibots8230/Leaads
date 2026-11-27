from machine import Pin
import neopixel

np = neopixel.NeoPixel(Pin(15), 84)
np.fill((50, 0, 0))
np.write()
