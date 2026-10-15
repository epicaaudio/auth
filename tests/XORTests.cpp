#include <epica_auth/epica_auth.h>
#include <vector>

class XORTests : public juce::UnitTest
{
public:
    XORTests() : juce::UnitTest ("XOR", "EpicaAuth") {}

    void runTest() override
    {
        XOR xorCipher;
        const std::string plain = "serial|token|65f1c0ffee";

        beginTest ("encrypt changes the plaintext");
        expect (xorCipher.encrypt (plain) != plain);

        beginTest ("decrypt(encrypt(x)) round-trips");
        {
            const std::string cipher = xorCipher.encrypt (plain);

            // decrypt works in place on a null-terminated buffer.
            std::vector<char> buffer (cipher.begin(), cipher.end());
            buffer.push_back ('\0');

            expectEquals (juce::String (xorCipher.decrypt (buffer.data(), cipher.size())),
                          juce::String (plain));
        }

        beginTest ("decrypt(encrypt(x)) round-trips every printable ASCII character");
        {
            std::string printable;
            for (char c = ' '; c <= '~'; ++c)
                printable += c;

            const std::string cipher = xorCipher.encrypt (printable);

            std::vector<char> buffer (cipher.begin(), cipher.end());
            buffer.push_back ('\0');

            expectEquals (juce::String (xorCipher.decrypt (buffer.data(), cipher.size())),
                          juce::String (printable));
        }
    }
};

static XORTests xorTests;
