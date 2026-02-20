# 🚗 Obstacle Avoider Robot Using Arduino

## 📌 Project Overview
This project is a 2WD autonomous obstacle avoiding robot built using Arduino Uno.
It detects obstacles using an ultrasonic sensor mounted on a servo motor and changes direction automatically.

---

## 🛠 Components Used
- Arduino Uno
- HC-SR04 Ultrasonic Sensor
- SG90 Servo Motor
- L298N Motor Driver
- 2 Geared DC Motors
- Rubber Wheels
- 18650 Lithium Battery
- Battery Holder
- 2WD Chassis
- Jumper Wires

---

## ⚙️ Working Principle
1. Ultrasonic sensor measures distance.
2. If obstacle detected in front:
   - Servo rotates left and right.
   - Arduino compares distances.
   - Robot turns toward the safer direction.
3. Motors are controlled using L298N motor driver.

---

## 📷 Project Images
![Robot](Obstacle_Avoiding_Robot.jpg)
