# Plant Monitoring and Disease Detection System

This project combines Arduino-based plant monitoring (with LCD display and automated watering) and a deep learning model for plant disease detection using images.

## Project Structure

- `arduino_code.ino`: Arduino code for plant monitoring using sensors (DHT11, LDR, Soil Moisture) and LCD display (I2C).
- `test.ino`: Alternate Arduino code for plant monitoring with a different LCD library and serial communication to NodeMCU.
- `nodemcu_code.ino`: NodeMCU (ESP8266) code for receiving sensor data from Arduino and sending it to the Blynk IoT platform.
- `PlantDiseaseDetection.py`: Python script for training a CNN model to detect plant diseases from leaf images.

---

## Features

### 1. Plant Monitoring (Arduino + NodeMCU)
- **Sensors:** Measures temperature, humidity, soil moisture, and sunlight.
- **LCD Display:** Shows real-time sensor values and warnings in English and Hindi (custom characters).
- **Automated Watering:** Controls a water pump based on soil moisture and humidity.
- **IoT Integration:** Sends sensor data to Blynk app via NodeMCU for remote monitoring.

### 2. Plant Disease Detection (Python)
- **Image Processing:** Loads and preprocesses plant leaf images.
- **CNN Model:** Trains a convolutional neural network to classify plant diseases.
- **Visualization:** Plots training/validation accuracy and loss.
- **Model Saving:** Saves the trained model and label binarizer for later use.

---

## Getting Started

### Hardware Setup

- **Components Needed:**
  - Arduino Uno/Nano
  - NodeMCU (ESP8266)
  - DHT11 Sensor
  - LDR Sensor
  - Soil Moisture Sensor
  - L298N Motor Driver (for water pump)
  - LCD Display (16x2, I2C or parallel)
  - Push Button
  - Jumper wires, breadboard, etc.

- **Connections:**
  - Refer to pin assignments in [`arduino_code.ino`](arduino_code.ino) and [`test.ino`](test.ino).
  - Connect Arduino TX/RX to NodeMCU RX/TX for serial communication.

### Software Setup

#### Arduino

1. Install Arduino IDE.
2. Install required libraries:
   - `LiquidCrystal` or `LiquidCrystal_I2C`
   - `DHT` or `DFRobot_DHT11`
3. Upload [`arduino_code.ino`](arduino_code.ino) or [`test.ino`](test.ino) to Arduino.
4. Upload [`nodemcu_code.ino`](nodemcu_code.ino) to NodeMCU (use Arduino IDE with ESP8266 board support).
5. Update WiFi credentials and Blynk token in `nodemcu_code.ino`.

#### Python (Plant Disease Detection)

1. Install Python 3.x.
2. Install dependencies:
   ```sh
   pip install numpy opencv-python matplotlib tensorflow keras scikit-learn
   ```
3. Place your plant disease image dataset in the directory specified by `directory_root` in [`PlantDiseaseDetection.py`](PlantDiseaseDetection.py).
4. Run the script:
   ```sh
   python PlantDiseaseDetection.py
   ```
5. The model and label binarizer will be saved as `cnn_model.keras` and `label_transform.pkl`.

---

## Usage

- **Monitor plant health** on the LCD and Blynk app.
- **Automated watering** will trigger when soil moisture is low.
- **Detect plant diseases** by training the CNN model with your dataset.

---

## Notes

- Adjust sensor thresholds (`humid_limit`, `light_limit`, `moisture_limit`) as needed.
- For custom LCD characters, see the byte arrays in the Arduino code.
- The Python script expects images organized by class folders.

---

## License

This project is for educational and research purposes.

---

## Authors

- Hardware/Arduino: [Your Name]
- Python/CNN: [Your