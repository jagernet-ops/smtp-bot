#include "Mailer.hpp"
#include <format>

Mailer::Mailer(smtpbot::BotConfig c)
{
    // inshallah these will exist.
    smtp_url = c.get_smtp_url();
    smtp_pass = c.get_smtp_pass();
    from_email = c.get_from_email();
    to_email = c.get_to_email();

    // initialize cURL
    CURLcode result = curl_global_init(CURL_GLOBAL_ALL);
    if (result != CURLE_OK) {
        // cURL didn't init right uh oh bad bad
    }

    curl = curl_easy_init();
    if (!curl) {
        // cURL didn't init right uh oh bad bad
    }
};

Mailer::~Mailer()
{
    curl_easy_cleanup(curl);
    curl_slist_free_all(recipients);
}

void Mailer::push_message(dpp::message m) { messages.push(m); }

/* this function writes data */
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp)
{
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

void Mailer::send()
{
    std::string buffer = "hello";

    curl_easy_setopt(curl, CURLOPT_URL, smtp_url.c_str());

    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from_email.c_str());
    curl_easy_setopt(curl, CURLOPT_URL, smtp_url.c_str());
    curl_easy_setopt(curl, CURLOPT_USERPWD, std::format("{}:{}", from_email, smtp_pass).c_str());

    // use SSL
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_2);
    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

    // append to_email to recipient list
    recipients = curl_slist_append(recipients, to_email.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_READDATA, &buffer);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

    // DELETE
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

    /* Send the message */
    CURLcode result = curl_easy_perform(curl);

    /* Check for errors */
    if (result != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));
    }
}
