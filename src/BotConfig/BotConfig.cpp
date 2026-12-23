#include "BotConfig.hpp"
#include <format>
#include <fstream>
#include <stdexcept>

namespace smtpbot {

BotConfig::BotConfig(const std::string& path)
{
    std::ifstream f(path);

    if (!f.good()) {
        throw std::runtime_error(std::format("Cannot find '{}'", path));
    }

    try {
        auto config = nlohmann::json::parse(f);
        token = config.at("token");
        smtp_url = config.at("smtp_url");
        to_email = config.at("to_email");
        from_email = config.at("from_email");
        smtp_pass = config.at("smtp_pass");
        channels = config.at("channels");
        debounce_seconds = config.at("debounce_seconds");
        f.close();
    }
    catch (nlohmann::json::exception& j) {
        f.close();
        throw std::runtime_error(j.what());
    }
}

std::string BotConfig::get_token() { return token; }
std::string BotConfig::get_smtp_url() { return smtp_url; }
std::string BotConfig::get_to_email() { return to_email; }
std::string BotConfig::get_from_email() { return from_email; }
std::string BotConfig::get_smtp_pass() { return smtp_pass; }
std::vector<std::string> BotConfig::get_channels() { return channels; }
int BotConfig::get_debounce_seconds() { return debounce_seconds; }
} // namespace smtpbot
