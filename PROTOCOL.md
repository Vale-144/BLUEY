# Protocol – Circuito BLUEY sEMG

Written so that a person outside the group can repeat the recording. One person, one movement: hand grip against rest, measured on the forearm flexors. Values in `[brackets]` must be filled in before the first recording.

## 1. Sensor and site

- **Electrodes:** `[type, e.g. Ag/AgCl gel]` surface electrodes, `2` cm apart (center to center), along the forearm flexors of the user's `dominant` arm. Position source: SENIAM, Hermens et al. (2000).
- **Reference electrode:** on `the elbow bone`.
- **Skin:** cleaned with alcohol and left to dry before placing the electrodes.
- **Sensor:** our own circuit, Circuito BLUEY. AD620 instrumentation amplifier (gain ≈ 10), analog band-pass filter and post-amplification (gain ≈ 82). Total analog gain ≈ 820.
- **Photo:** one photo of the electrodes per session, in `photos/`, with no faces.

## 2. Posture

Seated. Forearm supported on the table, `palm up`. The hand holds the plush bone of the BLUEY prototype. The same position in every recording.

## 3. Task

- **Movement (label 1):** close the hand on the bone and hold the grip until the next cue.
- **Rest (label 0):** hand relaxed on the bone, no intentional contraction.

The same movement and the same object in all sessions.

## 4. Trial

Rest 5 s, movement 5 s. No warning cue. Total 10 s. Each trial has the same amount of rest and movement.

## 5. Recording

6 trials without a pause. Total 60 s. One minute of pause between recordings.

The acquisition is stopped before touching any cable or electrode. If a change takes longer than one minute, the real pause is written in `between_s` in the metadata.

## 6. Cue

The person watches `cue/cue-video.mp4`, with color, countdown and sound.

- The video covers one full session: 5 recordings of 60 s with a 1-minute pause between them.
- The same video is used in every session.
- The recording starts with the first tone (t = 0).
- The exact start and end of every rest and movement period are in `cue/cue-timing.csv`.

## 7. Session

- **Schedule:** 4 sessions on 2 days. Day 1: sessions 1 and 2. Day 2: sessions 3 and 4. One hour of pause between sessions on the same day.
- **Electrodes:** new electrodes at the start of every session, placed again from zero.
- **Recordings:** 5 per session, each with one configuration:

| Recording | Configuration |
|---|---|
| 1 | Original placement, correct + and − cables |
| 2 | Another placement, 3 cm shift, same + and - cables |
| 3 |  Another placement, 3 cm shift, same + and - cables |
| 4 | Electrodes removed and replaced with new ones, same region, + and - cables correclty restored|
| 5 | Another placement 3 cm shift, same + and - cables |

- **Total:** 20 recordings, 120 trials.
- **Split:** sessions 1, 2 and 3 train the model (90 trials). Session 4 tests it (30 trials). No session is in both. The test session is not used to choose features, model or parameters, and is opened once, at the end.
- **Calibration:** at the start of each session, BLUEY runs its calibration (2 s offset, 2 s rest, 3 s maximum contraction). It is used only for BLUEY's threshold detection, is saved apart from the dataset, and is not a trial.

## 8. Settings

- **Board:** ESP32-S3 DevKitC-1, programmed in Arduino IDE.
- **ADC:** 12 bits, input range 0–3.3 V.
- **Sampling:** 2000 Hz. A hardware timer triggers one sample every 500 µs. The real rate is checked from the time column.
- **Files:** one CSV per recording in `data/raw/`, named `S<session>_R<recording>.csv` (for example `S02_R04.csv`). Two columns: `time_ms` and `emg_adc`. These files are never edited.
- **Metadata:** `data/metadata.csv`, one row per recording. Columns: `session, date, rest_s, warning_s, move_s, between_s, electrode_type, electrode_distance_cm, skin_preparation, sensor_model, gain, fs_hz, adc_bits, set`. We add `recording`, `polarity` and `placement` so that each configuration is identified.

## 9. Filters

| Order | Filter | Type | Limits | Where | Source |
|---|---|---|---|---|---|
| 1 | High-pass | Analog, `Sallen Key, 8th order` | 20 Hz | Circuit, before the ADC | Merletti and Farina (2016) |
| 2 | Low-pass | Analog, `Sallen Key, 8th order` | 400 Hz | Circuit, before the ADC | Merletti and Farina (2016) |
| 3 | Notch | Digital IIR, 8th order (four 2nd-order sections) | 60 Hz | Software, after recording | Power line in Mexico; BLUEY report |
| 4 | Notch, harmonics | Digital IIR, five 2nd-order notches, Q = 30 | 120, 180, 240, 300, 360 Hz | Software, after recording | BLUEY report |

- **Raw files:** the analog filters act before the ADC, so `data/raw/` already contains them.
- **Digital filters:** the offset is removed first, then the notch filters are applied in our code, to a copy of the raw file. The result is never saved over `data/raw/`.
- **Nyquist check:** the upper limit, 400 Hz, is below half of the sampling rate (1000 Hz).
- **No envelope:** the sensor does not give a smoothed signal. `emg_adc` is the band-passed signal. The RMS that BLUEY uses (exponential mean, α = 0.005) is computed later and never replaces the raw recordings.

## 10. Repeat a recording when

- The person contracts or relaxes at the wrong time.
- An electrode comes loose or a cable disconnects.
- The file has fewer samples than planned (120,000 at 2000 Hz for 60 s), or samples are missing.
- The signal hits the limit of the ADC (0 or 4095).
- Strong interference or movement artifacts appear.
- The cable or electrode configuration is not the planned one.

Rejected recordings stay in `data/raw/`. Each one, with its reason, is listed in `QUALITY-REPORT.md`.

## 11. Consent

The participant agreed to the recording, for educational and research purposes. We use codes, never names. Photos show no faces. The setup is electrically safe and isolated from the mains. The recording stops if the person feels pain, discomfort or strong fatigue.

## We read the method and we agree

Each member adds their own line from their own GitHub account.

- `P1`, `2026-11-20`, I read the method and I agree.
- `P2`, `2026-11-20`, I read the method and I agree.
- `P3`, `2026-11-20`, I read the method and I agree.
- `P4`, `2026-11-20`, I read the method and I agree.


## References

1. Circuito BLUEY Team (2026). *Apoyo a la rehabilitación de mano en niños con Bluey, burbujas y electromiografía*. Project report.
2. Hermens HJ, Freriks B, Disselhorst-Klug C, Rau G (2000). Development of recommendations for SENIAM sensors and sensor placement procedures. *Journal of Electromyography and Kinesiology*, 10(5), 361–374.
3. Merletti R, Farina D (2016). *Surface Electromyography: Physiology, Engineering, and Applications*. Wiley-IEEE Press.
4. Merletti R (1999). *Standards for Reporting EMG Data*. International Society of Electrophysiology and Kinesiology.

