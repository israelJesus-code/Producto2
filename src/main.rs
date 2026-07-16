// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
//
// Ejecución:  cargo run
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

use actix_web::{web, App, HttpResponse, HttpServer};
use reqwest::Client;
use std::collections::HashMap;

const ENDPOINT: &str = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

async fn number_to_words(client: &Client, n: i64) -> Result<String, String> {
    let soap = format!(
        r#"<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>{}</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>"#,
        n
    );

    let body = client
        .post(ENDPOINT)
        .header("Content-Type", "text/xml; charset=utf-8")
        .header("SOAPAction", "")
        .body(soap)
        .send()
        .await
        .map_err(|e| e.to_string())?
        .text()
        .await
        .map_err(|e| e.to_string())?;

    let tag  = "<m:NumberToWordsResult>";
    let etag = "</m:NumberToWordsResult>";
    let start = body.find(tag).ok_or("Tag no encontrado")? + tag.len();
    let end   = body.find(etag).ok_or("Tag de cierre no encontrado")?;
    Ok(body[start..end].trim().to_string())
}

async fn traducir_a_espanol(client: &Client, texto: &str) -> String {
    let encoded = urlencoding::encode(texto.trim()).to_string();
    let url = format!(
        "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q={}",
        encoded
    );
    let Ok(resp) = client
        .get(&url)
        .header("User-Agent", "Mozilla/5.0")
        .send()
        .await
    else {
        return texto.to_string();
    };
    let Ok(body) = resp.text().await else {
        return texto.to_string();
    };
    let q1 = body.find('"').unwrap_or(0) + 1;
    let q2 = body[q1..].find('"').unwrap_or(0) + q1;
    body[q1..q2].to_string()
}

async fn index(query: web::Query<HashMap<String, String>>) -> HttpResponse {
    let n: i64 = query.get("n").and_then(|v| v.parse().ok()).unwrap_or(0);
    let client = Client::new();
    match number_to_words(&client, n).await {
        Ok(ingles) => {
            let espanol = traducir_a_espanol(&client, &ingles).await;
            HttpResponse::Ok()
                .content_type("text/plain; charset=utf-8")
                .body(espanol)
        }
        Err(e) => HttpResponse::InternalServerError().body(e),
    }
}

#[actix_web::main]
async fn main() -> std::io::Result<()> {
    println!("Servidor en http://localhost:8000/");
    HttpServer::new(|| App::new().route("/", web::get().to(index)))
        .bind("127.0.0.1:8000")?
        .run()
        .await
}
