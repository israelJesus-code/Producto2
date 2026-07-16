// Versión 1 — Cliente SOAP que consume el servicio NumberConversion y devuelve el número en inglés.
// Servidor HTTP mínimo con POSIX sockets. Cliente SOAP con libcurl.
//
// Compilar:  cmake -B build && cmake --build build
// Ejecutar:  ./build/app
// Prueba:    http://localhost:8000/?n=10  =>  "ten"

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

std::string soapNumberToWords(const std::string& n) {
    const std::string url  = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";
    const std::string body =
        "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
        "<soap:Envelope xmlns:soap=\"http://schemas.xmlsoap.org/soap/envelope/\">"
        "<soap:Body>"
        "<NumberToWords xmlns=\"http://www.dataaccess.com/webservicesserver/\">"
        "<ubiNum>" + n + "</ubiNum>"
        "</NumberToWords></soap:Body></soap:Envelope>";

    std::string response;
    CURL* curl = curl_easy_init();
    if (!curl) return "Error al inicializar CURL";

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
    oss << "HTTP/1.1 200 OK\r\n"
        << "Content-Type: text/plain; charset=utf-8\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Connection: close\r\n\r\n"
        << body;
    std::string resp = oss.str();
    send(sock, resp.c_str(), resp.size(), 0);
}

int main() {
    curl_global_init(CURL_GLOBAL_DEFAULT);

    int server = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons(8000);
    bind(server, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    listen(server, 10);
    std::cout << "Servidor en http://localhost:8000/" << std::endl;

    while (true) {
        int client = accept(server, nullptr, nullptr);
        char buf[4096] = {};
        recv(client, buf, sizeof(buf) - 1, 0);
        std::string request(buf);
        std::string n      = getQueryParam(request, "n");
        std::string result = soapNumberToWords(n);
        sendResponse(client, result);
        close(client);
    }

    curl_global_cleanup();
    close(server);
}
