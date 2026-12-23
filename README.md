# FilterWise

FilterWise is a hackathon prototype that helps small factories spot filter and dust problems and understand what to do next, in simple English and Hindi.

## Features
- Live pressure, temperature and humidity from a simulated ESP32
- Picture-based maintenance guidance
- Machine-failure risk model trained on the synthetic UCI AI4I 2020 dataset
- Dust hotspot map, simulated mist and fan control, and boundary drift warning
- Daily reports stored through Vercel and Upstash Redis

## Tech stack
ESP32 (Wokwi), MQTT (HiveMQ), HTML/JavaScript, Python, scikit-learn, Vercel Functions, Upstash Redis

## Limitations
All sensor readings are simulated and thresholds are demo values. This is a decision-support prototype, not a certified safety, control or emissions-compliance system.
