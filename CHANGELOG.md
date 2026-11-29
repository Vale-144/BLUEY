# Changelog

## Final Version  2026-11-23
- Updated the ThingSpeak integration to upload all 60 evaluated segments from session 4 using the Bulk Update API.
- Corrected errors related to missing metadata columns and file paths.
- Added a CSV backup and verified that ThingSpeak accepted the 60 records.
- Why: To store the complete test session results and their available metadata in the cloud.

## Second Version 2026-11-23
- Modified the original code to prepare multiple classification results instead of only one.
- Added RMS values, predictions, session numbers, trial numbers, and recording information.
- Why: The first version only uploaded one prediction, so we needed to include all evaluated segments from session 4.

## First Version 2026-11-23
- Connected the kNN classification model in Google Colab to ThingSpeak using Python and an API key.
- Successfully uploaded the first EMG classification result.
- Why: To verify that the model could send its predictions to a cloud service without changing the training process.
