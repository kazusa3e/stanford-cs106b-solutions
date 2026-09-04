#include "testing/SimpleTest.h"
#include "testing/TestDriver.h"
#include <string>

bool hasDoubledCharacter(const std::string& text) {
    if (text.size() <= 1) return false;
    for (auto ix = 0; ix != text.size() - 1; ++ix) {
        if (text[ix] == text[ix + 1]) return true;
    }
    return false;
}

STUDENT_TEST("hasDoubledCharacter tests") {
    EXPECT_EQUAL(hasDoubledCharacter("aa"), true);
    EXPECT_EQUAL(hasDoubledCharacter("bb"), true);
    EXPECT_EQUAL(hasDoubledCharacter("abc"), false);
}

STUDENT_TEST("Strings without doubled characters") {
    EXPECT(!hasDoubledCharacter("abcd")); // Nothing doubled
    EXPECT(!hasDoubledCharacter("aba")); // a appears twice, but not consecutively
    EXPECT(!hasDoubledCharacter("Aa")); // Not technically the same character
}

STUDENT_TEST("Strings with doubled characters not at the front") {
    EXPECT(hasDoubledCharacter("abb")); // Back
    EXPECT(hasDoubledCharacter("abcddabc")); // Middle
}

STUDENT_TEST("Strings with doubled non-letter characters") {
    EXPECT(hasDoubledCharacter("**")); // Symbols
    EXPECT(hasDoubledCharacter("  ")); // Spaces
    EXPECT(hasDoubledCharacter("00")); // Numbers
    EXPECT(hasDoubledCharacter("!!")); // Punctuation
}

STUDENT_TEST("Short strings") {
    EXPECT(!hasDoubledCharacter("")); // Too short
    EXPECT(!hasDoubledCharacter("a")); // Too short
}
