#include "devkeyboard.h"
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <openssl/bio.h>
#include <openssl/evp.h>
#include <openssl/buffer.h>
#include <regex>

using std::string;

DevKeyboard::DevKeyboard(fcitx::Instance* instance)
{
    reloadConfig();
}

void DevKeyboard::reloadConfig()
{
    fcitx::readAsIni(dk_config, cfgFile);
}

void DevKeyboard::setConfig(const fcitx::RawConfig &config)
{
    dk_config.load(config, true);
    fcitx::safeSaveAsIni(dk_config, cfgFile);
}

void DevKeyboard::keyEvent(const fcitx::InputMethodEntry& entry, fcitx::KeyEvent& keyEvent)
{

    
    if (keyEvent.isRelease())
    {
        return;
    }
    
    auto *ic = keyEvent.inputContext();
    fcitx::Key key = keyEvent.key();
    DevKeyboard::TextOperation op;
    if ((op = keyToOperationMap(key)) != DevKeyboard::TextOperation::NOOP) {
        string selText = ic->surroundingText().selectedText();
        if  (!isComposing) {
            string text = operateText(selText, op);
            ic->commitString(text);
            return keyEvent.filterAndAccept();
        } else {
            if (!composeBuffer.empty()) {
                ic->commitString(operateText(composeBuffer, op));
            }

            resetPanel(ic);
            return keyEvent.filterAndAccept();
        }
    }

    if (key.checkKeyList(*dk_config.beginCompose)) {
        if ((isComposing = !isComposing)) {
            composeBuffer.clear();
            resetPanel(ic, false);
        } else {
            if (!composeBuffer.empty()) {
                ic->commitString(operateText(composeBuffer, TextOperation::NOOP)); 
            }

            resetPanel(ic);
        }
        return keyEvent.filterAndAccept();
    }
        
    if (!isComposing) {
        return;
    }
    
    if (key.check(fcitx::Key("ESCAPE"))) {
        resetPanel(ic);
        return keyEvent.filterAndAccept();
    }

    if (key.check(fcitx::Key("BACKSPACE"))) {
        if (composeCursor > 0) {
            composeBuffer.erase(--composeCursor, 1);
        }

        updatePanel(ic);
        return keyEvent.filterAndAccept();
    }

    if (keyEvent.check(fcitx::Key("DELETE"))) {
        if (composeCursor < composeBuffer.size()) {
            composeBuffer.erase(composeCursor, 1);
        }

        updatePanel(ic);
        return keyEvent.filterAndAccept();
    }

    if (keyEvent.check(fcitx::Key("LEFT"))) {
        if (composeCursor > 0) {
            --composeCursor;
        }

        updatePanel(ic);
        return keyEvent.filterAndAccept();
    }

    if (keyEvent.check(fcitx::Key("RIGHT"))) {
        if (composeCursor < composeBuffer.size()) {
            ++composeCursor;
        }

        updatePanel(ic);
        return keyEvent.filterAndAccept();
    }
    
    if (key.check(fcitx::Key("ENTER"))) {
        if (!composeBuffer.empty()) {
            ic->commitString(operateText(composeBuffer, TextOperation::NOOP));
        }

        resetPanel(ic);
        return keyEvent.filterAndAccept();
    }

    if (key.isSimple() &&
           key.sym() >= 0x20 &&
           key.sym() != 0x7F) {
        char c = static_cast<char>(key.sym());
        composeBuffer.insert(composeCursor++, 1, c);
        updatePanel(ic);
        return keyEvent.filterAndAccept();
    }
}

void DevKeyboard::resetPanel(fcitx::InputContext *ic, bool withFlag)
{
    composeBuffer.clear();
    if (withFlag)
        isComposing = false;
    ic->inputPanel().reset();
    composeCursor = 0;
    ic->updateUserInterface(fcitx::UserInterfaceComponent::InputPanel);
}

void DevKeyboard::updatePanel(fcitx::InputContext *ic)
{
    fcitx::Text preedit;
    preedit.append(composeBuffer, fcitx::TextFormatFlag::Underline);
    preedit.setCursor(composeCursor);
    ic->inputPanel().setPreedit(preedit);
    ic->updatePreedit(true);
    ic->updateUserInterface(fcitx::UserInterfaceComponent::InputPanel);
}

DevKeyboard::TextOperation DevKeyboard::keyToOperationMap(const fcitx::Key &key)
{
    if (key.checkKeyList(*dk_config.upperCaseHK)) {
        return DevKeyboard::TextOperation::UPPER_CASE;
    } if (key.checkKeyList(*dk_config.lowerCaseHK)) {
        return DevKeyboard::TextOperation::LOWER_CASE;
    } if (key.checkKeyList(*dk_config.snakeCaseHK)) {
        return DevKeyboard::TextOperation::SNAKE_CASE;
    } if (key.checkKeyList(*dk_config.upperSnakeCaseHK)) {
        return DevKeyboard::TextOperation::UPPER_SNAKE_CASE;
    } if (key.checkKeyList(*dk_config.camelCaseHK)) {
        return DevKeyboard::TextOperation::CAMEL_CASE;
    } if (key.checkKeyList(*dk_config.titleCaseHK)) {
        return DevKeyboard::TextOperation::TITLE_CASE;
    } if (key.checkKeyList(*dk_config.shaCaseHK)) {
        return DevKeyboard::TextOperation::SHA256;
    } if (key.checkKeyList(*dk_config.toB64CaseHK)) {
        return DevKeyboard::TextOperation::TBASE64;
    } if (key.checkKeyList(*dk_config.fromB64CaseHK)) {
        return DevKeyboard::TextOperation::FBASE64;
    }
    return DevKeyboard::TextOperation::NOOP;
}

string DevKeyboard::toUppercase(const string &str) {
    string result;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (c == static_cast<unsigned char>('_')) {
            result += ' ';
        } else {
            if (i > 0 && 
                std::isupper(static_cast<unsigned char>(str[i])) &&
                (std::islower(static_cast<unsigned char>(str[i - 1])) ||
                 std::isdigit(static_cast<unsigned char>(str[i - 1]))  ||
                 (i + 1 < str.size() && std::islower(static_cast<unsigned char>(str[i + 1])) && !std::isspace(static_cast<unsigned char>(str[i - 1]))))) {
                result += ' ';
            }
            result += static_cast<char>(std::toupper(str[i]));
        }
    }
    return result;
}

string DevKeyboard::toLowercase(const string &str) {
    string result;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (c == static_cast<unsigned char>('_')) {
            result += ' ';
        } else {
            if (i > 0 && 
                std::isupper(static_cast<unsigned char>(str[i])) &&
                (std::islower(static_cast<unsigned char>(str[i - 1])) ||
                 std::isdigit(static_cast<unsigned char>(str[i - 1]))  ||
                 (i + 1 < str.size() && std::islower(static_cast<unsigned char>(str[i + 1])) && !std::isspace(static_cast<unsigned char>(str[i - 1]))))) {
                result += ' ';
            }
            result += static_cast<char>(std::tolower(str[i]));

        }
    }
    return result;
}

string DevKeyboard::toSnakeCase(const string &str) {
    string result;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (std::isspace(c) && (
            (i > 0 && std::isalnum(static_cast<unsigned char>(str[i - 1])))
            || result.back() == '_') &&
            (i < str.length() - 1 && std::isalnum(static_cast<unsigned char>(str[i + 1])))) {
            result += '_';
        } else if (std::isupper(c)) {
            if (i > 0 && 
                (std::islower(static_cast<unsigned char>(str[i - 1])) ||
                 std::isdigit(static_cast<unsigned char>(str[i - 1]))  ||
                 (i + 1 < str.size() && std::islower(static_cast<unsigned char>(str[i + 1])) && !std::isspace(static_cast<unsigned char>(str[i - 1]))))) {
                result += '_';
            }
            result += static_cast<char>(std::tolower(c));
        } else {
            result += static_cast<char>(c);
        }
    }

    return result;
}

string DevKeyboard::toTitleSnakeCase(const string &str) {
    string result;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (std::isspace(c) && (
            (i > 0 && std::isalnum(static_cast<unsigned char>(str[i - 1])))
            || result.back() == '_') &&
            (i < str.length() - 1 && std::isalnum(static_cast<unsigned char>(str[i + 1])))) {
            result += '_';
        } else if (std::isupper(c)) {
            if (i > 0 && 
                (std::islower(static_cast<unsigned char>(str[i - 1])) ||
                 std::isdigit(static_cast<unsigned char>(str[i - 1]))  ||
                 (i + 1 < str.size() && std::islower(static_cast<unsigned char>(str[i + 1])) && !std::isspace(static_cast<unsigned char>(str[i - 1]))))) {
                result += '_';
            }
            result += static_cast<char>(c);
        } else {
            result += static_cast<char>(std::toupper(c));
        }
    }
    return result;
}

string DevKeyboard::toCamelCase(const string &str) {
    string result;
    bool wordHasStarted = false;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (std::isspace(static_cast<unsigned char>(c)) || str[i] == '_') {
            if (!wordHasStarted) {
                result += c;
                continue;
            }
            if (i < str.size() - 1 && !(std::isspace(static_cast<unsigned char>(str[i + 1])) || str[i + 1] == '_') && 
                (i == 0 || std::isalnum(static_cast<unsigned char>(str[i - 1])))) {
                size_t iLast = i;
                while (std::isspace(static_cast<unsigned char>(str[++i])) || str[i] == '_') ++i; // skip to next real character
                if (!std::isalnum(static_cast<unsigned char>(str[i]))) {
                    for (size_t j = iLast; j < i; j++) {
                        result += str[j]; // add back the spaces if the next char is punctuation, etc.
                    }
                } else {
                    wordHasStarted = true;
                }
                result += std::toupper(static_cast<unsigned char>(str[i]));
            } else
                result += c; // preserve trailing whitespace
        } else {
            if (std::isalnum(static_cast<unsigned char>(str[i])))
                wordHasStarted = true;
            result += dk_config.camelOverrideCap.value() ? static_cast<char>(std::tolower(c)) : c;
        }
    }
    return result;
}

string DevKeyboard::toTitleCase(const string &str) {
    string result;
    bool wordHasStarted = false;
    for (size_t i = 0; i < str.size(); ++i) {
        unsigned char c = str[i];
        if (std::isspace(static_cast<unsigned char>(c)) || str[i] == '_') {
            if (!wordHasStarted) {
                result += c;
                continue;
            }
            if (i < str.size() - 1 && !(std::isspace(static_cast<unsigned char>(str[i + 1])) || str[i + 1] == '_') &&
                (i == 0 || std::isalnum(static_cast<unsigned char>(str[i - 1])))) {
                size_t iLast = i;
                while (std::isspace(static_cast<unsigned char>(str[++i])) || str[i] == '_') ++i; // skip to next real character
                if (!std::isalnum(static_cast<unsigned char>(str[i]))) {
                    for (size_t j = iLast; j < i; j++) {
                        result += str[j]; // add back the spaces if the next char is punctuation, etc.
                    }
                } else {
                    wordHasStarted = true;
                }
                result += std::toupper(static_cast<unsigned char>(str[i]));
            } else
                result += c; // preserve trailing whitespace
        } else {
            if (wordHasStarted) {
                result += dk_config.camelOverrideCap.value() ? static_cast<char>(std::tolower(c)) : c;
            } else {
                result += std::toupper(c); // force first character cap for title case
            }
            if (std::isalnum(static_cast<unsigned char>(str[i])))
                wordHasStarted = true;
        }
    }
    return result;
}

string DevKeyboard::toSha256(const string &str) {
    unsigned char digest[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    if (EVP_Digest(str.data(), str.size(), digest, &len, EVP_sha256(), nullptr) != 1) {
        return "";
    }


    std::stringstream ss;
    for (int i = 0; i < EVP_MAX_MD_SIZE; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(digest[i]);
    }

    return ss.str();
}

string DevKeyboard::toBase64(const string &str) {
    BIO *b64 = BIO_new(BIO_f_base64());
    BIO *mem = BIO_new(BIO_s_mem());
    BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
    BIO *bio = BIO_push(b64, mem);
    BIO_write(bio, str.data(), static_cast<int>(str.size()));
    BIO_flush(bio);

    BUF_MEM *buffer = nullptr;
    BIO_get_mem_ptr(bio, &buffer);
    string output(buffer->data, buffer->length);
    return output;
}

string DevKeyboard::fromBase64(const string &str) {
    std::regex pattern("^([A-Za-z0-9+/]{4})*([A-Za-z0-9+/]{3}=|[A-Za-z0-9+/]{2}==)?$");
    if (!std::regex_match(str, pattern)) {
        return std::string(str);
    }
    BIO *b64 = BIO_new(BIO_f_base64());
    BIO *mem = BIO_new_mem_buf(str.data(), static_cast<int>(str.size()));
    BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
    BIO *bio = BIO_push(b64, mem);
    std::vector<char> buffer(str.size());
    size_t decoded_size = BIO_read(bio, buffer.data(), static_cast<int>(buffer.size()));
    BIO_free_all(bio);
    if (decoded_size <= 0) {
        return "";
    }
    return string{buffer.data(), decoded_size};
}

fcitx::AddonInstance* DKFactory::create(fcitx::AddonManager* manager) {
    return new DevKeyboard(manager->instance());
}

FCITX_ADDON_FACTORY(DKFactory)