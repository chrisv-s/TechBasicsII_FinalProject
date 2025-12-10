## Interactive Dancer – Final Project for TechBasicsII Class

This project is a small interactive puppet controlled by two servo motors and two ultrasonic distance sensors. Each hand movement influences one side of the puppet: the closer your hand is to a sensor, the more that servo pulls its string. A tap-tempo button lets the user set a rhythm manually — the system measures the tapped tempo and flashes three LEDs in time with the beat. The puppet’s movements can then bounce or sync to this rhythm, giving the whole interaction a playful, dance-like feeling.

## Demo Video
Here is a short demonstration of the project (the song used is Found Out - Caribou)

![Project Setup](media/PROJECT_SETUP_FRONT.jpeg)

https://youtu.be/ptptVqAk52k


### Hardware

- Arduino Uno
- 2× Ultrasonic Sensors (HC-SR04)
- 2× Servo Motors
- External 5V power supply for servos 
- Jumper wires, breadboard, strings

### Libraries

- Arduino Rhythm Keeper
  - [Tap library](https://github.com/d2kagw/arduino-tap-library)
  - [ Rhythm Library](https://github.com/d2kagw/arduino-rhythm-library)

- Standard Arduino Servo library

These libraries handle the tap-tempo rhythm detection and LED flashing, making it easy to sync servo “bounces” to the user-set beat.

### How it Works

- Each ultrasonic sensor controls one servo. 
- Distance is mapped to a servo angle (closer hand → stronger pull). 
- Left and right sides move in opposite directions to create balance. 
- Smoothing and speed limiting were added so movements feel more controllable. 
- A small bounce effect can trigger rhythmic “twitches” on command.

#### For more details check out my documentation!

