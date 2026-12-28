# Questions for my lead

1. Which rulebook and version does our team follow?
2. The rules need the brakes engaged before AS Ready. Where does that signal come from?
3. If GO is already held down when the 5 s ends, should the car drive, or must GO be pressed again?
4. If a sensor stops sending messages, should we go to AS Emergency? After how long?
5. How do we know the car is at standstill? Wheel speed below some value, for how long?

## My assumptions

- I'm using Formula Student Rules 2027, version 1.1.
- I made up the CAN bit order myself, so it may not match the real car.
- If GO is already held when the 5 s ends, my code starts driving right away.
- A pressed RES or an EBS fault beats every other rule in AS Ready, AS Driving and AS Finished.
- The state machine runs every 10 ms.
