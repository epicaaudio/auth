#pragma once

#include <functional>
#include <juce_gui_basics/juce_gui_basics.h>

namespace EpicaLib {

enum class LicenseKind { Standard, NFR };

struct AuthOutcome {
    enum class Status {
        Success,        // token verified, license file written
        TokenMismatch,  // HTTP 200 but SERVER_TOKEN did not match
        HttpError,      // non-200 response from the server (see httpStatus / serverBody)
        NetworkError    // request never reached the server
    };

    Status status { Status::NetworkError };
    int httpStatus { 0 };
    juce::String serverBody;   // raw server body, for the screen to display
    juce::String licenseId;    // populated on Success
};

// Runs the auth POST on a background thread. Verifies SERVER_TOKEN and, on success,
// XOR-encrypts and writes the license file ("license" for Standard, "nfrlicense" for
// NFR). `onValidating(true/false)` and `onComplete(...)` are always delivered on the
// message thread and are dropped if `owner` has been deleted (juce::Component::SafePointer).
void submitAuth (juce::Component* owner,
                 LicenseKind kind,
                 juce::String email,
                 juce::String license,                 // ignored for NFR
                 std::function<void(bool)> onValidating,
                 std::function<void(AuthOutcome)> onComplete);

} // namespace EpicaLib
