# Decisions

Chosen with the training sessions (1, 2 and 3) only. The test session (4) was opened once, at the end. Notebook: `bluey_model.ipynb`.

## 7. Features

- **Chose:** two numbers per 5 s segment that measure the size of the signal: MAV and RMS, on a log scale. We drop the first 0.5 s of each segment (reaction time to the cue).
- **Reason:** in our training plot, rest sits at about 5–60 µV and movement at about 70–380 µV. With leave-one-session-out, size features gave 96–98 %, frequency features (MNF, MDF) only 66–72 %, and size + frequency 85–93 %.
- **Not understood yet:** why adding the frequency features makes the model worse, and whether size still separates the classes with short windows (about 1 s), which BLUEY needs to react in real time.

## 8. Model

- **Chose:** k nearest neighbours (k = 5, features scaled first), chosen with leave-one-session-out. We compare it with chance (50 %) and with a single threshold on MAV (57 µV, set on training data). On the test session: kNN 98 % (59 of 60 segments), MAV threshold 98 %.
- **Reason:** kNN is simple to explain and passed the 75 % goal. But the threshold gives the same score, so for 5 s segments the simplest rule is enough.
- **Not understood yet:** how kNN draws the border between the classes, and whether to keep kNN or the threshold for the final device.

## 9. Route

- **Not decided yet.** Options we compare:
  - **(a) Computer:** the model runs in Python on a computer that reads the ESP32 by USB. The computer uploads each recording with its metadata to Azure Blob Storage.
  - **(b) ESP32:** the threshold or a small model runs on the ESP32 (TinyML, for example with emlearn). The ESP32 sends each measurement with its metadata over Wi-Fi to Azure IoT Hub, or to ThingSpeak if no account works.
- **Reason:** we lean to (b), because BLUEY already works without a computer and the threshold is easy to run on the board.
- **Not understood yet:** how the ESP32 sends a record to the cloud, and how to give it the cloud keys without putting them in GitHub.

