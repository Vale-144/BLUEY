# **Individual report | a01563993**

## **Objective**

The objective of this activity is to develop a model that can recognize a hand grip versus rest from the muscle signals of one person, and that is correct more than 75 % of the time on sessions it has never seen. A second objective is to make the model run and to store every measurement with its metadata in a cloud service, in the same way a doctor keeps the record of a patient.

## **Introduction**

Surface electromyography (sEMG) measures the electrical activity produced by muscles using electrodes placed on the skin. This signal is useful in rehabilitation, because it shows when a person intends to move. However, the signal is small, noisy and sensitive to changes such as electrode position, skin contact and the day of the measurement. For this reason, a model that works on the data it learned from is not enough: it must also work in new sessions with new electrodes. This project follows that idea by building a complete system, from the sensor to the stored result, and by testing it under realistic conditions.

## **Methodology**

First, we defined a protocol so that the experiment could be repeated by anyone: the placement of the electrodes, the posture of the person, the movement, and the timing of rest and movement guided by a cue video. We then recorded the signals in several sessions, using new electrodes and different placements, and saved each recording with its metadata. The signals were filtered, checked for quality, and recordings with problems were rejected and documented. Next, the signals were divided into rest and movement segments, and simple features that describe the size of the signal were extracted. A classification model was trained using some sessions and tested only on a separate session that it had never seen, so the accuracy would be honest. Finally, the model was run and each result was uploaded with its metadata to a cloud service, so the measurements are stored in an organized and traceable way.

## **Conclusion**

For this activity, we created a system that records muscle activity, recognizes movements and saves the results in the cloud. My main contribution was checking the quality of the recorded files. I checked the number of samples, missing data, sampling rate and signal saturation. I found one recording with too many saturated samples, so it was rejected and recorded again. I also identified five trials with weak muscle signals that needed further review. This taught me that data must be checked carefully before using it to train a model. I also learned that noise, poor electrode contact and changes in electrode position can affect the results. This helped me understand the importance of connecting data collection, signal processing and hardware to create a complete system.
