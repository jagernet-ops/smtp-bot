#include "../BotConfig/BotConfig.hpp"
#include <curl/curl.h>
#include <dpp/message.h>
#include <quill/SimpleSetup.h>
#include <string>

/*
 * Mailer is constructed by passing in a BotConfig.
 * Use this to send emails.
 */
class Mailer {
private:
    CURL* curl;
    std::queue<dpp::message> messages; // is this necessary?
    std::string smtp_url;
    std::string smtp_pass;
    std::string from_email;
    std::string to_email;
    std::stringstream email_content;
    quill::Logger* logger;

public:
    Mailer(smtpbot::BotConfig);
    ~Mailer();

    /* set a reference to the quill::Logger */
    void set_logger(quill::Logger*);

    /* push a message to the messages queue */
    void push_message(dpp::message);

    /* send an email containing all messages; this clears messages */
    void send();
};
