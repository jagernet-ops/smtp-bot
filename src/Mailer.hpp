#include "BotConfig/BotConfig.hpp"
#include <curl/curl.h>
#include <dpp/message.h>
#include <string>

/*
 * Mailer is constructed by passing in a BotConfig.
 * Use this to send emails.
 */
class Mailer {
private:
    CURL* curl;
    std::vector<dpp::message> messages;
    std::string smtp_url;
    std::string smtp_pass;
    std::string from_email;
    std::string to_email;

public:
    Mailer(BotConfig);
    ~Mailer();

    /* add a message to the current email */
    void add_message(dpp::message);

    /* send an email containing all messages; this clears messages */
    void send();
};
