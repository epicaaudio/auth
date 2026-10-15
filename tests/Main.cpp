#include <epica_auth/epica_auth.h>

// Runs every juce::UnitTest registered in the "EpicaAuth" category.
// Exit code is non-zero if any test fails, so ctest / CI can pick it up.
int main()
{
    juce::ScopedJuceInitialiser_GUI juceInit;

    juce::UnitTestRunner runner;
    runner.setAssertOnFailure (false);
    runner.runTestsInCategory ("EpicaAuth");

    int failures = 0;
    for (int i = 0; i < runner.getNumResults(); ++i)
        failures += runner.getResult (i)->failures;

    return failures > 0 ? 1 : 0;
}
