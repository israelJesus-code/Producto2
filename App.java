// Versión 3 — Conversión nativa de número a letras en español con ICU4J (RuleBasedNumberFormat).
// Equivalente EXACTO a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
// Ambos usan la misma fuente: ICU (International Components for Unicode).
//
// Dependencia Maven:
//   <dependency>
//     <groupId>com.ibm.icu</groupId>
//     <artifactId>icu4j</artifactId>
//     <version>75.1</version>
//   </dependency>
//
// Compilar:   javac -cp icu4j-75.1.jar App.java
// Ejecutar:   java -cp .:icu4j-75.1.jar App
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

import com.ibm.icu.text.RuleBasedNumberFormat;
import com.ibm.icu.util.ULocale;
import com.sun.net.httpserver.HttpServer;
import java.io.IOException;
import java.net.InetSocketAddress;
import java.nio.charset.StandardCharsets;

public class App {


    static String numeroALetras(long n) {
        RuleBasedNumberFormat formatter = new RuleBasedNumberFormat(
            new ULocale("es"), RuleBasedNumberFormat.SPELLOUT);
        return formatter.format(n);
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
            String n          = getParam(exchange.getRequestURI().getQuery(), "n");
            String resultado  = numeroALetras(Long.parseLong(n));
            byte[] bytes      = resultado.getBytes(StandardCharsets.UTF_8);
            exchange.getResponseHeaders().set("Content-Type", "text/plain; charset=utf-8");
            exchange.sendResponseHeaders(200, bytes.length);
            exchange.getResponseBody().write(bytes);
            exchange.getResponseBody().close();
        });
        server.start();
        System.out.println("Servidor en http://localhost:8000/");
    }
}
