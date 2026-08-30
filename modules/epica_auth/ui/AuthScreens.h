#pragma once

// Umbrella for the shared, fixed-size (534x741) Epica auth screens.
// Root instantiates these directly; the class names are unchanged from the
// former per-plugin Projucer-generated versions.

#include "AuthCanvas.h"   // epica_auth::kAuthWidth / kAuthHeight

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
