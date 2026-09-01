#pragma once

#include <string>
#include <vector>
#include "../epica_auth_AuthConstants.h"

// License-file and server validation, formerly the per-plugin
// ui/<name>UI/Source/validations/* (and epic-notes' Source/validations/*) unity
// includes. Consumed by the plugin's startup validation and by the StartTrial screen.

struct ValidationResult {
  ValidationState state;
  bool initialized;
};

// low-level helpers (were static in validationHelpers.cpp)
bool readFileToBuffer(const std::string& path, std::vector<char>& buffer);
std::string decryptBuffer(const std::vector<char>& buffer);

// file-only checks
ValidationResult validateTrialFile(const std::string& path);
ValidationResult validateNFRFile(const std::string& path);
ValidationResult validateLiveFile(const std::string& path);

// server round-trip: POSTs to /api/auth-plugin, then rewrites the trial file with
// the server's start date (or writes "expired" / deletes it). Blocking. Still used
// directly by the StartTrial screen, where the user has asked to fetch a trial and
// expects to wait. In createPluginFilter() prefer validateTrialWithServerCheck.
ValidationResult performTrialServerAuthSync(const std::string& pluginSlug,
                                            const std::string& trialFilePath);

// NFR / Standard(Live) startup validation with an occasional, non-blocking
// server "session" re-check. Replaces the copy-pasted readLicenseFile + dice-roll
// block that every plugin's createPluginFilter() carried.
//
// Each call:
//   1. validates the on-disk license file (validateNFRFile / validateLiveFile);
//      for NFR an EXPIRED file is also removed, matching the old inline behaviour;
//   2. only when the file is VALID, rolls genRandomNumber(sessionCheckOdds) and, on
//      a result of 1 (=> roughly 1-in-sessionCheckOdds; a value <= 1 never fires,
//      exactly as the old genRandomNumber(N) == 1 check did), fires
//      EpicaLib::Helpers::verifyNFRSession / verifySession on a DETACHED thread.
//      That ping hits POST /api/auth-plugin-session and, on a 4xx, deletes /
//      expires the local license file so a revoked licence fails validation on the
//      NEXT launch.
//
// The ping never blocks and never changes the result: the returned
// ValidationResult is always the file-validation result.
//
// NOTE: there is deliberately no synchronous performNFRServerAuth /
// performLiveServerAuth. Do not reintroduce one without a deliberate decision to
// gate plugin load on a blocking network call.
ValidationResult validateNFRWithSessionCheck (const std::string& nfrFilePath,  int sessionCheckOdds);
ValidationResult validateLiveWithSessionCheck(const std::string& liveFilePath, int sessionCheckOdds);

// TRIAL startup validation for createPluginFilter(), same non-blocking shape as the
// two above. Replaces the per-plugin hardISO + fileExists + dice-roll block.
//
//   1. now > hardExpiryIso                 -> {EXPIRED,    false}  (compile-time kill
//                                             switch; bump per release)
//   2. no local trial file                 -> {FETCH_MODE, false}  (StartTrial screen
//                                             then fetches one, synchronously)
//   3. otherwise the local file's own 30-day window (validateTrialFile) gates the
//      load, and on a roll of genRandomNumber(serverCheckOdds) == 1 a background
//      DETACHED performTrialServerAuthSync refreshes the file (new start date) or
//      deletes / "expired"-marks it, so a server-side early-expiry or revocation
//      lands on the NEXT launch.
//
// This is a deliberate change from the old inline TRIAL code, which ran the dice
// roll's performTrialServerAuthSync SYNCHRONOUSLY and gated this load on it: a
// server that now rejects the trial buys one more session before the local file is
// invalidated. Same trade-off already accepted for NFR / Standard, negligible over
// a 30-day trial, and it removes the network stall from plugin instantiation.
ValidationResult validateTrialWithServerCheck(const std::string& pluginSlug,
                                              const std::string& trialFilePath,
                                              const std::string& hardExpiryIso,
                                              int serverCheckOdds);
