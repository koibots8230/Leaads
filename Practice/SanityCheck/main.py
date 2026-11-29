import plasma

NUM = 10
FPS = 60

led_strip = plasma.WS2812(NUM, color_order=plasma.COLOR_ORDER_RGB)

led_strip.start(FPS)
led_strip.set_rgb(0, 255, 0, 255)
