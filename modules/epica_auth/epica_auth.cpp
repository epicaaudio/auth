/*******************************************************************************
 Single compiled unit for the epica_auth module. Add this one .cpp to the
 plugin target (or let juce_add_module do it); every other .cpp in the module
 is #included from here.
*******************************************************************************/

#include "epica_auth.h"

// Screen implementations use unqualified JUCE names (Projucer style).
using namespace juce;

#include "epicalib/Platforms.cpp"
#include "epicalib/Datetime.cpp"
#include "epicalib/Logger.cpp"
#include "epicalib/HTTPClient.cpp"
#include "epicalib/Helpers.cpp"
#include "crypto/XOR.cpp"
#include "validation/Validation.cpp"
#include "auth/AuthClient.cpp"

#include "ui/Auth.cpp"
#include "ui/NFRAuth.cpp"
#include "ui/NFRExpired.cpp"
#include "ui/StartTrial.cpp"
#include "ui/TrialExpired.cpp"
#include "ui/Error.cpp"
#include "ui/StacksError.cpp"
#include "ui/StacksLicenseExpired.cpp"
