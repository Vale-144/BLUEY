## Data dictionary

### 1. `data/metadata.csv`
One row of `data/metadata.csv` describes one recording.

| Column | Meaning | Unit or allowed values |
|---|---|---|
| file | the file name in `data/raw/` and `data/notch/` (without `.csv`) | `participant_ses-XX_rec-XX` or `participant_ses-XX_rec-XX_run-N` |
| participant | the code of the person | P01, P02, ... never a name |
| session | one session (one day block with its electrode placements) | 1, 2, 3, 4 |
| recording | the number of the recording inside its session; each number is one electrode/cable configuration | 1, 2, 3, 4, 5 |
| run | the attempt of that recording; a repeated recording gets run 2 | 1, 2, ... |
| date | the day of the session | year-month-day (2026-11-19) |
| start_time | when the recording started | ISO 8601 (2026-11-19T21:51:33) |
| rest_s | rest window of one trial | seconds (5) |
| warning_s | warning window of one trial | seconds (0, no warning) |
| move_s | movement (hand grip) window of one trial | seconds (5) |
| between_s | real time since the previous recording ended | seconds (empty for the first recording of a session) |
| electrode_type | the electrodes used | text (surface) |
| electrode_distance_cm | distance between the two recording electrodes | centimetres (2) |
| skin_preparation | how the skin was cleaned | text (alcohol) |
| sensor_model | the sensor and its amplifiers | text (Circuito BLUEY, AD620 + TL084) |
| gain | total analog gain | V/V (820) |
| fs_hz | sampling frequency | hertz (2000) |
| adc_bits | the bits of the converter | count (12) |
| set | use of the recording in the model | train (sessions 1–3), test (session 4) |
| cable_polarity | position of the + and − signal cables | normal, inverted |
| configuration | description of the electrode/cable configuration of this recording | text |
| shift_cm | displacement of the electrodes from the original placement | centimetres (0 or 3) |
| status | result of the quality check (see `QUALITY-REPORT.md`) | accepted, rejected |

Each recording: 6 trials × (5 s rest + 5 s movement) = 60 s = 120,000 samples.
Labels are not stored in the files; they come from time: rest (0) if `time_ms mod 10000 < 5000`, otherwise movement (1).

### 2. `data/raw/*.csv` (recorded signal, never modified)

| Column | Meaning | Unit or allowed values |
|---|---|---|
| time_ms | time since the start of the recording | milliseconds (0.0, 0.5, 1.0, ...) |
| emg_adc | raw ADC value, after the analog band-pass filter (20–400 Hz) | ADC counts, 0–4095 |

### 3. `data/notch/*.csv` (digital copy used by the model)

| Column | Meaning | Unit or allowed values |
|---|---|---|
| time_ms | same time axis as the raw file | milliseconds |
| emg_adc | raw signal with the offset removed, 60 Hz notch (8th order) and harmonic notches 120–360 Hz (Q = 30) | ADC counts centred at 0 (can be negative) |

Conversion used by the model: µV at the electrodes = `emg_adc × 3.3 / 4095 / 820 × 10^6`.

### 4. `live_data/BLUEY_<date>_<time>.csv` (live test, raw signal, from `code/bluey_live.py`)

| Column | Meaning | Unit or allowed values |
|---|---|---|
| sample_index | number of the sample since the live test started | count (1, 2, ...) |
| adc | raw ADC value received from the ESP32 | ADC counts, 0–4095 |
| received_at_utc | time the computer received the sample | ISO 8601, UTC |

### 5. `live_data/BLUEY_<date>_<time>_predictions.csv` (live test, model output)

| Column | Meaning | Unit or allowed values |
|---|---|---|
| created_at | end time of the 5 s window | ISO 8601, UTC |
| window | number of the 5 s window | count (1, 2, ...) |
| rms_uv | RMS of the cleaned window | microvolts at the electrodes (empty if rejected) |
| prediction | class given by the kNN model (`model/knn_bluey.joblib`) | 0 = rest, 1 = movement (empty if rejected) |
| quality | result of the live check | provisional (classified), rejected (gap in the sample counter or more than 1000 samples at 0 or 4095) |

### 6. ThingSpeak channel 3594235 (cloud copy of each live window)

| Field | Meaning | Unit or allowed values |
|---|---|---|
| created_at | end time of the 5 s window | ISO 8601, UTC |
| field1 | RMS of the window | microvolts |
| field2 | prediction of the model | 0 = rest, 1 = movement |
| field6 | sampling frequency | hertz (2000) |
| status | metadata of the record | text: `BLUEY LIVE; window=N; provisional` |
