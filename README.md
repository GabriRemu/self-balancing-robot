# Two-Wheeled Self-Balancing Robot

Design, mathematical modeling, and real-time PID control of a two-wheeled inverted pendulum robot built with Arduino and 12V DC motors.

## Live Balancing Demo

https://github.com/user-attachments/assets/b4ba4539-bf4d-422f-847b-d910cc06f9c4

## Project Overview
* **Physical Modeling:** Derivation of the nonlinear equations of motion via the Euler-Lagrange formulation and state-space linearization around the upright unstable equilibrium.
* **Control Synthesis:** PID controller design and stability analysis in MATLAB/Simulink, followed by empirical fine-tuning on the physical prototype ($K_p = 40$, $K_i = 5$, $K_d = 0.1$).
* **Embedded Firmware:** Real-time IMU sensor fusion (accelerometer + gyroscope drift compensation) and PWM motor actuation written in C/C++ for Arduino.

## Repository Contents
* `Auto-balanced-robot.ino`: Arduino C++ source code for IMU reading and PID loop.
* `technical_report.pdf`: Full mathematical derivation and control analysis.

