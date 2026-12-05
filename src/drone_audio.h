#pragma once

namespace DroneAudio
{
    // The drone's four independently-controlled sound channels, addressed by
    // key everywhere a volume is read, written, or migrated: DroneConfig's
    // panel storage, this file's own live-apply loop, and the panel rows
    // (the Master Volume convenience plus one row per channel). Keep this
    // the one place the four spellings are typed.
    enum VolIndex : int { kVolIdle = 0, kVolMovement, kVolRotation, kVolStation, kVolCount };
    constexpr const char* kVolumeKeys[kVolCount] = { "IdleVolume", "MovementVolume", "RotationVolume", "StationVolume" };

    void Initialize();
    void Shutdown();

    // Gives the listener back and drops every cached component. Call when a
    // world ends, since nothing found in it outlives it.
    void OnWorldEnd();

    // Puts every drone and station sound back to the game's own volume and
    // drops the caches, for the moment the audio section is turned off by the
    // host. Game thread only.
    void ResetVolumes();
    void Tick(float deltaSeconds);
    void ApplySavedConfig();

    // Stores one already-known volume value (a live drag on a panel row, or
    // the panel's own master control) straight into the atomic, without
    // re-reading the config file. Requests the next tick apply it.
    void SetVolume(const char* key, float value);

    // While the drone is out, the audio listener sits on the parked body, so
    // the system voice and the base are heard as if standing there, and the
    // sounds around the drone are not. Game thread, once per tick.
    void TickBodyEars();

    // "Hear From Your Body In Drone Mode", as the loader reports it. Any thread.
    void SetBodyEarsEnabled(bool enabled);

    // Gives the listener back to the game at once, if it was moved. Game
    // thread only. Shutdown version: off the game thread it only warns.
    void ReleaseBodyEars();
    void ShutdownBodyEars();
}
