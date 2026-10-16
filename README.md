# epica_auth

Shared authentication / license subsystem for Epica Audio plugins, packaged as a
JUCE module plus a bundled binary-data target for the auth-screen art.

Previously every plugin carried its own byte-for-byte copy of this code under
`ui/<name>UI/Source/` (`EpicaLib/*`, `XOR`, `ValidatingOverlay`, `validations/*`
and 8 Projucer-generated auth screens). This module is the single source of truth.

## What's inside

```
modules/epica_auth/
  epica_auth.h / .cpp          umbrella header + single compiled unit
  epica_auth_AuthConstants.h   ValidationState, MONGO_ID_SIZE, ...
  epicalib/                    Logger, Platforms, Datetime, HTTPClient, Helpers
  crypto/XOR.*
  validation/Validation.*      trial / NFR / live file + trial server checks
  auth/AuthClient.*            headless license POST + encrypted-file write
  ui/                          Fonts, ValidatingOverlay, and the 8 screens:
                               Auth, NFRAuth, NFRExpired, StartTrial, TrialExpired,
                               Error, StacksError, StacksLicenseExpired
assets/                        canonical skin PNGs + Aldrich / Mulish fonts
```

The auth screens are a **fixed 445×618** and identical across every plugin
(`epica_auth::kAuthWidth` / `kAuthHeight` in `ui/AuthCanvas.h` — the single source
of truth; the bundled `skin_*.png` art is a matching 2× 890×1236). It is a 1.25×
scale of the historical 356×494, sized so the licence-key field on the Auth screen
holds a full PEM public key without cramped wrapping.

They no longer track each plugin's `PluginView` size — the plugin editor opens at
the auth canvas size and resizes to its `PluginView` design size once validation
passes. The editor must host the auth view **non-resizable**, e.g.

```cpp
setResizable (false, false);
setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
```

## Consuming it from a plugin

Add as a submodule at the repo root:

```sh
git submodule add https://github.com/epicaaudio/auth.git EpicaAuth
```

In `Plugin.cmake` (after `add_subdirectory(thirdparty/juce ...)`):

```cmake
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/EpicaAuth ${CMAKE_BINARY_DIR}/EpicaAuth)
target_link_libraries(${INTERNAL_PLUGIN_NAME} PRIVATE epica_auth)
```

Then in code:

```cpp
#include <epica_auth/epica_auth.h>
```

The plugin must define the usual auth compile definitions (already set by every
plugin's `CMakeLists.txt`): `AUTH_SERVER_URL`, `SERVER_TOKEN`, `AUTHORIZATION_TOKEN`,
`XOR_KEY`, `PLUGIN_SLUG`, `STACKS_PRODUCT_ID`, and the `*_BUILD` flavour flag.

### Linux

On Linux the plugin target must link curl, because `juce::URL` needs it for HTTPS
and JUCE's CMake turns it off unless asked. Without it the module fails to compile:

```cmake
juce_add_plugin(${INTERNAL_PLUGIN_NAME} ... NEEDS_CURL TRUE)
```

Build machines need the libcurl dev package (e.g. `libcurl4-openssl-dev`) plus
JUCE's usual Linux dependencies.

Platform differences:

| | macOS | Windows | Linux |
|---|---|---|---|
| Data folder (licenses, trial, settings, `runtime.log`) | `/Library/Application Support/Epica Audio` | `C:\ProgramData\Epica Audio` | `$XDG_DATA_HOME/Epica Audio`, else `~/.local/share/Epica Audio` (per user) |
| Machine serial | `system_profiler` serial | BIOS serial | `/etc/machine-id` |
| Computer name | Model name | Manufacturer | DMI `product_name`, else `sys_vendor` |

Logs for a plugin are at `<data folder>/<PLUGIN_SLUG>/runtime.log`.

Remove the now-duplicated files from the plugin tree (`EpicaLib/*`, `XOR.*`,
`ValidatingOverlay.h`, `validations/**`, the 8 screen `.{cpp,h}`) and repoint the
handful of `#include`s to `<epica_auth/epica_auth.h>`.
