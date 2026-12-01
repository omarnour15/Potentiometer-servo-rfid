# Potentiometer-servo-rfid
A servo controlled by a potentiometer, it only works if the rfid scanner detects an authorized card/tag 

The circuit is found in the following figure:
<img width="620" height="829" alt="image" src="https://github.com/user-attachments/assets/6a5cfc66-308d-4d92-b54e-17991c16906d" />
I didn't have 2k Ohm resistors, so I had to work around it by either placing two 1k Ohm resistors in series, or placing five 10k Ohm resistors in parallel.
Since I took the circuit from [arduinogetstarted.com](https://arduinogetstarted.com/tutorials/arduino-rfid-nfc):
<img width="1266" height="609" alt="image" src="https://github.com/user-attachments/assets/61dec172-b805-4af2-a67c-ed3ce03daa66" />

The code was relatively simple, conjoining everything together was the entertaining part, as well as the circuit. Though, I would say make sure that you have your power pin on the 3.3V Arduino and NOT the reset pin. That alone took me an hour and a half to figure out.
