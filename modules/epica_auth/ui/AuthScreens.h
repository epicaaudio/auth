#pragma once

// Umbrella for the shared, fixed-size (356x494) Epica auth screens.
// Root instantiates these directly; the class names are unchanged from the
// former per-plugin Projucer-generated versions.

namespace epica_auth
{
    constexpr int kAuthWidth  = 356;
    constexpr int kAuthHeight = 494;
}

#include "Fonts.h"
#include "ValidatingOverlay.h"
#include "Auth.h"
#include "NFRAuth.h"
#include "NFRExpired.h"
#include "StartTrial.h"
#include "TrialExpired.h"
#include "Error.h"
#include "StacksError.h"
#include "StacksLicenseExpired.h"
