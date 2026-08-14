#include "SpanishLocalization.hpp"

#include <Geode/Geode.hpp>
#include <Geode/modify/CCLabelBMFont.hpp>
#include <Geode/modify/CCLabelTTF.hpp>

using namespace geode::prelude;

namespace {

std::string localizedText(char const* source) {
    return ailayout::SpanishLocalization::translate(source ? source : "");
}

} // namespace

class $modify(AILayoutSpanishBMFont, cocos2d::CCLabelBMFont) {
    void setString(char const* source) {
        auto translated = localizedText(source);
        cocos2d::CCLabelBMFont::setString(translated.c_str());
    }

    void setString(char const* source, bool needUpdateLabel) {
        auto translated = localizedText(source);
        cocos2d::CCLabelBMFont::setString(translated.c_str(), needUpdateLabel);
    }

    void setString(unsigned short* source, bool needUpdateLabel) {
        // Geometry Dash uses this overload internally for UTF-16 text. It is
        // passed through unchanged because the visible English UI uses the
        // UTF-8 overloads above and arbitrary Unicode text must be preserved.
        cocos2d::CCLabelBMFont::setString(source, needUpdateLabel);
    }
};

class $modify(AILayoutSpanishTTF, cocos2d::CCLabelTTF) {
    void setString(char const* source) {
        auto translated = localizedText(source);
        cocos2d::CCLabelTTF::setString(translated.c_str());
    }
};
