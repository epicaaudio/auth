#include <epica_auth/epica_auth.h>
#include <cstdlib>

class PlatformsTests : public juce::UnitTest
{
public:
    PlatformsTests() : juce::UnitTest ("Platforms", "EpicaAuth") {}

    void runTest() override
    {
        beginTest ("getEpicaFolder ends in the Epica Audio folder");
        expect (juce::String (EpicaLib::Platforms::getEpicaFolder()).endsWith ("Epica Audio"));

       #if JUCE_LINUX
        const juce::File tempRoot = juce::File::createTempFile ("epica-auth-platforms");

        beginTest ("getEpicaFolder honours XDG_DATA_HOME on Linux");
        {
            const char* previous = std::getenv ("XDG_DATA_HOME");
            const std::string saved = previous != nullptr ? previous : "";

            setenv ("XDG_DATA_HOME", tempRoot.getFullPathName().toRawUTF8(), 1);
            expectEquals (juce::String (EpicaLib::Platforms::getEpicaFolder()),
                          tempRoot.getChildFile ("Epica Audio").getFullPathName());

            setenv ("XDG_DATA_HOME", "relative/path", 1);
            expect (juce::String (EpicaLib::Platforms::getEpicaFolder()).endsWith ("/.local/share/Epica Audio"));

            if (previous != nullptr) setenv ("XDG_DATA_HOME", saved.c_str(), 1);
            else unsetenv ("XDG_DATA_HOME");
        }

        beginTest ("createEpicaDir creates missing parent folders on Linux");
        {
            const juce::File nested = tempRoot.getChildFile ("a/b/Epica Audio/plugin");
            expect (EpicaLib::Platforms::createEpicaDir (nested.getFullPathName().toStdString(), 0755));
            expect (nested.isDirectory());

            beginTest ("createEpicaDir succeeds when the folder already exists");
            expect (EpicaLib::Platforms::createEpicaDir (nested.getFullPathName().toStdString(), 0755));
        }

        tempRoot.deleteRecursively();
       #endif
    }
};

static PlatformsTests platformsTests;
