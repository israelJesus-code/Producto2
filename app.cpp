// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
//
// Compilar:  cmake -B build && cmake --build build
// Ejecutar:  ./build/app
// Prueba:    http://localhost:8000/?n=10  =>  "diez"

#include <iostream>
#include <string>
#include <sstream>
#include <curl/curl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

static size_t writeCallback(void* ptr, size_t size, size_t nmemb, std::string* out) {
    out->append(static_cast<char*>(ptr), size * nmemb);
    return size * nmemb;
}

std::string httpGet(const std::string& url) {
    std::string response;
    CURL* curl = curl_easy_init();
    if (!curl) return "";
    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "User-Agent: Mozilla/5.0");
    curl_easy_setopt(curl, CURLOPT_URL,            url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,     headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &response);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_perform(curl);
    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    return response;
}

std::string urlEncode(const std::string& text) {
    CURL* curl = curl_easy_init();
    char* encoded = curl_easy_escape(curl, text.c_str(), static_cast<int>(text.size()));
    std::string result(encoded);
    curl_free(encoded);
    curl_easy_cleanup(curl);
    return result;
}

std::string soapNumberToWords(const std::string& n) {
    const std::string url  = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";
    const std::string body =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
        "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
        "<soap:Body><NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
        "<ubiNum>" + n + "</ubiNum></NumberToWords></soap:Body></soap:Envelope>";

    std::string response;
    CURL* curl = curl_easy_init();
    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: text/xml; charset=utf-8");
    headers = curl_slist_append(headers, "SOAPAction: \"\"");
    curl_easy_setopt(curl, CURLOPT_URL,            url.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS,     body.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER,     headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION,  writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA,      &response);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
    curl_easy_perform(curl);


    curl_easy_perform(curl);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    const std::string tag   = "<m:NumberToWordsResult>";
    const std::string etag  = "</m:NumberToWordsResult>";
    auto start = response.find(tag);
    auto end   = response.find(etag);
    if (start == std::string::npos || end == std::string::npos) return "Error en respuesta SOAP";
    std::string result = response.substr(start + tag.size(), end - start - tag.size());
    while (!result.empty() && (result.back() == ' ' || result.back() == '\n')) result.pop_back();
    return result;
}

std::string traducirAEspanol(const std::string& texto) {
    std::string encoded = urlEncode(texto);
    std::string apiUrl  = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=" + encoded;
    std::string json    = httpGet(apiUrl);
    auto q1 = json.find('"');
    if (q1 == std::string::npos) return texto;
    auto q2 = json.find('"', q1 + 1);
    if (q2 == std::string::npos) return texto;
    return json.substr(q1 + 1, q2 - q1 - 1);
}

std::string getQueryParam(const std::string& request, const std::string& param) {
    auto qpos = request.find('?');
    if (qpos == std::string::npos) return "0";
    auto epos = request.find(' ', qpos);
    std::string query = request.substr(qpos + 1, epos - qpos - 1);
    std::string key   = param + "=";
    auto kpos = query.find(key);
    if (kpos == std::string::npos) return "0";
    auto vend = query.find('&', kpos + key.size());
    return query.substr(kpos + key.size(), vend - kpos - key.size());
}

void sendResponse(int sock, const std::string& body) {
    std::ostringstream oss;
    oss << "HTTP/1.1 200 OK\r\nContent-Type: text/plain; charset=utf-8\r\n"
        << "Content-Length: " << body.size() << "\r\nConnection: close\r\n\r\n" << body;
    std::string resp = oss.str();
    send(sock, resp.c_str(), resp.size(), 0);
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    int server = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    sockaddr_in addr{};
    addr.sin_family = AF_INET; addr.sin_addr.s_addr = INADDR_ANY; addr.sin_port = htons(8000);
    bind(server, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(server, 10);
    std::cout << "Servidor en http://localhost:8000/" << std::endl;

    while (true) {
        int client = accept(server, nullptr, nullptr);
        char buf[4096] = {};
        recv(client, buf, sizeof(buf) - 1, 0);
        std::string n       = getQueryParam(std::string(buf), "n");
        std::string ingles  = soapNumberToWords(n);
        std::string espanol = traducirAEspanol(ingles);
        sendResponse(client, espanol);
        close(client);
    }
    curl_global_cleanup();
    close(server);
}
