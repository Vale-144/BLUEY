# Cue

The video the person watches during every session, and the PowerPoint with the same cue.

* `cue-video.mp4` – one full session: 5 recordings of 60 s, with a 1-minute break between them (9 min).
* `cue-video.pptx` – the same cue as slides: one slide per second, each advancing by itself after 1 s.

## What the person sees and hears

| Part | Screen | Sound |
|---|---|---|
| Rest, 5 s | Light blue, "REPOSO", countdown 5 to 1 | One low tone at the start |
| Movement, 5 s | Pink, "¡APRIETA!", countdown 5 to 1 | Two high tones at the start |
| Break, 60 s | Lilac, "DESCANSO", countdown 1:00 to 0:00, and the electrode configuration of the next recording | One long tone at the start, three short beeps before the next recording |
| End | "¡FIN!" | — |

## Timing and labels

Each recording has 6 trials of 5 s rest + 5 s movement, with no separate warning period. Inside a recording, with `time_ms` starting at 0:

* rest (label 0) when `time_ms mod 10000` is below 5000,
* movement (label 1) otherwise.

## How to use it

1. Play the video full screen in front of the person.
2. Start the acquisition at the first tone (t = 0) of each recording.
3. Stop the acquisition during the break before touching cables or electrodes. If a change takes longer than one minute, pause the video and write the real time in `between_s` in `data/metadata.csv`.

The same video is used in every session.
