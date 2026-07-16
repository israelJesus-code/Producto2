// Versión 3 — Conversión nativa de número a letras en español con libicu (ICU).
// Equivalente EXACTO a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
// Ambos usan la misma librería ICU (International Components for Unicode).
//
// Compilar:  cmake -B build && cmake --build build
// Ejecutar:  ./build/app
// Prueba:    http://localhost:8000/?n=10  =>  "diez"

#include <iostream>
#include <string>
#include <sstream>
#include <unicode/rbnf.h>
#include <unicode/unistr.h>
#include <unicode/locid.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

std::string numeroALetras(long n) {
    UErrorCode status = U_ZERO_ERROR;
    icu::RuleBasedNumberFormat formatter(icu::URBNF_SPELLOUT, icu::Locale("es"), status);
    icu::UnicodeString result;
    formatter.format(static_cast<int64_t>(n), result, status);
    std::string output;
    result.toUTF8String(output);
    return output;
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
        std::string nStr     = getQueryParam(std::string(buf), "n");
        long n               = nStr.empty() ? 0 : std::stol(nStr);
        std::string resultado = numeroALetras(n);
        sendResponse(client, resultado);
        close(client);
    }
    close(server);
}
