# FilterWise — live MQTT dashboard

1. Extract this folder.
2. From this folder run `py -m http.server 8000`.
3. Open `http://localhost:8000`.
4. Start your Wokwi ESP32 simulation and click **Connect** on the dashboard. Keep the topic exactly the same as the ESP32 sketch (default: `filterwise/team-change-me`).

The browser connects to HiveMQ over MQTT WebSockets (`wss://broker.hivemq.com:8884/mqtt`). The ESP32 can continue using MQTT TCP port 1883. The dashboard displays the ESP32 pressure, temperature, humidity, and status. It does not invent airflow or feed pressure-only data into the separate airflow-dependent filter rules.

**Demo safety:** HiveMQ public broker and topic are public. Use a unique topic for a demo; do not publish sensitive data. Pressure mapping and status thresholds are illustrative only. This is not validated for plant control or industrial safety.

Run tests with `node test.js` if Node.js is installed.
