#ifndef _FCITX5_TEENGINE_H_
#define _FCITX5_TEENGINE_H_

#include <fcitx/addonfactory.h>
#include <fcitx/addonmanager.h>
#include <fcitx/instance.h>
#include <fcitx/inputcontext.h>
#include <fcitx/inputpanel.h>
#include <fcitx/inputmethodengine.h>
#include <fcitx/text.h>
#include <fcitx/event.h>
#include <fcitx-utils/key.h>
#include <fcitx-utils/keysym.h>
#include <fcitx-utils/utf8.h>

class DevKeyboard : public fcitx::InputMethodEngine {
public:

    enum TextOperation {
        NOOP,
        SHA256,
        TBASE64,
        CAMEL_CASE,
        FBASE64,
        TITLE_CASE,
        UPPER_CASE,
        LOWER_CASE,
        SNAKE_CASE,
        TITLE_SNAKE_CASE
    };

    DevKeyboard(fcitx::Instance* instance);
    
    void keyEvent(const fcitx::InputMethodEntry& entry, 
                  fcitx::KeyEvent& keyEvent) override;

    static std::string operateText(std::string &str, TextOperation op) {
        switch (op) {
            case TextOperation::NOOP:
                return std::string(str);
            case TextOperation::UPPER_CASE:
                return toUppercase(str);
            case TextOperation::LOWER_CASE:
                return toLowercase(str);
            case TextOperation::SNAKE_CASE:
                return toSnakeCase(str);
            case TextOperation::TITLE_SNAKE_CASE:
                return toTitleSnakeCase(str);
            case TextOperation::CAMEL_CASE:
                return toCamelCase(str);
            case TextOperation::TITLE_CASE:
                return toTitleCase(str);
            case TextOperation::SHA256:
                return toSha256(str);
            case TextOperation::TBASE64:
                return toBase64(str);
            case TextOperation::FBASE64:
                return fromBase64(str);
            default:
                return std::string(str);
        }
    }

private:

    void updatePanel(fcitx::InputContext *ic);
    void resetPanel(fcitx::InputContext *ic, bool withFlag = true);

    static TextOperation keyToOperationMap(const fcitx::KeySym &sym);
    static std::string toUppercase(const std::string &str);
    static std::string toLowercase(const std::string &str);
    static std::string toSnakeCase(const std::string &str);
    static std::string toTitleSnakeCase(const std::string &str);
    static std::string toCamelCase(const std::string &str);
    static std::string toTitleCase(const std::string &str);
    static std::string toSha256(const std::string &str);
    static std::string toBase64(const std::string &str);
    static std::string fromBase64(const std::string &str);

    bool isComposing = false;
    std::string composeBuffer{};
    size_t composeCursor = 0;
};

class DKFactory : public fcitx::AddonFactory {
public:
    fcitx::AddonInstance* create(fcitx::AddonManager* manager) override;
};

#endif