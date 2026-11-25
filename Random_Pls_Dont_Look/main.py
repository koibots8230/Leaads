import machine
import neopixel
import time

machine.freq(150_000_000)

np = neopixel.NeoPixel(machine.Pin(16), 1)

while(True):
    print("Color")
    np[0] = (0, 40, 0)
    np.write()
    time.sleep(0.5)
    
    print("Dark")
    np[0] = (0, 0, 0)
    np.write()
    time.sleep(.5)