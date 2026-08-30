#pragma once

// Single source of truth for the shared Epica auth-screen canvas.
//
// Every auth screen (Auth, NFRAuth, NFRExpired, StartTrial, TrialExpired,
// Error, StacksError, StacksLicenseExpired) is exactly this size and the host
// plugin editor must open the auth view NON-RESIZABLE at these dimensions,
// e.g. `setResizable (false, false); setSize (kAuthWidth, kAuthHeight);`.
//
// 445x618 (portrait) — a 1.25x scale of the historical 356x494. Sized so the
// licence-key field on Auth can hold a full PEM public key without cramped
// wrapping. The bundled skin_*.png art is a matching 2x (890x1236).
namespace epica_auth
{
    constexpr int kAuthWidth  = 445;
    constexpr int kAuthHeight = 618;
}
