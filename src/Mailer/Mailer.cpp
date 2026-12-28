#include "Mailer.hpp"
#include <chrono>
#include <format>
#include <iostream>
#include <quill/LogFunctions.h>

#define MAX_SUBJECT 47

// see RFC 5322
std::string HEADERS = "Date: {:%a, %d %b %Y %T %z}\r\n"
                      "To: <{}>\r\n"
                      "From: {} <{}>\r\n"
                      "Subject: {}\r\n"
                      "\r\n";

void Mailer::set_logger(quill::Logger* l) { logger = l; }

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
        throw std::runtime_error(
            std::format("curl returned NOT OK on init: {}", curl_easy_strerror(result)));
    }

    curl = curl_easy_init();
    if (!curl)
        throw std::runtime_error("it is inconceivably over.");

    // create stream for email content
    email_content = std::stringstream();
};

Mailer::~Mailer() { curl_easy_cleanup(curl); }

void Mailer::push_message(dpp::message m) { messages.push(m); }

/*
 * This is a read callback function based on a prototype provided
 * at this URL: https://curl.se/libcurl/c/CURLOPT_READFUNCTION.html.
 * See usage: curl_easy_setopt(curl, CURLOPT_READDATA, &stream);
 */
size_t read_callback(char* buffer, size_t size, size_t n, void* stream)
{
    return ((std::stringstream*)stream)->readsome(buffer, size * n);
}

void Mailer::send()
{
    if (messages.empty()) {
        quill::error(logger, "Mailer: cannot send an email with no messages.");
        return;
    }

    // clear the stream
    email_content.str("");
    email_content.clear();

    auto m = messages.front();
    auto who = "discord - " + m.author.username; // TODO: put multiple names in subject?
    auto subject = m.content;

    // trim subject and append ellipses
    if (subject.length() > MAX_SUBJECT) {
        subject.resize(MAX_SUBJECT);

        if (subject.ends_with(" ")) {
            subject.pop_back();
        }
        subject += "...";
    }

    auto date =
        std::chrono::time_point_cast<std::chrono::seconds>(std::chrono::system_clock::now());
    // format only supports string literals, prefer vformat
    email_content << std::vformat(HEADERS,
                                  std::make_format_args(date, to_email, who, from_email, subject));

    // append messages
    while (!messages.empty()) {
        auto m = messages.front();
        email_content << m.author.username << ": " << m.content << std::endl;
        messages.pop();
    }

    // DMs do not have URLs
    if (!m.is_dm()) {
        email_content << std::endl << m.get_url() << std::endl;
    }

    curl_easy_setopt(curl, CURLOPT_USERNAME, from_email.c_str());
    curl_easy_setopt(curl, CURLOPT_PASSWORD, smtp_pass.c_str());
    curl_easy_setopt(curl, CURLOPT_URL, smtp_url.c_str());

    curl_easy_setopt(curl, CURLOPT_USE_SSL, CURLUSESSL_ALL);
    curl_easy_setopt(curl, CURLOPT_SSLVERSION, CURL_SSLVERSION_TLSv1_3);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, true);

    // append to_email to recipient list
    struct curl_slist* recipients = curl_slist_append(nullptr, to_email.c_str());
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);
    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, from_email.c_str());

    curl_easy_setopt(curl, CURLOPT_READFUNCTION, read_callback);
    curl_easy_setopt(curl, CURLOPT_READDATA, &email_content); // passed into 'data' argument
    curl_easy_setopt(curl, CURLOPT_UPLOAD, true);

    // TODO: why PLAIN-AUTH???????
    curl_easy_setopt(curl, CURLOPT_VERBOSE, true);

    CURLcode result = curl_easy_perform(curl);
    if (result == CURLE_OK) {
        quill::info(logger, "Mailer: sent off email to {}", to_email);
    }
    else {
        quill::error(logger, "Mailer: curl exited with NOT OK: {}", curl_easy_strerror(result));
    }

    curl_slist_free_all(recipients);
}
