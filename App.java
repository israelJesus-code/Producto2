// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
//
// Compilar:   javac App.java
// Ejecutar:   java App
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

import com.sun.net.httpserver.HttpServer;
import java.io.IOException;
import java.net.InetSocketAddress;
import java.net.URI;
import java.net.URLEncoder;
import java.net.http.HttpClient;
import java.net.http.HttpRequest;
import java.net.http.HttpResponse;
import java.nio.charset.StandardCharsets;

public class App {


	private static final String ENDPOINT = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

	
	static String numberToWords(HttpClient client, String n) throws Exception {
	
	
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

        HttpRequest req = HttpRequest.newBuilder()
            .uri(URI.create(ENDPOINT))
            .header("Content-Type", "text/xml; charset=utf-8")
            .header("SOAPAction", "")
            .POST(HttpRequest.BodyPublishers.ofString(soap))
            .build();

        String body  = client.send(req, HttpResponse.BodyHandlers.ofString()).body();
        int start    = body.indexOf("<m:NumberToWordsResult>") + "<m:NumberToWordsResult>".length();
        int end      = body.indexOf("</m:NumberToWordsResult>");
        return body.substring(start, end).trim();
    }

    static String traducirAEspanol(HttpClient client, String texto) throws Exception {
        String encoded = URLEncoder.encode(texto.trim(), StandardCharsets.UTF_8);
        String apiUrl  = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=" + encoded;

        HttpRequest req = HttpRequest.newBuilder()
            .uri(URI.create(apiUrl))
            .header("User-Agent", "Mozilla/5.0")
            .GET()
            .build();

        String body = client.send(req, HttpResponse.BodyHandlers.ofString()).body();
        int start = body.indexOf("\"") + 1;
        int end   = body.indexOf("\"", start);
        return body.substring(start, end);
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
        HttpClient httpClient = HttpClient.newHttpClient();
        HttpServer server     = HttpServer.create(new InetSocketAddress(8000), 0);

        server.createContext("/", exchange -> {
            try {
                String n       = getParam(exchange.getRequestURI().getQuery(), "n");
                String ingles  = numberToWords(httpClient, n);
                String espanol = traducirAEspanol(httpClient, ingles);
                byte[] bytes   = espanol.getBytes(StandardCharsets.UTF_8);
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
