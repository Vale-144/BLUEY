# BLUEY
proyecto de bioinstrumentación aplicada AD2026 | Team 5 
 
## The team

| Member code | GitHub user | In charge of | AI tool |
|---|---|---|---|
| M01 | @A01753621@tec.mx | data and metadata | [Claude Desktop] |
| M02 | @A01254056@tec.mx | code, model and versions | [Visual Studio Code with Claude] |
| M03 | @A01563993@tec.mx | quality report | [Claude in the browser] |
| M04 | @A01723722@tec.mx | protocol and cue video | [Claude Desktop] |

Every member has at least one commit. See the commit list of this repository. We measure one person, member [M01] and [M02]. In the data that person has the code P1 and P2.

# Circuito BLUEY – sEMG Dataset

| Part | What we did |
|---|---|
| **1 Data acquisition** | 20 recordings, 120 trials, 4 sessions distributed between 2 persons. Surface electrodes 2 cm apart on the forearm flexor muscles, plus a reference electrode. 2000 samples per second (ESP32-S3, 12-bit ADC). |
| **2 Task** | Close the hand around the gripping object and hold the grip. Two classes: movement (1) and rest (0). |
| **3 Trial and cue timing** | Rest 5 s, movement 5 s. Six trials in one recording (60 s) and 1 minute of rest between recordings. The person follows our cue video. |
| **4 Sessions** | 4 sessions on 2 days (sessions 1–2 on day 1, sessions 3–4 on day 2). Five recordings per session, each with a different electrode position and new electrodes for the 4th recording. |
| **5 Cleaning** | An analog band-pass filter (20–400 Hz), a digital notch filter at 60 Hz. We reject a trial if more than 1000 sample hits the limit of the converter (0 or 4095), if samples are missing, if an electrode comes loose, or if the person moves at the wrong time. **5 of 120 rejected.** data/notch/ is made from data/raw/: offset removed, then the 60 Hz notch and its harmonics (8th order, Q = 30). The model uses data/notch/|
| **6 Fair split** | Sessions 1 to 3 train the model (90 trials). Session 4 tests it (30 trials). No session is in both. |

The stored signal is the raw ADC value (`time_ms`, `emg_adc`) and is not smoothed. The RMS the BLUEY system uses for the reward is not part of the dataset. Each trial has the same amount of movement and rest: 5 s of each.
