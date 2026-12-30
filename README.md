# Starberry
<img width="2621" height="2000" alt="kart" src="https://github.com/user-attachments/assets/434b1db9-da56-4134-b868-b70bdc8c8a1c" />

### Competition
The kart was developed for the WIEEE Kart Competition organized by IEEE and WIE at Concordia University, which included several racing formats:

- Sprint race

- Qualifying race

- Mario Kart challenge

- Grand Prix

### Overview
Team Members = 5

Goal = Design, and build a RC robotic kart under competition constraints, including limited hardware components and battery power.

### System Architecture

The system consists of four main layers:

1. *User Interface:* A virtual joystick on a smartphone provides movement and steering commands.

2. *Wireless Communication:* Bluetooth Low Energy transmits commands to the ESP32.

3. *Control Logic:* The ESP32 processes joystick inputs and calculates the direction and speed of each motor.

4. *Motor Actuation:* The L298N motor driver receives control signals and drives the DC motors.

### Main Components
|Component | Purpose |
|---|---|
|ESP32 | Main microcontroller and Bluetooth communication |
|L298N motor driver | Controls motor speed and direction |
|2 DC motors | Rear-wheel propulsion |
|2 rear wheels | Vehicle movement|
| Front caster wheel | Support and maneuverability |
| AA batteries | Portable power supply |
| Jumper wires | Electrical connections |
| 3D Designed components | Structural support |

### Software and Technologies

- C++

- Arduino IDE

- RemoteXY (to design the control interface)

- Bluetooth Low Energy (BLE)

- Pulse Width Modulation (PWM)

### Control System

*Bluetooth Communication*

The RemoteXY library establishes a BLE connection between the ESP32 and a smartphone. The designed smartphone interface contains a virtual joystick that allows the user to control the kart wirelessly.

The joystick provides two input values:

Y-axis: Forward and reverse movement.

X-axis: Left and right steering.

*Differential Steering Logic*

The kart changes direction by independently adjusting the speed and direction of its two rear motors.

|Movement|Left Motor|Right Motor|
|--|--|--|
|Forward|Forward|Forward|
|Reverse|Reverse|Reverse|
|Left turn|Reduced speed|Increased speed|
|Right turn|Increased speed|Reduced speed|
|Stop|Off|Off|

This approach reduces mechanical complexity while allowing the kart to maneuver using only two motors.

*PWM Speed Control*

Pulse Width Modulation is used to regulate the speed of each motor by adjusting the duty cycle of its control signal.


### Technical Challenges and Solutions

1. Motor Driver Power Supply

Problem: The motor driver initially failed to power on when connected to the battery supply.

Solution: The battery supply, electrical connections and voltage regulator jumper configuration were investigated to identify the source of the issue.

2. Loose wiring

Problem: Some wires came loose while we tested the vehicle movements

Solution: Tape the wires to their corresponding connections to secure them.

3. Steering Accuracy

Problem: Initial steering behavior did not consistently correspond to the intended joystick direction.

Solution: The motor control logic and joystick mapping were adjusted to achieve the intended movement.

4. Steering Sensitivity

Problem: High steering sensitivity made precise vehicle control more difficult.

Solution: The steering sensitivity was adjusted to approximately 80% to improve maneuverability and reduce abrupt direction changes.

### Testing and Validation

The system was tested incrementally to isolate hardware and software issues before full integration.

Testing included:

- Battery and power supply verification.

- Individual DC motor operation.

- Motor direction control.

- Bluetooth connection establishment.

- Joystick input mapping.

- Forward and reverse movement.

- Differential steering.

- Integrated vehicle operation.

This iterative testing approach helped identify issues and improve the functionality of the kart.

### Hardware Connections
<img width="656" height="662" alt="IMG_9324" src="https://github.com/user-attachments/assets/9fcd8772-a080-4e19-800a-4844cf716a3f" />
<img width="1859" height="1664" alt="image" src="https://github.com/user-attachments/assets/894f6707-d217-4017-b501-e22bbb336d46" />


This project provided hands-on experience in designing, integrating, testing and troubleshooting a functional embedded robotic system.

From initial design to final built, view how our project came together:

*Website:* https://starberry-web.vercel.app/#project-notebook 
