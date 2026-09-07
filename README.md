# Air Defence System — Autonomous Drone-Tracking Turret

A self-built, computer-vision-guided turret that detects a flying FPV drone (tested against a **Whoop-class micro-drone**) in a live video feed and automatically rotates to keep it centered in frame. A custom-trained YOLO model runs on a laptop, and the resulting aim correction is sent to a microcontroller that drives a stepper motor holding the camera.

This was a solo hobby/portfolio project built to get hands-on with real-time computer vision, embedded firmware, and the practical (and often messy) problem of getting a live video stream off a moving platform and onto a laptop fast enough to be useful for closed-loop control.

## Tech stack

- **Computer vision**: Python, Ultralytics YOLO11, OpenCV
- **Video capture pipeline**: DroidCam, OBS Studio, OBS Virtual Camera
- **Embedded firmware**: C++ (Arduino framework), PlatformIO, AccelStepper
- **Hardware**: Arduino (current) / ESP32-S3 (earlier revision), stepper motor + driver, custom 3D-printed phone mount
- **Communication**: USB Serial (current); WiFi UDP/TCP/WebSockets and UART framing (evaluated, not used in final build)

---

<img src="photos/project_1.jpg" alt="Drone detection example 1" width="45%">
<img src="photos/project_2.jpg" alt="Drone detection example 1" width="45%">

---

## How it works

```
[Phone camera] --(video stream)--> [Laptop: OBS + Virtual Camera]
                                          |
                                          v
                                   [YOLO detection]
                                          |
                                          v
                            [Arduino: stepper motor control]
                                          |
                                          v
                         [Stepper rotates camera mount toward drone]
```

1. A phone is mounted on a **custom 3D-printed holder** attached to the rotating part of a stepper motor.
2. The phone streams its camera feed to the laptop (see [Video transmission](#video-transmission--the-part-that-took-the-longest) below for how this is actually done).
3. The laptop runs a custom-trained **YOLO11n** model (via Ultralytics) on each frame to detect the drone.
4. The horizontal pixel offset between the detected drone and the frame center is converted into a normalized error value (`-1.0` = far left, `+1.0` = far right, `0` = centered).
5. That error is sent over serial to the microcontroller, which converts it into a step correction for the motor, moving the camera to re-center the drone — a simple proportional (P) control loop.

<img src="photos/drone_detection_1.jpg" alt="Drone detection example 1" width="30%">
<img src="photos/drone_detection_2.jpg" alt="Drone detection example 2" width="30%">
<img src="photos/drone_detection_3.jpg" alt="Drone detection example 3" width="30%">

---

## Hardware evolution

The project went through a real hardware pivot partway through:

- **v1 — ESP32-S3**: originally the plan was to have the ESP32-S3 do double duty — capture/forward video _and_ drive the motor — so the whole rig could be closer to standalone/wireless.
- **v2 — Arduino (current)**: after settling on the phone + OBS approach for video (see below), the microcontroller's job simplified to "read an error value over serial, drive a stepper." The firmware was ported over to plain **Arduino** (tested on an Uno) using the `AccelStepper` library, since the ESP32's wireless capabilities were no longer the bottleneck being solved for.

Motion control today (`firmware/src/main.cpp`) is deliberately simple: it reads a normalized error value over serial, applies a fixed gain, and issues a bounded `moveTo()` on an `AccelStepper` instance (with soft limits so the turret can't over-rotate past its mechanical range).

Earlier hardware experiments (kept in `firmware/src/testing_prototypes/` for reference) include:

- Driving a **TB6600** stepper driver directly with manual step/dir pulses
- A **VL53L0X** time-of-flight distance sensor test (explored for range-sensing, not used in the final build)
- A closed-loop "follow target" stepper prototype (predecessor to the current serial-driven control loop)

---

## Video transmission — the part that took the longest

Getting a live image off the rotating phone mount and into the laptop's Python/YOLO pipeline turned out to be the hardest part of the whole project — much harder than the ML or the motor control. Several approaches were built and benchmarked (code kept in `firmware/src/testing_prototypes/` and `software/testing_prototypes/`):

| Method                                                          | Notes                                                                                                                                                                                                                                                                                                                                  |
| --------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Raw UDP** (chunked JPEG frames over WiFi)                     | Custom framing protocol (frame ID, chunk index/count); simple but lossy — dropped chunks meant corrupted/discarded frames                                                                                                                                                                                                              |
| **Raw TCP / WebSockets**                                        | More reliable delivery than UDP, but added latency and connection-management overhead over WiFi                                                                                                                                                                                                                                        |
| **Raw UART / USB-OTG**                                          | Custom binary frame protocol (sync bytes + frame ID + length + JPEG payload) sent straight over a wired serial/USB link; also used to benchmark real transfer throughput and latency (`check_otg_speed.py`, `usb-otg_frames.py`)                                                                                                       |
| **DroidCam → OBS Studio → OBS Virtual Camera** (final solution) | Instead of hand-rolling a streaming protocol, the phone runs **DroidCam**, which feeds video straight into **OBS Studio**; OBS's **Virtual Camera** output then exposes that feed as a standard webcam device that OpenCV (`cv2.VideoCapture`) can read directly. Zero custom protocol code, very low latency, rock-solid reliability. |

The custom protocols all _worked_, but each came with trade-offs in reliability, latency, or implementation complexity that weren't worth carrying into the final system once a much simpler, more robust option existed. This is reflected in the code: `main.py` reads from a plain `cv2.VideoCapture` device index rather than any of the custom receivers.

---

## Machine learning: drone detection

- **Model**: [Ultralytics YOLO11n](https://docs.ultralytics.com/), chosen for its speed/accuracy trade-off for real-time inference on a laptop GPU.
- **Target**: a single class — the drone (tested/trained against a Whoop-class micro FPV drone).
- **Multiple YOLO model versions were trained and compared** on the same task before settling on the current best-performing weights (`software/models/combined_corrected_yolo11n.pt`).
- **Semi-automatic dataset labeling**: rather than manually drawing bounding boxes on every training image, an already-trained model is run over new, unlabeled images (`continue_training.py`) with a confidence threshold, and its predictions are automatically converted into YOLO-format label files. Low-confidence/incorrect labels are then manually corrected rather than created from scratch, which significantly cut down on labeling time across dataset iterations (`first_manual` → `first_and_second_corrected` → `combined_corrected`).
- **Inference loop** (`software/main.py`): captures frames from the virtual camera, runs YOLO detection filtered to the drone class with a confidence threshold, picks the highest-confidence detection, computes its horizontal offset from center, and streams that offset to the microcontroller over serial (rate-limited and deadzone-filtered to avoid spamming tiny corrections).

---

## Repository structure

```
air-defence-system/
├── firmware/                        # Microcontroller code (PlatformIO)
│   ├── platformio.ini                # Build targets: ESP32-S3 (legacy) and Arduino Uno (current)
│   └── src/
│       ├── main.cpp                  # Current firmware: serial error -> stepper correction
│       └── testing_prototypes/       # Earlier hardware/protocol experiments (TB6600, UART/UDP
│                                      # framing, WebSockets, ToF sensor, etc.)
├── software/                         # Laptop-side Python
│   ├── main.py                       # Main control loop: camera -> YOLO -> serial
│   ├── continue_training.py          # Semi-automatic labeling using the current best model
│   ├── jpg_compress.py               # Utility for compressing test images
│   ├── models/                       # Trained YOLO weights (different training iterations)
│   ├── datasets/                     # Training datasets (raw + corrected label sets)
│   └── testing_prototypes/           # Transmission protocol experiments & benchmarks (UDP,
│                                      # UART, USB-OTG throughput tests, webcam tests)
├── photos/                           # Photos of the physical build and live detections
└── runs/                             # YOLO training/inference run outputs
```

---

## Status / possible next steps

- Current control loop is a simple proportional controller on a single (horizontal) axis — a natural next step would be full pan/tilt (two-axis) tracking and/or a PID controller for smoother tracking.
- Dataset could be expanded with more lighting conditions/backgrounds to improve robustness.
- Revisiting a wireless (ESP32-based) link could remove the current USB-tether constraint, now that a reliable low-latency video path (phone → OBS) exists to build on.
