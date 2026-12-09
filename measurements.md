White LED 100ohm resistor.  5 Volts constant.


Sleep delay.
Current = 18mA when off 21mA when on.
Power = 90mW - 105mW


FreeRTOS.
Current = 20mA when off 23mA when on.
Power = 100mW - 115mW


Always on because of infinite loop.
Current = 24mA constant
Power = 120mW


Interrupt toggling GPIO
.25Hz  18mA - 21mA  90mW - 105mW
1kHz   19.6mA       98mW
5kHz   19.6mA       98mW
100kHz 19.8mA       99mW
500kHz 20.4mA       102mW
1Mhz   21mA         105mW


Sleep Alarm
1.3mA - 5.5mA       6.5mW - 27.5mW


Turning Clock Off and On
5mA - 0.9mA         25mW - 4.5mW
Turning Back On
5.5mA               27.5mW

