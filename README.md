# NONGHub

NONGHub is an open-source Geometry Dash NONG manager for Geode, initially targeting Android.

## Version 0.2.0 status

- [x] Initial Geode mod loads on Android.
- [x] NONGHub button added to the level information screen.
- [x] Choose a local MP3, OGG, or WAV file with the platform file picker.
- [x] Copy the selected audio into NONGHub's mod save directory.
- [x] Save the imported file path against the current level ID.
- [ ] Display and manage the selected track (replace/remove) in the interface.
- [ ] Redirect Geometry Dash's music playback to the imported track.
- [ ] Optional community catalogue with creator attribution, moderation, and links to authorized sources.

**Important:** Version 0.2.0 is an audio-import milestone. It stores a local audio file and associates it with a level; it does not yet replace the music during gameplay. That playback integration needs separate implementation and in-game testing.

NONGHub only imports files selected by the player. Use audio files you are allowed to use; the mod does not extract audio from streaming services.

## Build

Pushes and pull requests trigger the Android GitHub Actions workflow. It builds both Android32 and Android64 using the official Geode build action. Download the resulting artifact from the workflow run.

## Current target

- Geode SDK: v6.1.0
- Geometry Dash Android metadata target: 2.2091
- Android ABIs: 32-bit and 64-bit

NONGHub is an independent community project and is not affiliated with RobTop or the Geode team.
