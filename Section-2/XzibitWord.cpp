/*
 * CS106B Section Handout Test Harness: Section 2
 * ----------------------------------------------
 * These problems have been galvanized from years of
 * section handouts that have been worked on by numerous
 * instructors and TA's. Codified for Qt and Ed by Neel
 * Kishnani for Winter 2022.
 *
 * A huge thank you to Keith Schwarz and Julie Zelenski
 * for creating an amazing testing harness!
 */

#include "testing/SimpleTest.h"
#include "lexicon.h"
#include <string>
using namespace std;

string mostXzibitWord(const Lexicon& words) {
    auto subWordsOf = [&words](std::string word) -> Lexicon {
        if (word.size() == 1) return (words.contains(word)) ? Lexicon {word} : Lexicon {};
        auto ret = Lexicon {};
        for (auto b = word.cbegin(); b != word.cend(); ++b) {
            for (auto e = b + 1; e <= word.cend(); ++e) {
                auto candidate = std::string {b, e};
                if (!words.containsPrefix(candidate)) break;
                if (words.contains(candidate)) ret.add(candidate);
            }
        }
        return ret;
    };
    auto ret = std::string {};
    auto max = std::size_t {};
    for (const auto &w : words) {
        const auto s = subWordsOf(w);
        if (s.size() > max) {
            max = s.size();
            ret = w;
        }
    }
    return ret;
}

/* * * * * Provided Tests Below This Point * * * * */

static Lexicon& sharedLexicon() {
    static Lexicon lex("res/EnglishWords.txt");
    return lex;
}

PROVIDED_TEST("Example from handout") {
    Lexicon& lex = sharedLexicon();
    EXPECT_EQUAL(mostXzibitWord(lex), "foreshadowers");
}
