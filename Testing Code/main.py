from machine import Pin, UART
from time import sleep
import plasma

NUM_LEDS = 84
LED_PIN  = 15

strip = plasma.WS2812(NUM_LEDS, 0, 0, LED_PIN)
strip.start()

num_leds = NUM_LEDS
halfway = int(num_leds / 2)

off          = (0, 0, 0)
red          = (255, 0, 0)
orange       = (255, 100, 6)
yellow       = (255, 255, 0)
yelreen      = (255, 215, 0)
green        = (0, 255, 0)
light_green  = (155, 203, 60)
sea_foam     = (15, 255, 80)
teal         = (0, 139, 139)
blue         = (0, 0, 255)
light_blue   = (0, 83, 219)
purple       = (100, 0, 127)
light_purple = (159, 43, 104)
fuchsia      = (255, 0, 255)
pink         = (226, 50, 96)
neon_pink    = (220, 20, 60)
peach        = (250, 95, 85)
char_pink    = (214, 2, 112)
white        = (255, 255, 255)
steel_gray   = (113, 121, 126)


class Animator:
    def __init__(self, strip):
        self.strip = strip
        self.current_frame_idx = 0
        self.frames = []
        self.sleep_duration = 1.0

    def set_animation(self, frames, sleep_duration):
        if self.frames != frames:
            self.current_frame_idx = 0
            self.frames = frames
        self.sleep_duration = sleep_duration

    def get_current_frame(self):
        return self.frames[self.current_frame_idx]

    def advance(self):
        if len(self.frames) > 0:
            for idx, led in enumerate(self.get_current_frame()):
                self.strip.set_rgb(idx, led[0], led[1], led[2])

            if len(self.frames) > 1:
                self.current_frame_idx += 1
                if self.current_frame_idx >= len(self.frames):
                    self.current_frame_idx = 0


def interpolate(start_color, end_color, steps):
    result = [white] * steps
    result[0] = start_color
    result[-1] = end_color
    red_slope   = (end_color[0] - start_color[0]) / steps
    green_slope = (end_color[1] - start_color[1]) / steps
    blue_slope  = (end_color[2] - start_color[2]) / steps
    for indx in range(steps - 2):
        result_indx = indx + 1
        result[result_indx] = (
            int(red_slope   * result_indx + start_color[0]),
            int(green_slope * result_indx + start_color[1]),
            int(blue_slope  * result_indx + start_color[2])
        )
    return result

def all_color(color):
    return [[color] * num_leds]

def all_off():
    return all_color(off)

def dueling_serpents():
    result = []
    for i in range(0, halfway + 1):
        frame = [off] * num_leds
        for j in range(0, i):
            frame[j] = blue
            frame[-1 - j] = red
        result.append(frame)
    mid_state = result[-1]
    for i in range(halfway, -1, -1):
        frame = mid_state.copy()
        for j in range(halfway, i - 1, -1):
            frame[-1 - j] = blue
            frame[j] = red
        result.append(frame)
    return result

def teal_orange_purple():
    result = []
    frame = [off] * num_leds
    frame[0] = teal
    frame[halfway] = orange
    frame[-1] = purple
    first_half  = interpolate(frame[0], frame[halfway], halfway)
    second_half = interpolate(frame[halfway], frame[-1], halfway)
    for idx, led_color in enumerate(first_half):
        frame[idx] = led_color
    for idx, led_color in enumerate(second_half):
        frame[idx + halfway] = led_color
    result.append(frame)
    cur_frame = frame.copy()
    for _ in range(num_leds - 1):
        cur_frame.insert(0, cur_frame.pop(-1))
        result.append(cur_frame)
        cur_frame = cur_frame.copy()
    return result

def rainbow_gradient_long_run():
    result = []
    frame = [off] * num_leds
    frame[0] = green
    frame[halfway] = red
    frame[-1] = teal
    first_half  = interpolate(frame[0], frame[halfway], halfway)
    second_half = interpolate(frame[halfway], frame[-1], halfway)
    for idx, led_color in enumerate(first_half):
        frame[idx] = led_color
    for idx, led_color in enumerate(second_half):
        frame[idx + halfway] = led_color
    result.append(frame)
    cur_frame = frame.copy()
    for _ in range(num_leds - 1):
        cur_frame.insert(0, cur_frame.pop(-1))
        result.append(cur_frame)
        cur_frame = cur_frame.copy()
    return result

def orange_purple_gradient_long():
    return [interpolate(orange, purple, num_leds)]

def breathe_orange_purple():
    result = []
    almost_off_orange = (int(orange[0]/20), int(orange[1]/20), int(orange[2]/20))
    almost_off_purple = (int(purple[0]/20), int(purple[1]/20), int(purple[2]/20))
    breathe_orange = interpolate(almost_off_orange, orange, 15)
    breathe_purple = interpolate(almost_off_purple, purple, 15)
    for my_color in breathe_orange:
        result.append([my_color] * num_leds)
    breathe_orange.reverse()
    for my_color in breathe_orange:
        result.append([my_color] * num_leds)
    for my_color in breathe_purple:
        result.append([my_color] * num_leds)
    breathe_purple.reverse()
    for my_color in breathe_purple:
        result.append([my_color] * num_leds)
    return result

def tada():
    result = []
    my_colors = [
        red, sea_foam, blue, orange, purple, yelreen, teal,
        green, pink, fuchsia, yellow, white, light_blue,
        neon_pink, light_purple, orange, steel_gray, red, sea_foam
    ]
    first_explosion  = my_colors.copy()
    second_explosion = my_colors.copy()
    second_explosion.reverse()
    for i in range(0, halfway):
        frame = [off] * num_leds
        for j in range(0, i):
            frame[j] = purple
            frame[-1 - j] = orange
        result.append(frame)
    explosion = first_explosion + second_explosion
    for _ in range(5):
        result.append(explosion[0:num_leds])
        result.append([off] * num_leds)
    first_explosion = my_colors.copy()
    first_explosion.reverse()
    second_explosion = my_colors.copy()
    explosion = first_explosion + second_explosion
    for _ in range(5):
        result.append(explosion[0:num_leds])
        result.append([off] * num_leds)
    return result


patterns = {
    b"0": (orange_purple_gradient_long, 0.10), #Default
    b"1": (dueling_serpents,            0.10), #Auto
    b"2": (teal_orange_purple,          0.02), #Hub Active
    b"3": (breathe_orange_purple,       0.01), #Hub INactive
    b"4": (rainbow_gradient_long_run,   0.02), #End Game
    b"5": (tada,                        0.10), #Climb
}

uart = UART(1, 9600, tx=Pin(10), rx=Pin(9), timeout=1)
animator = Animator(strip)
robot_key = b"0"

try:
    while True:
        read_key = uart.read(1)
        if read_key is not None and read_key in patterns:
            robot_key = read_key
        if robot_key in patterns:
            frames_function, sleep_duration = patterns[robot_key]
            animator.set_animation(frames_function(), sleep_duration)
            animator.advance()
            sleep(sleep_duration)
finally:
    for i in range(num_leds):
        strip.set_rgb(i, 0, 0, 0)
