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
#include <fcitx-utils/i18n.h>
#include <fcitx-config/configuration.h>
#include <fcitx-config/iniparser.h>

FCITX_CONFIGURATION(
    DKConfig,
    fcitx::Option<bool> camelOverrideCap {this, "CamelOverrideCap", _("Override present capitalization in camel/title case"), false};
    fcitx::KeyListOption beginCompose {this, "BeginCompose", _("Begin a preedit composition"), {fcitx::Key("Control+Shift+space")}, fcitx::KeyListConstrain()};
    fcitx::KeyListOption upperCaseHK {this, "UpperKey", _("To UPPER CASE Conversion Key"), {fcitx::Key("F1")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption lowerCaseHK {this, "LowerKey", _("To lower case Conversion Key"), {fcitx::Key("F2")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption snakeCaseHK {this, "SnakeKey", _("To snake_case Conversion Key"), {fcitx::Key("F3")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption upperSnakeCaseHK {this, "UpperSnakeKey", _("To UPPER_SNAKE_CASE Conversion Key"), {fcitx::Key("F4")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption camelCaseHK {this, "CamelKey", _("To camelCase Conversion Key"), {fcitx::Key("F5")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption titleCaseHK {this, "TitleKey", _("To TitleCase Conversion Key"), {fcitx::Key("F6")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption shaCaseHK {this, "Sha256Key", _("To sha256 (5d5b09...) Conversion Key"), {fcitx::Key("F7")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption toB64CaseHK {this, "ToB64Key", _("To Base64 Conversion Key"), {fcitx::Key("F8")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
    fcitx::KeyListOption fromB64CaseHK {this, "FromB64Key", _("From Base64 Conversion Key"), {fcitx::Key("F9")}, fcitx::KeyListConstrain({fcitx::KeyConstrainFlag::AllowModifierLess})};
);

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
        UPPER_SNAKE_CASE
    };

    DevKeyboard(fcitx::Instance* instance);
    
    void keyEvent(const fcitx::InputMethodEntry& entry, 
                  fcitx::KeyEvent& keyEvent) override;

    void reloadConfig() override;

    const fcitx::Configuration *getConfig() const override { return &dk_config; }
    void setConfig(const fcitx::RawConfig &config) override;

    std::string operateText(std::string &str, TextOperation op) {
        switch (op) {
            case TextOperation::NOOP:
                return std::string(str);
            case TextOperation::UPPER_CASE:
                return toUppercase(str);
            case TextOperation::LOWER_CASE:
                return toLowercase(str);
            case TextOperation::SNAKE_CASE:
                return toSnakeCase(str);
            case TextOperation::UPPER_SNAKE_CASE:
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

    static constexpr char cfgFile[] = "conf/dk.conf";
    DKConfig dk_config;

    void updatePanel(fcitx::InputContext *ic);
    void resetPanel(fcitx::InputContext *ic, bool withFlag = true);
    TextOperation keyToOperationMap(const fcitx::Key &key);

    std::string toUppercase(const std::string &str);
    std::string toLowercase(const std::string &str);
    std::string toSnakeCase(const std::string &str);
    std::string toTitleSnakeCase(const std::string &str);
    std::string toCamelCase(const std::string &str);
    std::string toTitleCase(const std::string &str);
    std::string toSha256(const std::string &str);
    std::string toBase64(const std::string &str);
    std::string fromBase64(const std::string &str);

    bool isComposing = false;
    std::string composeBuffer{};
    size_t composeCursor = 0;
};

class DKFactory : public fcitx::AddonFactory {
public:
    fcitx::AddonInstance* create(fcitx::AddonManager* manager) override;
};

#endif