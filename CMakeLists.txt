# epica_auth — shared authentication/license subsystem for Epica Audio plugins.
#
# Consumed by each plugin's Plugin.cmake:
#
#   add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/EpicaAuth ${CMAKE_BINARY_DIR}/EpicaAuth)
#   target_link_libraries(${INTERNAL_PLUGIN_NAME} PRIVATE epica_auth)
#
# Assumes JUCE (juce_add_module / juce_add_binary_data) is already available, i.e.
# the plugin has done add_subdirectory(thirdparty/juce) first. The plugin is also
# expected to define the usual compile definitions used by the auth code:
#   AUTH_SERVER_URL SERVER_TOKEN AUTHORIZATION_TOKEN XOR_KEY PLUGIN_SLUG
#   STACKS_PRODUCT_ID  (+ the *_BUILD flavour flag)

cmake_minimum_required(VERSION 3.15)

if(TARGET epica_auth)
    return()
endif()

set(_epica_auth_root ${CMAKE_CURRENT_LIST_DIR})

# --- bundled auth art + fonts ------------------------------------------------
# Distinct namespace / header name so it never collides with a plugin's own
# Projucer BinaryData.
juce_add_binary_data(EpicaAuthData
    HEADER_NAME EpicaAuthData.h
    NAMESPACE EpicaAuthData
    SOURCES
        ${_epica_auth_root}/assets/Aldrich-Regular.ttf
        ${_epica_auth_root}/assets/Mulish-Regular.ttf
        ${_epica_auth_root}/assets/button_activate_down.png
        ${_epica_auth_root}/assets/button_activate_up.png
        ${_epica_auth_root}/assets/button_auth_down.png
        ${_epica_auth_root}/assets/button_auth_up.png
        ${_epica_auth_root}/assets/button_buy_now_down.png
        ${_epica_auth_root}/assets/button_buy_now_up.png
        ${_epica_auth_root}/assets/button_contact_support_down.png
        ${_epica_auth_root}/assets/button_contact_support_up.png
        ${_epica_auth_root}/assets/button_report_error_down.png
        ${_epica_auth_root}/assets/button_report_error_up.png
        ${_epica_auth_root}/assets/button_start_trial_down.png
        ${_epica_auth_root}/assets/button_start_trial_up.png
        ${_epica_auth_root}/assets/button_trial_expired_down.png
        ${_epica_auth_root}/assets/button_trial_expired_up.png
        ${_epica_auth_root}/assets/skin_auth.png
        ${_epica_auth_root}/assets/skin_error.png
        ${_epica_auth_root}/assets/skin_generic_license_expired.png
        ${_epica_auth_root}/assets/skin_nfr_auth.png
        ${_epica_auth_root}/assets/skin_nfr_expired.png
        ${_epica_auth_root}/assets/skin_start_trial.png
        ${_epica_auth_root}/assets/skin_trial_expired.png)

set_target_properties(EpicaAuthData PROPERTIES
    POSITION_INDEPENDENT_CODE TRUE
    FOLDER "EpicaAuth")

# --- the JUCE module -------------------------------------------------------
juce_add_module(${_epica_auth_root}/modules/epica_auth)

# Module unit (Fonts.h, screens) needs EpicaAuthData.h and its symbols.
target_link_libraries(epica_auth INTERFACE EpicaAuthData)
