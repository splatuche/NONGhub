# NONGHub

NONGHub is an open-source Geometry Dash NONG manager for Geode, initially targeting Android.

## Current status

- [x] Initial Geode mod loads on Android.
- [x] NONGHub button added to the level information screen.
- [ ] Import audio files selected by the player from device storage.
- [ ] Associate replacement tracks with a Geometry Dash level or song.
- [ ] Replace the level's music during gameplay.
- [ ] Optional community catalogue with creator attribution, moderation, and links to authorized sources.

NONGHub will not extract audio from YouTube or other services. Audio imports should be files the player is allowed to use.

## Build

Pushes and pull requests trigger the Android GitHub Actions workflow. It builds both Android32 and Android64 using the official Geode build action. Download the resulting artifact from the workflow run.

## Current target

- Geode SDK: v6.1.0
- Geometry Dash Android metadata target: 2.2091
- Android ABIs: 32-bit and 64-bit

NONGHub is an independent community project and is not affiliated with RobTop or the Geode team.
