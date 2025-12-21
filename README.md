Arduino IDE: ESP32 Setup: (you can skip this if you can already upload code to your ESP32 inside the Arduino IDE)
Watch this 3min Video: https://youtu.be/ikBlhX-erSw?si=c95p9J_7GH4EHxvB

Open the folder in this repository with the 4 files, one file has the same name as the folder, this is the "main" file. 

How to use it: 
Get familiar with the code, its easy to read and speaks for itself.

Install necessary libraries in your IDE of choice (I used ArduinoIDE)

Upload Code to your ESP32

Wire up your ESP32 according to the PIN mapping inside the code.

It should just work. ~(^^)~

How the code works:

(must have) DavidAutoTFT.ino (Main File) and KITT.ino will be used together inside your car dashboard ESP32.

(optionally) sketch_RX will be used on the receiving end, like your Garage door, Rokets or Flares that you want to operate remotely from inside your car.
The code is well structured, and easy to modify. 

Technical stuff:

RX receives either:
0,0 = Hello, are you there?
Der Empfänger erhält eine Nachricht, bei der weder buttonA noch buttonC gedrückt ist. Er antwortet mit "Bereit, David!" und lässt beide LEDs (A und B) kurz blinken, um die Bereitschaft zu signalisieren.

1,0 = Do thing 1
Der Empfänger erhält eine Nachricht mit buttonA als true und buttonC als false. Er antwortet mit "Rakete unterwegs!", schaltet die A_LED kurz an und bewegt einen angeschlossenen Servo auf 180 Grad.

0,1 = Do thing 2
Der Empfänger erhält eine Nachricht mit buttonA als false und buttonC als true. Er antwortet mit "Flares benutzt!", schaltet die B_LED kurz an und bewegt den Servo auf 0 Grad.

Das mit dem Servo kann natürlich ausgetauscht werden durch z.B. Relais oder Mosfets, die Servos lagen gerade zufällig auf dem Schreibtisch.

