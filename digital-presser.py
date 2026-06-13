import serial
import time
from pynput.keyboard import Controller, Key

keyboard = Controller()
ser = serial.Serial('/dev/cu.usbmodem1101', 9600)
ser.timeout = 0.15  # don't block forever on readline

holding = False

while True:
    line = ser.readline().decode().strip()
    if line == 'PRESS':
        keyboard.press(Key.space)
        holding = True
        last_signal = time.time()
    elif holding and (time.time() - last_signal > 0.05):
        keyboard.release(Key.space)
        holding = False