# 1. TITLE

**CAN-Bus Enabled Smart Firefighting Robot with an Industrial Fire Accident Prevention System and Real-Time Dashboard Monitoring**

# 2. PROJECT OVERVIEW

## 2.1 Brief Introduction

Fire accidents in industries such as chemical plants, textile mills, warehouses and manufacturing units can cause serious damage to human life, equipment and materials.

Traditional fire detection systems mainly provide alarms when fire is detected. However, they do not automatically identify the exact direction of the fire or take immediate action to extinguish it.

To overcome these limitations, this project proposes a smart firefighting robot using CAN (Controller Area Network) communication.

The system consists of two Electronic Control Units (ECUs). The first ECU detects the fire using an IR flame sensor and controls a servo motor to identify the direction of the flame. The second ECU controls a water pump through a relay and provides real-time information through an LCD display, LEDs and a buzzer.

Both ECUs communicate through the CAN bus, allowing reliable data exchange between the detection and extinguishing units.

## 2.2 Purpose of the Project

The main purpose of this project is to develop an automatic firefighting system that can detect fire, identify its direction, aim the water nozzle and extinguish the fire without requiring immediate human intervention.

The project also aims to:
- Reduce the risk to human life during fire accidents.
- Detect fire at an early stage.
- Provide automatic fire detection and extinguishing.
- Reduce unnecessary water usage through targeted spraying.
- Provide real-time monitoring through a dashboard.
- Demonstrate CAN communication between two ECUs.

## 2.3 Problem Statement

Existing fire detection systems mainly depend on alarms and manual firefighting methods.

The major problems are:

1. Manual firefighting exposes people to dangerous situations.
2. Conventional fire alarms only provide warnings and do not automatically extinguish fires.
3. Fixed sprinkler systems distribute water over a large area, potentially damaging equipment and materials.
4. Delayed fire detection allows flames to spread quickly.
5. Long analog signal connections in industrial environments can be affected by electrical noise.

Therefore, an automatic, reliable and targeted firefighting system is required.

# 3. PROPOSED SYSTEM

## 3.1 Existing System

In conventional industrial fire safety systems, smoke detectors and flame sensors identify fire and activate an alarm.

Fire extinguishing is generally performed using manual methods or fixed sprinkler systems.

**Disadvantages:**
- Requires human intervention.
- Delayed firefighting response.
- Cannot automatically identify the direction of fire.
- Fixed sprinklers may waste water.
- Does not provide intelligent targeted extinguishing.

## 3.2 Proposed Solution

The proposed system uses two ECUs connected through a CAN communication network.

**ECU 1 – Fire Detection and Aiming Unit**

- Uses an IR flame sensor to detect fire.
- Controls a servo motor to scan the surrounding area.
- Identifies the direction of the flame.
- Positions the nozzle towards the detected fire.
- Sends fire information to ECU 2 through CAN communication.

**ECU 2 – Fire Extinguishing and Monitoring Unit**

- Receives fire information from ECU 1.
- Controls a water pump through a relay.
- Displays fire status and servo angle on an LCD.
- Activates LEDs and a buzzer to indicate warning and fire conditions.
- Sends pump status back to ECU 1.

## 3.3 System Architecture

The system consists of three major layers:

1. **Detection and Aiming Layer:** IR flame sensor and servo motor connected to ECU 1.
2. **Communication Layer:** CAN bus connecting both ECUs through CAN-H and CAN-L.
3. **Action and Monitoring Layer:** Relay, water pump, LCD, LEDs and buzzer connected to ECU 2.

The two ECUs exchange information through CAN messages.

# 4. KEY FEATURES

## 4.1 Main Functionality

- Automatic fire detection using an IR flame sensor.
- Servo motor scanning from 0° to 180°.
- Automatic identification of fire direction.
- Automatic nozzle aiming.
- Water pump control using a relay.
- Communication between two ECUs using CAN protocol.
- Real-time status monitoring.

## 4.2 Special Features

**Three-Level Fire Detection**

- Level 0 – SAFE: No fire detected.
- Level 1 – WARNING: Weak flame detected.
- Level 2 – FIRE CONFIRMED: Strong flame detected or confirmed through consecutive scans.

**Automatic Fire Extinguishing**

The water pump is activated automatically when fire is confirmed.

**Fail-Safe Operation**

If CAN communication is lost, the system switches the pump OFF and indicates the communication failure.

**Dry-Run Protection**

The pump is prevented from operating when the water tank level is low, if the optional float switch is implemented.

## 4.3 Automation and Monitoring Capabilities

The system automatically scans for fire, identifies its direction, aims the nozzle and activates the water pump.

The LCD dashboard displays:
- Fire detection status.
- Flame intensity.
- Flame direction.
- Water pump status.
- Water tank status.
- CAN communication status.

The LEDs and buzzer provide visual and audio alerts.

# 5. HARDWARE REQUIREMENTS

## 5.1 List of Hardware Components

| S.No | Component | Quantity |
|---|---|---:|
| 1 | CAN-capable microcontroller | 2 |
| 2 | MCP2515 CAN module | 2 |
| 3 | IR flame sensor | 1 |
| 4 | Servo motor (SG90/MG90S) | 1 |
| 5 | 5V relay module | 1 |
| 6 | Submersible water pump | 1 |
| 7 | Water tank, tube and nozzle | 1 set |
| 8 | 16×2 LCD / OLED | 1 |
| 9 | Buzzer and LEDs | 1 set |
| 10 | Float switch | 1 optional |
| 11 | Power supply | 1 |
| 12 | Connecting wires and PCB | As required |

## 5.2 Description of Each Component

**1. Microcontroller**

The microcontroller acts as the main processing unit of each ECU. It receives sensor information, processes the data and controls the connected hardware.

**2. MCP2515 CAN Module**

MCP2515 is a standalone CAN controller. It manages CAN message transmission and reception and communicates with the microcontroller through SPI.

**3. IR Flame Sensor**

The IR flame sensor detects infrared radiation produced by flames. It provides analog and digital outputs to identify flame intensity and detection status.

**4. Servo Motor**

The servo motor rotates the flame sensor and water nozzle. It scans the area and positions the nozzle towards the detected flame.

**5. Relay Module**

The relay acts as an electrically controlled switch. It allows the microcontroller to control the water pump safely.

**6. Submersible Water Pump**

The water pump draws water from the tank and delivers it through the nozzle to extinguish the detected fire.

**7. LCD Display**

The LCD displays important information such as fire status, flame angle and pump condition.

**8. Buzzer and LEDs**

These components provide alerts based on the fire detection level.

**9. Float Switch**

The float switch detects the water level in the tank and helps prevent the pump from running without sufficient water.

# 6. SOFTWARE REQUIREMENTS

## 6.1 Software Tools Used

1. Arduino IDE / STM32CubeIDE – Embedded programming.
2. Proteus / Tinkercad – Circuit simulation.
3. Serial Monitor – Debugging and monitoring.
4. CAN Analyzer – CAN message monitoring.
5. KiCad / Fritzing – Circuit diagram preparation.

## 6.2 Programming Languages and Libraries

**Programming languages:**
- Embedded C
- C/C++

**Libraries:**
- MCP_CAN or MCP2515 library.
- Servo library.
- LiquidCrystal_I2C library.
- SPI library.

These software tools and libraries are used to interface the sensors, control the hardware and establish CAN communication.

# 7. CIRCUIT DIAGRAM AND PIN CONFIGURATION

## 7.1 Overall Circuit Diagram

The overall circuit consists of two microcontroller-based ECUs connected through a CAN bus.

ECU 1 is connected to the flame sensor and servo motor.

ECU 2 is connected to the relay, water pump, LCD display, LEDs and buzzer.

Both CAN modules are interconnected using CAN-H and CAN-L communication lines. A 120-ohm termination resistor is connected at each end of the CAN bus.

## 7.2 ECU 1 – Pin Configuration

| Component | Microcontroller Pin |
|---|---|
| Flame sensor analog output | A0 |
| Flame sensor digital output | D4 |
| Servo signal | D3 |
| MCP2515 CS | D10 |
| MCP2515 MOSI | D11 |
| MCP2515 MISO | D12 |
| MCP2515 SCK | D13 |
| MCP2515 INT | D2 |

## 7.3 ECU 2 – Pin Configuration

| Component | Microcontroller Pin |
|---|---|
| Relay input | D4 |
| Buzzer | D6 |
| Green LED | D7 |
| Yellow LED | D8 |
| Red LED | D9 |
| Float switch | D5 |
| LCD | I2C SDA and SCL |
| MCP2515 CS | D10 |
| MCP2515 MOSI | D11 |
| MCP2515 MISO | D12 |
| MCP2515 SCK | D13 |
| MCP2515 INT | D2 |

## 7.4 CAN Bus Connections

The CAN communication module of ECU 1 is connected to the CAN communication module of ECU 2.

- CAN-H is connected to CAN-H.
- CAN-L is connected to CAN-L.
- Both ECUs share a common ground.
- 120-ohm termination resistors are connected at both ends.

# 8. WORKING PRINCIPLE

## 8.1 Fire Detection

When the system is powered ON, the IR flame sensor starts detecting infrared radiation.

The sensor continuously monitors the surrounding area and provides readings to ECU 1.

The microcontroller processes the sensor readings and determines whether the system is in a safe, warning or fire-confirmed condition.

## 8.2 Servo Motor Scanning and Aiming

The servo motor scans the surrounding area from 0° to 180° in 5-degree steps.

At each position, the flame sensor measures the intensity of the flame.

The microcontroller records the maximum intensity and its corresponding angle.

When fire is detected, the servo motor moves back to the angle where the maximum flame intensity was recorded.

This positions the nozzle towards the fire.

## 8.3 CAN Communication Between Two ECUs

After detecting the flame, ECU 1 sends the fire information to ECU 2 through the CAN bus.

The transmitted information includes:
- Fire detection level.
- Servo angle.
- Flame intensity.
- Alive counter.

ECU 2 receives this information and decides whether the water pump should be activated.

ECU 2 also sends pump status information back to ECU 1.

## 8.4 Relay and Water Pump Operation

When ECU 2 receives a confirmed fire detection message, it activates the relay.

The relay switches ON the submersible water pump.

The pump draws water from the tank and sprays it through the nozzle towards the fire.

When the flame disappears, the pump continues running for an additional 3 seconds and then switches OFF.

## 8.5 Real-Time Dashboard Monitoring

The dashboard continuously displays the operating condition of the system.

- Green LED indicates SAFE condition.
- Yellow LED indicates WARNING condition.
- Red LED indicates FIRE DETECTED condition.
- Buzzer provides audio alerts.
- LCD displays flame angle, fire level and pump status.

# 9. COMMUNICATION PROTOCOL

## 9.1 CAN Protocol Overview

CAN stands for Controller Area Network.

It is a serial communication protocol used to exchange information between multiple electronic control units.

CAN communication is widely used in automobiles and industrial applications.

The main advantages are:
- Reliable communication.
- Noise immunity.
- Message prioritisation.
- Error detection.
- Multi-node communication.

In this project, CAN communication is used to exchange information between the fire detection ECU and the fire extinguishing ECU.

## 9.2 CAN Block Diagram

The CAN communication architecture contains:

ECU 1 → CAN Controller → CAN Transceiver → CAN Bus → CAN Transceiver → CAN Controller → ECU 2.

The CAN controller manages message frames, while the CAN transceiver converts the controller signals into differential CAN-H and CAN-L signals.

## 9.3 CAN Message Frame Structure

The project uses CAN 2.0A with an 11-bit identifier and a baud rate of 500 kbps.

| CAN ID | Message | Direction |
|---|---|---|
| 0x100 | FIRE_STATUS | ECU 1 → ECU 2 |
| 0x200 | PUMP_STATUS | ECU 2 → ECU 1 |
| 0x7FF | EMERGENCY_STOP | Either ECU |

**FIRE_STATUS:** Contains fire level, servo angle, flame intensity and alive counter.

**PUMP_STATUS:** Contains pump state, tank-low flag and alive counter.

**EMERGENCY_STOP:** Used to request the pump to turn OFF and the servo to move to its home position.

## 9.4 Communication Between ECU 1 and ECU 2

1. ECU 1 detects fire using the flame sensor.
2. ECU 1 identifies the direction of the fire.
3. ECU 1 sends FIRE_STATUS through CAN.
4. ECU 2 receives and processes the message.
5. ECU 2 activates the relay when fire is confirmed and the tank is not low.
6. ECU 2 updates the dashboard.
7. ECU 2 sends PUMP_STATUS back to ECU 1.

# 10. SYSTEM IMPLEMENTATION

## 10.1 Hardware Implementation

The hardware is divided into two separate ECU units.

The first ECU contains the flame sensor, servo motor and CAN communication module.

The second ECU contains the CAN communication module, relay, water pump, LCD display, buzzer and LEDs.

All components are connected according to the circuit and pin configuration.

## 10.2 Software Implementation

The embedded program is developed to perform sensor reading, servo motor control, CAN communication and pump operation.

The ECU 1 program performs:
- Flame sensor reading.
- Servo scanning.
- Fire direction identification.
- CAN message transmission.

The ECU 2 program performs:
- CAN message reception.
- Fire-level processing.
- Relay and pump control.
- LCD and alert indication.
- Pump status transmission.

## 10.3 Integration of Both ECUs

After completing the individual ECU programming, both units are connected through the CAN bus.

The communication between the ECUs is tested by transmitting fire detection information and receiving pump status information.

The complete system is tested to verify automatic detection, aiming, extinguishing and dashboard monitoring.

# 11. TESTING AND RESULTS

## 11.1 Hardware Testing

The flame sensor is tested using a controlled flame source at different distances.

The servo motor is tested to verify its scanning and aiming movements.

The relay and water pump are tested to ensure proper switching operation.

The LCD, LEDs and buzzer are checked for correct indications.

## 11.2 CAN Communication Testing

Both ECUs are connected through the CAN bus.

CAN messages are monitored to verify successful transmission and reception.

The message identifiers, data bytes and alive counter are checked.

Communication failure is also tested by disconnecting the CAN connection.

## 11.3 Fire Detection Testing

The system is tested by placing a controlled flame at different angular positions.

The servo motor scans the area and identifies the direction of the flame.

The system checks the flame intensity and classifies it into different detection levels.

## 11.4 Expected Results

| Test | Expected Result |
|---|---|
| Fire detection | Correct fire-level identification |
| Servo scanning | Scans from 0° to 180° |
| Angle accuracy | Aims within approximately ±10° |
| CAN communication | Successful message exchange |
| Relay operation | Activates on confirmed fire |
| Water pump | Starts and stops automatically |
| Fail-safe | Pump switches OFF during CAN timeout |
| Dashboard | Displays correct system status |

# 12. FEATURES ENHANCEMENT / FUTURE SCOPE

## 12.1 IoT Integration

An IoT module can be added to send fire alerts and system information to a remote monitoring station or mobile application.

## 12.2 Additional Sensors

Smoke, gas and temperature sensors can be integrated to improve fire detection accuracy and provide early warnings.

## 12.3 Mobile Robot Integration

The firefighting system can be mounted on a wheeled robotic chassis.

Ultrasonic sensors can be added for obstacle detection and navigation, allowing the robot to move towards the fire location.

Other possible improvements include:
- Thermal camera integration.
- AI-based fire detection.
- Wireless monitoring.
- CAN FD communication.
- CO2 or dry-powder extinguishing systems for suitable fire classes.

# 13. PROJECT DEMONSTRATION

## 13.1 Project Demonstration

The project demonstration explains the complete working of the smart firefighting system.

The demonstration includes:

1. Powering ON both ECUs.
2. Showing the SAFE condition on the dashboard.
3. Demonstrating servo motor scanning.
4. Detecting a flame using the IR sensor.
5. Identifying the flame direction.
6. Sending fire information through CAN communication.
7. Activating the relay and water pump.
8. Displaying fire status on the LCD.
9. Demonstrating automatic pump shutdown after the flame disappears.

## 13.2 Demonstration Video

A demonstration video can be attached to show the complete operation of the system, including fire detection, servo aiming, CAN communication, water pump activation and real-time dashboard monitoring.

# 14. CONCLUSION

The CAN-Bus Enabled Smart Firefighting Robot demonstrates the application of embedded systems and automotive communication technology in industrial safety.

The project uses two ECUs connected through CAN communication to perform fire detection, direction identification, automatic nozzle aiming, water pump control and real-time monitoring.

The system helps reduce human intervention, provides early warnings and enables targeted fire extinguishing.

This project also demonstrates the practical application of CAN communication, microcontrollers, sensor interfacing, servo motor control and embedded system programming.

In the future, the system can be enhanced with IoT connectivity, additional sensors and autonomous robotic movement to improve industrial fire safety.
