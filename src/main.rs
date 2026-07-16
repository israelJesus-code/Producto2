// Versión 1 — Cliente SOAP que consume el servicio NumberConversion y devuelve el número en inglés.
//
// Ejecución:  cargo run
// Prueba:     http://localhost:8000/?n=10  =>  "ten"

use actix_web::{web, App, HttpResponse, HttpServer};
use reqwest::Client;
use std::collections::HashMap;

const ENDPOINT: &str = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

async fn number_to_words(n: i64) -> Result<String, String> {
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

    let client = Client::new();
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

async fn index(query: web::Query<HashMap<String, String>>) -> HttpResponse {
    let n: i64 = query.get("n").and_then(|v| v.parse().ok()).unwrap_or(0);
    match number_to_words(n).await {
        Ok(result) => HttpResponse::Ok()
            .content_type("text/plain; charset=utf-8")
            .body(result),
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
