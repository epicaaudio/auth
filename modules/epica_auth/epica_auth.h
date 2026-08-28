/*******************************************************************************
 The block below describes the properties of this module, and is read by
 the Projucer to automatically generate project code that uses it.
 For details about the syntax and how to create or use a module, see the
 JUCE Module Format.md file.


 BEGIN_JUCE_MODULE_DECLARATION

  ID:                 epica_auth
  vendor:             epica
  version:            0.1.0
  name:               Epica Auth
  description:         Shared authentication/license subsystem for Epica Audio plugins.
  website:            https://github.com/epicaaudio/auth
  license:            Proprietary
  minimumCppStandard: 14

  dependencies:       juce_core, juce_events, juce_graphics, juce_gui_basics

 END_JUCE_MODULE_DECLARATION

*******************************************************************************/

#pragma once
#define EPICA_AUTH_H_INCLUDED

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_graphics/juce_graphics.h>
#include <juce_gui_basics/juce_gui_basics.h>

// --- headless core -----------------------------------------------------------
#include "epica_auth_AuthConstants.h"
#include "epicalib/Platforms.h"
#include "epicalib/Logger.h"
#include "epicalib/Datetime.h"
#include "epicalib/HTTPClient.h"
#include "epicalib/Helpers.h"
#include "crypto/XOR.h"
#include "validation/Validation.h"
#include "auth/AuthClient.h"

// --- shared fixed-size screens ---------------------------------------------
#include "ui/AuthScreens.h"
