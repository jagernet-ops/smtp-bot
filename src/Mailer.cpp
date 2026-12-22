#include "Mailer.hpp"

Mailer::Mailer(BotConfig c)
{
    // inshallah these will exist.
    smtp_url = c.get_smtp_url();
    smtp_pass = c.get_smtp_pass();
    from_email = c.get_email();
    to_email = c.get_email();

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

Mailer::~Mailer() { curl_easy_cleanup(curl); }

void Mailer::add_message(dpp::message m) {}
void Mailer::send()
{
     curl_easy_setopt(curl, CURLOPT_URL, smtp_url.c_str());

    /* Set the username and password */
    curl_easy_setopt(curl, CURLOPT_USERNAME, "");
    curl_easy_setopt(curl, CURLOPT_PASSWORD, "");

    /* Set the authorization identity (identity to act as) */
    curl_easy_setopt(curl, CURLOPT_SASL_AUTHZID, "");

    /* Force PLAIN authentication... NO? */
    curl_easy_setopt(curl, CURLOPT_LOGIN_OPTIONS, "");

    curl_easy_setopt(curl, CURLOPT_MAIL_FROM, FROM_ADDR);

    recipients = curl_slist_append(recipients, TO_ADDR);
    curl_easy_setopt(curl, CURLOPT_MAIL_RCPT, recipients);

    /* We are using a callback function to specify the payload (the headers
     * and body of the message). You can use the CURLOPT_READDATA option to
     * specify a FILE pointer to read from. */
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, read_cb);
    curl_easy_setopt(curl, CURLOPT_READDATA, &upload_ctx);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);

    /* Send the message */
    result = curl_easy_perform(curl);

    /* Check for errors */
    if(result != CURLE_OK)
      fprintf(stderr, "curl_easy_perform() failed: %s\n",
              curl_easy_strerror(result));
}
