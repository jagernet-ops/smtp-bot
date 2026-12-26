#include "Mailer.hpp"
#include <iostream>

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

    // create stream for email content
    email_content = std::stringstream();
};

Mailer::~Mailer()
{
    curl_easy_cleanup(curl);
    curl_slist_free_all(recipients);
}

void Mailer::push_message(dpp::message m) { messages.push(m); }

/*
 * This is a read callback function based on a prototype provided
 * at this URL: https://curl.se/libcurl/c/CURLOPT_READFUNCTION.html.
 * See usage: curl_easy_setopt(curl, CURLOPT_READDATA, &stream);
 */
size_t read_callback(char* buffer, size_t size, size_t n, void* data)
{
    std::stringstream* stream = (std::stringstream*)data;
    size_t bytes_read = stream->readsome(buffer, size * n);
    return bytes_read;
}

void Mailer::send()
{
    email_content << "I'm doing just fine, thank you for asking" << std::endl;
    email_content << "I'm doing just fine, thank you for asking" << std::endl;
    email_content << "this is the end" << std::endl;

    curl_easy_setopt(curl, CURLOPT_USERNAME, from_email.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, smtp_pass.c_str());

    curl_easy_setopt(curl, CURLOPT_URL, "smtps://smtp.purelymail.com");
    // curl_easy_setopt(curl, CURLOPT_URL, smtp_url.c_str());

    // use SSL
    CURLcode res = curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_3);
    if (res != CURLE_OK) {
        fprintf(stderr, "failed: %s\n", curl_easy_strerror(res));
    }
    curl_easy_setopt(curl, CURLOPT_USE_SSL, (long)CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);

    // append to_email to recipient list
    recipients = curl_slist_append(recipients, to_email.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from_email.c_str());

    curl_easy_setopt(curl, CURLOPT_READFUNCTION, read_callback);
    curl_easy_setopt(curl, CURLOPT_READDATA, &email_content); // passed into 'data' argument
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

    // DELETE
    curl_easy_setopt(curl, CURLOPT_VERBOSE, 1L);

    /* Send the message */
    CURLcode result = curl_easy_perform(curl);

    /* Check for errors */
    if (result != CURLE_OK) {
        fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(result));
    }

    email_content.clear();
}
