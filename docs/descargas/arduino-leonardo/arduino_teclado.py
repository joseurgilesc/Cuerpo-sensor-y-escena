"""UNO R3 / Nano clasico. Uso: python arduino_teclado.py COM3"""
import sys
import time
import serial
from pynput.keyboard import Controller, Key

if len(sys.argv) != 2:
    raise SystemExit("Uso: python arduino_teclado.py PUERTO")
teclado = Controller()
teclas = [Key.right, Key.left, Key.up, Key.down, Key.space]
anteriores = [0] * 5
with serial.Serial(sys.argv[1], 115200, timeout=0.3) as arduino:
    time.sleep(2)
    arduino.reset_input_buffer()
    try:
        while True:
            datos = arduino.readline().decode("ascii", errors="ignore").strip().split(",")
            if len(datos) != 5 or any(d not in ("0", "1") for d in datos):
                estados = [0] * 5
            else:
                estados = [int(d) for d in datos]
            for i, estado in enumerate(estados):
                if estado != anteriores[i]:
                    if estado:
                        teclado.press(teclas[i])
                    else:
                        teclado.release(teclas[i])
                    anteriores[i] = estado
    except KeyboardInterrupt:
        pass
    finally:
        for tecla in teclas:
            teclado.release(tecla)
