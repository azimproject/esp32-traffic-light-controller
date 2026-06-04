# ESP32 Smart Traffic Light Controller

A logic-based traffic light control system simulated using Wokwi.

## Description
This project simulates a two-direction smart traffic light system with 
a pedestrian crossing feature. When the pedestrian button is pressed, 
both traffic lights go red to allow safe crossing, then resume normal 
operation automatically.

## Features
- Two-direction traffic light cycling (Green → Yellow → Red)
- Pedestrian crossing request via push button
- Debounce logic to prevent false button triggers
- Serial monitor logging for each phase change
- Safe phase completion before pedestrian crossing activates

## Components
- ESP32
- 6x LEDs (2x Red, 2x Yellow, 2x Green)
- 6x 220 ohm resistors
- 1x Push button

## How It Works
1. Direction 1 goes GREEN for 5 seconds while Direction 2 is RED
2. Direction 1 transitions to YELLOW for 2 seconds
3. If pedestrian button was pressed, both directions go RED for 4 seconds
4. Direction 2 goes GREEN for 5 seconds while Direction 1 is RED
5. Cycle repeats

## Simulation
Run the live simulation here: [Open in Wokwi](https://wokwi.com/projects/465890022818583553)

## Tools Used
- Arduino IDE / Wokwi simulator
- Embedded C
- ESP32 microcontroller
