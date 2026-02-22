#include <curl/curl.h>
#include <iostream>
#include <string>

size_t callback(char* ptr,size_t size,size_t nmemb,std::string* stream){
    size_t s=size*nmemb;
    stream->append(ptr,s);
    return s;
}

int main(){
    const char url[] = "https://uibi-mu.click/uibi-mu";

    for (int i=0;i<100000;i++) {
        CURL *curl;
        CURLcode curlCode;
        std::string res = "";

        curl = curl_easy_init();
        if (curl == NULL) {
            std::cout << "curl error" << std::endl;
            return 1;
        }
        curl_easy_setopt(curl, CURLOPT_URL, url);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER,0);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (std::string*)&res);

        curlCode = curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        if (curlCode == CURLE_OK) {
            std::cout << res << std::endl;
        } else {
            std::cout << "curl error" << curlCode << std::endl;
        }
    }
    return 0;
}