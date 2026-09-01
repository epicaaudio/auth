#pragma once

// Shared auth/license constants, formerly duplicated in every plugin's
// ui/<name>UI/Source/Constants.h. Pure — no JUCE, safe to include anywhere.

#define SAFE_LOG(expr) \
    try { \
        expr; \
    } catch (...) { \
        /* silently ignore */ \
    }

enum class ValidationState {
  EXPIRED,     // Plugin expired with hard ISO
  AUTH_ERROR,  // No file was found or file content not understood
  FETCH_MODE,  // File ok on fetch mode
  VALID,       // File ok on trial mode
};

constexpr int MONGO_ID_SIZE = 24;
constexpr int SERVER_TOKEN_SIZE = 512;
constexpr int ISODATE_SIZE = 24;

// Trial builds share one hard kill-switch date for the whole current generation;
// bump this single line per trial-build release cycle. Consumed by
// validateTrialWithServerCheck (validation/Validation.h).
constexpr const char* TRIAL_HARD_EXPIRY_ISO = "2027-01-01T00:00:00";

// Cadence of the background server re-checks in validate{Trial,NFR,Live}…: each
// plugin load has roughly a 1-in-N chance of firing one. A value <= 1 never fires.
constexpr int TRIAL_SERVER_CHECK_ODDS = 20;
constexpr int NFR_SERVER_CHECK_ODDS = 100;
constexpr int LIVE_SERVER_CHECK_ODDS = 100;
