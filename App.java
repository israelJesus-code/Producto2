// Versión 1 — Cliente SOAP que consume el servicio NumberConversion y devuelve el número en inglés.
// Usa java.net.http.HttpClient (JDK 11+) y com.sun.net.httpserver.HttpServer (JDK integrado).
//
// Compilar:   javac App.java
// Ejecutar:   java App
// Prueba:     http://localhost:8000/?n=10  =>  "ten"

import com.sun.net.httpserver.HttpServer;
import java.io.IOException;
import java.net.InetSocketAddress;
import java.net.URI;
import java.net.http.HttpClient;
import java.net.http.HttpRequest;
import java.net.http.HttpResponse;

public class App {

    private static final String ENDPOINT =
        "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

    static String numberToWords(String n) throws Exception {
    String soap = """
        <?xml version="1.0" encoding="utf-8"?>
        <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
          <soap:Body>
            <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
              <ubiNum>""" + n + """
            </ubiNum>
            </NumberToWords>
          </soap:Body>
        </soap:Envelope>""";

    HttpClient client = HttpClient.newHttpClient();
    HttpRequest request = HttpRequest.newBuilder()
        .uri(URI.create(ENDPOINT))
        .header("Content-Type", "text/xml; charset=utf-8")
        .header("SOAPAction", "")
        .POST(HttpRequest.BodyPublishers.ofString(soap))
        .build();

    HttpResponse<String> response = client.send(request, HttpResponse.BodyHandlers.ofString());
    String body = response.body();

    String startTag = "<m:NumberToWordsResult>";
    String endTag = "</m:NumberToWordsResult>";
    int start = body.indexOf(startTag) + startTag.length();
    int end   = body.indexOf(endTag);
    return body.substring(start, end).trim();
}


    static String getParam(String query, String key) {
        if (query == null) return "0";
        for (String pair : query.split("&")) {
            String[] kv = pair.split("=");
            if (kv.length == 2 && kv[0].equals(key)) return kv[1];
        }
        return "0";
    }

    public static void main(String[] args) throws IOException {
        HttpServer server = HttpServer.create(new InetSocketAddress(8000), 0);
        server.createContext("/", exchange -> {
            try {
                String n      = getParam(exchange.getRequestURI().getQuery(), "n");
                String result = numberToWords(n);
                byte[] bytes  = result.getBytes("UTF-8");
                exchange.getResponseHeaders().set("Content-Type", "text/plain; charset=utf-8");
                exchange.sendResponseHeaders(200, bytes.length);
                exchange.getResponseBody().write(bytes);
                exchange.getResponseBody().close();
            } catch (Exception e) {
                byte[] err = e.getMessage().getBytes();
                exchange.sendResponseHeaders(500, err.length);
                exchange.getResponseBody().write(err);
                exchange.getResponseBody().close();
            }
        });
        server.start();
        System.out.println("Servidor en http://localhost:8000/");
    }
}
