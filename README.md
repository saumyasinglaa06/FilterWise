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


# How to try FilterWise (for judges)

No installation or hardware needed. Use a laptop with internet and Chrome.

Links
- Dashboard: https://saumyasinglaa06.github.io/FilterWise/
- Simulator: https://wokwi.com/projects/484215719062932481

## Setup
1. Open the simulator and dashboard in two windows, side by side.
2. In Wokwi, press Play and wait for the Wi-Fi and MQTT connection messages.
3. On the dashboard, check that the topic matches the sketch, then press Connect.

## Try these
1. **Filter pressure:** turn the pressure knob. 250 Pa or more shows WARNING; 350 Pa or more shows CRITICAL. Watch the LEDs, OLED and dashboard.
2. **Dust hotspot:** raise the crusher, conveyor or loading knob above 60. The map changes colour, the mist LED turns on and the fan LED brightens.
3. **Check the result:** keep dust high for over 15 seconds to see the maintenance warning. Then lower all three zones to 40 or below.
4. **Boundary watch:** set boundary dust to 60 or more and wind direction between 45° and 135°.
5. **Machine risk:** move the machine sliders on the dashboard, such as torque and tool wear.
6. **Daily report:** after a minute or two, open "Daily report" from the top menu.

