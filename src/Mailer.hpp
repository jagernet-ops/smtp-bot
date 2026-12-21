#include <dpp/message.h>
#include "BotConfig/BotConfig.hpp"
#include <string>

/*
 * Mailer is constructed by passing in a BotConfig.
 * Use this to send emails.
 */
class Mailer {
    private:
        std::vector<dpp::message> messages;
        BotConfig config;

    public:
        Mailer(BotConfig c);
        void add_message();

        /* send an email containing all messages; this clears messages */
        void send();

       // curl --ssl-reqd  -v
       //     --url "smtps://smtp.smtp.com"
       //     --user 'bob@bob:password'
       //     --mail-from 'bob@bob'
       //     --mail-rcpt 'bob@bob'
       //     --upload-file mail.txt
};
