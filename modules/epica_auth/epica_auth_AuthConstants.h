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
