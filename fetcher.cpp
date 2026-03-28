#include "fetcher.h"
#include<curl/curl.h>
#include<iostream>

using namespace std;

// This function is used by libcurl to write received data 
size_t WriteCallback(void* contents, size_t size, size_t memb, string* output) {
    size_t totalSize = size * memb;
    output -> append((char*) contents, totalSize);
    return totalSize;
}

string fetchUserActivity(const string& username) {
    CURL* curl;
    CURLcode res;
    string response;

    string url = "https://api.github.com/users/" + username + "/events";
    curl = curl_easy_init();
    if(curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());

        //Github API requires a user-agent
        curl_easy_setopt(curl, CURLOPT_USERAGENT, "DevtrackCLI");

        //Set write callback 
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        res = curl_easy_perform(curl);

        if(res != CURLE_OK) {
            cerr<<"Error "<<curl_easy_strerror(res)<<endl;
        }
        curl_easy_cleanup(curl);
    }
    return response;
}