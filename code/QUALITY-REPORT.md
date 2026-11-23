# Quality report

One row per recording. All files are kept in `data/` even when rejected.

**Checks per recording:** number of samples (planned 120,000 = 60 s × 2000 Hz), missing samples, real sampling rate from `time_ms`, and samples at the ADC limits (0 or 4095), counted on the raw signal when recording.

**Acceptance criteria** Recordings that do not meet the check per recording criteria are retained in the dataset but marked as rejected.

**Sampling frequency calculation:** The actual sampling frequency was calculated using the timestamps in `time_ms`, based on the time difference between consecutive samples. The expected sampling frequency was 2000 Hz, corresponding to 120,000 samples over 60 seconds. This check was performed on every raw recording.

| File | Session | Rec. | Samples | Missing | Real fs (Hz) | Saturated samples|Saturation % | Decision | Reason |
|---|---|---|---|---|---|---|---|---|---|
| `P01_ses-01_rec-01` | 1 | 1 | 120,000 | 0 | 2000.0 | 140 |0.116%| Accepted | — |
| `P01_ses-01_rec-02` | 1 | 2 | 120,000 | 0 | 2000.0 | 1153 |0.96%| Accepted | — |
| `PRUEBA` | 1 | 3 | 120,000 | 0 | 2000.0 | 1141 | 0.95% |Rejected | First try of recording 3 (strong saturation, 1141 samples). Repeated as `P01_ses-01_rec-03_run-2`. |
| `P01_ses-01_rec-03_run-2` | 1 | 3 | 120,000 | 0 | 2000.0 | 666 | 0.56% | Accepted | — |
| `P01_ses-01_rec-04` | 1 | 4 | 120,000 | 0 | 2000.0 | 251 | 0.21% |Accepted | — |
| `P01_ses-01_rec-05` | 1 | 5 | 120,000 | 0 | 2000.0 | 492 | 0.41% | Accepted | — |
| `P02_ses-02_rec-01` | 2 | 1 | 120,000 | 0 | 2000.0 | 144 | 0.12% | Accepted | — |
| `P02_ses-02_rec-02` | 2 | 2 | 120,000 | 0 | 2000.0 | 65 | 0.05% |Accepted | — |
| `P02_ses-02_rec-03` | 2 | 3 | 120,000 | 0 | 2000.0 | 170 | 0.14% | Accepted | — |
| `P02_ses-02_rec-04` | 2 | 4 | 120,000 | 0 | 2000.0 | 2 | 0.002% | Accepted | — |
| `P02_ses-02_rec-05` | 2 | 5 | 120,000 | 0 | 2000.0 | 3 |0.0025%|   Accepted | — |
| `P02_ses-03_rec-01` | 3 | 1 | 120,000 | 0 | 2000.0 | 60 | 0.05% | Accepted | — |
| `P02_ses-03_rec-02` | 3 | 2 | 120,000 | 0 | 2000.0 | 7 | 0.005% |Accepted | — |
| `P02_ses-03_rec-03` | 3 | 3 | 120,000 | 0 | 2000.0 | 12 | 0.01% | Accepted | — |
| `P02_ses-03_rec-04` | 3 | 4 | 120,000 | 0 | 2000.0 | 9 | 0.0075%| Accepted | — |
| `P02_ses-03_rec-05` | 3 | 5 | 120,000 | 0 | 2000.0 | 8 | 0.006% | Accepted | — |
| `P01_ses-04_rec-01` | 4 | 1 | 120,000 | 0 | 2000.0 | 212 |0.176%|  Accepted | — |
| `P01_ses-04_rec-02` | 4 | 2 | 120,000 | 0 | 2000.0 | 1 | 0.0008% | Accepted | — |
| `P01_ses-04_rec-03` | 4 | 3 | 120,000 | 0 | 2000.0 | 0 | 0% |Accepted | — |
| `P01_ses-04_rec-04` | 4 | 4 | 120,000 | 0 | 2000.0 | 2 | 0.002% |Accepted | — |
| `P01_ses-04_rec-05` | 4 | 5 | 120,000 | 0 | 2000.0 | 10 | 0.008% | Accepted | — |

**Summary:** 21 files, 20 accepted recordings (120 trials), 1 rejected recording. No file has missing samples, and every file has exactly 120,000 samples at 2000 Hz.

## Trials to review

Check on the stored signal: for each trial we compare the mean absolute value (MAV) of the movement part with the MAV of the rest part, leaving out the first 0.5 s of each part. A trial is flagged when movement is less than 4 times rest, because then the contraction and the rest are not clearly apart (for example, a late release or tension during rest). Across all trials the median ratio is 9.4.

| Session | Rec. | Trial | Rest MAV (µV) | Movement MAV (µV) | Ratio | Decision |
|---|---|---|---|---|---|---|
| 1 | 4 | 3 | 57.2 | 218.2 | 3.8 | `[keep / reject]` |
| 3 | 3 | 4 | 46.1 | 135.0 | 2.9 | `[keep / reject]` |
| 4 | 1 | 3 | 43.8 | 169.1 | 3.9 | `[keep / reject]` |
| 4 | 1 | 5 | 62.3 | 95.2 | 1.5 | `[keep / reject]` |
| 4 | 3 | 6 | 18.3 | 71.9 | 3.9 | `[keep / reject]` |

Rejected trials are listed in `data/rejected_trials.csv` (columns `session, recording, trial`). The model notebook leaves them out automatically.
