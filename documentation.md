## INTERACTIVE DANCER — Project Documentation

![Project Setup](media/PROJECT_SETUP_FRONT.jpeg)


Inspiration: [NINJA BAMBOO FIGHTER](https://www.youtube.com/watch?v=H7APsGrF-tU&feature=youtu.be) — a small string puppet controlled by two servo motors hidden inside a dark enclosure.

Each side of the puppet is controlled by its own ultrasonic distance sensor.
The closer the user’s hand is to a sensor, the more the corresponding servo pulls the string.

The user can also tap a tempo on a button. The system measures the tempo and uses it to flash three LEDs in rhythm. On each beat — or on multiples of it — the puppet gets a little “bounce,” keeping the movement from looking too static.

The goal was to combine intuitive hand interaction with rhythmic motion, creating a physical interface that feels alive. Inspiration came from Soul Link ([Arduino marionette with Leap Motion](https://youtu.be/9w6MXjZY1cA)), the random toys of Maywa Denki, and my own interest in audiovisual reactivity.

### Initial Research / Experiments

- mapping distance values from the ultrasonic sensors to servo angles 
- experimenting with the Arduino Rhythm Keeper 
- testing beat multipliers to make the movement feel more dynamic 
- experimenting with adding rhythmic “bounce” to servo motion 
- learning how much mechanical freedom a two-string puppet actually has 
- checking how power distribution affects the servos 
- testing different angle limits manually (because the servos give no feedback)

### Components

- Arduino Uno 
- 2× ultrasonic distance sensors 
- 2× servo motors 
- external 6V power supplies for servos 
- red and blue LED for beat indication 
- 1× button for tap-tempo input 
- breadboards and jumper wires

### The Original Idea

It started as something very simple: I wanted to move a string puppet using Arduino. Because my mother teaches performing arts, I grew up with puppets around, so the idea felt personal. The “ninja bamboo fighters” are very lightweight and only require two strings to control, which makes them perfect candidates for a first mechanical project.
At first I imagined making something that reacts to music — almost like a tiny raver inside a box. Since I was experimenting with audiovisual work in TouchDesigner at the time, I thought about linking the puppet to real beat detection. One idea was to use photoresistors to detect flashing light and turn that into motion. But that drifted too far into software, and I wanted to stay on the hardware side.

Then I discovered the Arduino Rhythm Keeper project. This changed the direction of the whole project. Instead of analyzing external sound, the user sets the tempo by tapping a button. The LED feedback and the immediacy of tapping your own beat made the interaction much more personal and hands-on.

![BEAT_DETECTION_SETUP](media/BEAT_DETECTION_SETUP.jpg)
(Rhythm Tap: The red LED signals that the system is "listening" and the green LED reacts to the press of the button. Once the button has been pressed 10 times the red LED will begin flashing to the beat)

![project draft](media/COMMENTED_SETUP.jpg)

#### Rethinking Interaction

With the tap-tempo sorted out, I still wanted something based on gesture. That’s when the ultrasonic sensors came in. They’re cheap, easy to use, and let the puppet “sense” proximity. Hooking each servo to its own sensor made the puppet feel reactive — the user can “grab” the motion in mid-air.

So the final control logic became:

distance = how far the arm moves

tempo = when the little bounce happens

This combination gave the puppet a slightly unpredictable, character-like behavior.

#### Mechanical Challenges

This was honestly the most time-consuming and frustrating part.

1. Non-feedback servos

The servos I used do not give any position feedback, so I never knew:

how far they had really moved,

whether they were struggling,

or whether the strings were even responding.

This meant everything had to be calibrated by hand. I spent a lot of time testing tiny increments, rewinding strings, and guessing angles. Every change in tension changed the whole behavior.

2. The legs didn’t work at all

My first idea was to control the puppet’s legs.
This looked great in theory.
In practice, the servos couldn’t pull them — too much weight, too much friction. I spent too long trying small mechanical hacks before admitting defeat. Eventually I moved the strings to the arms. This was a detour that cost time, but it made the puppet actually move.

3. String tension

If the strings were too tight, the servos stalled.
If too loose, nothing happened.
Getting this right was weirdly sensitive and required constant re-adjustment.

4. The final movement looks less spectacular

Mechanically, I reached a point where improving the puppet further felt like diminishing returns. I didn’t want to rebuild the whole armature.
So yes — the final movement is not wild or dramatic.
But you can still see the potential, and the interaction principles work.

#### Coding Challenges

I hit several annoying problems that turned out to be more complicated than expected.

1. Ultrasonic noise broke the bounce

When the sensors didn’t detect anything, they output absurd values (300–600 cm or 0). These values polluted the mapping to servo angles. As a result, the rhythmic bounce sometimes didn’t show at all, or canceled itself out.

Fix:

- clamp the max distance 
- ignore invalid readings 
- smooth sudden jumps 
- only apply the bounce after validation

It took a while to realize that the bounce wasn’t “broken” — it was just being overridden by garbage sensor data.

2. Jumpy movement

- Ultrasonic sensors update extremely fast. Without smoothing, the servos jittered or snapped between angles. I added:
- constrained movement 
- reduced update rate 
- a slightly extended distance range for more control 
- slower servo transitions

This made the puppet’s motion calmer and gave the user more control with their hand.

3. Reversed mapping

The left and right servos physically pull in opposite directions. This required inverted mapping ranges:

- left: 0° = weak pull → 80° = strong pull 
- right: 0° = strong pull → 80° = weak pull

This was another trial-and-error discovery.

### Summary / Reflection

This project looks simple from the outside — two servos, two sensors, some LEDs — but it turned into a complex exploration of physical computing. The main difficulties weren’t in writing code or wiring components, but in dealing with the unpredictable and sometimes stubborn nature of real mechanical systems.

The final puppet doesn’t move as dramatically as I first imagined, mostly due to mechanical limitations I didn’t want to spend even more time rebuilding. But the interaction works, the puppet reacts to the user in real time, and the rhythm-based bounce gives it personality. You can clearly see what the system could become with stronger servos or a better puppet design.