#include "Mailer/Mailer.hpp"
#include <cstdlib>
#include <dpp/dpp.h>
#include <quill/LogFunctions.h>
#include <quill/SimpleSetup.h>
#include <stdexcept>

const std::string CONFIG_JSON_PATH = "config.json";

int main()
{
    auto* logger = quill::simple_logger();
    try {
        auto config = smtpbot::BotConfig(CONFIG_JSON_PATH);

        auto mailer = Mailer(config);
        mailer.set_logger(logger);

        dpp::cluster bot(config.get_token(), dpp::i_default_intents | dpp::i_message_content);

        bot.on_log([&logger](const dpp::log_t& log) -> void {
            dpp::loglevel level{log.severity};
            switch (level) {
            case dpp::loglevel::ll_info:
                quill::info(logger, "DPPLOG: {}", log.message);
                break;
            case dpp::loglevel::ll_warning:
                quill::info(logger, "DPPLOG: {}", log.message);
                break;
            case dpp::loglevel::ll_critical:
                quill::error(logger, "DPPLOG: {}", log.message);
                break;
            case dpp::loglevel::ll_error:
                quill::error(logger, "DPPLOG: {}", log.message);
                break;
            default: // ll_trace, ll_debug
                quill::debug(logger, "DPPLOG: {}", log.message);
            }
        });

        bot.on_message_create([&mailer](const dpp::message_create_t& event) {
            std::string content = event.msg.content;
            std::string author = event.msg.author.global_name;

            // TODO-A: bot should return if message is from itself
            if (event.msg.author.is_bot()) {
                return;
            }

            // TODO: debounce
            if (event.msg.is_dm()) {
                mailer.push_message(event.msg);
            }
            else {
                mailer.push_message(event.msg);
            }
            mailer.send();
        });

        bot.start(dpp::st_wait);
    }
    catch (std::runtime_error& err) {
        quill::error(logger, "ERROR - An error was thrown during main function: {}", err.what());
        exit(1);
    }
}
