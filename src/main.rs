// Versión 3 — Conversión nativa de número a letras en español con función personalizada.
// Equivalente a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
//
// Ejecución:  cargo run
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

use actix_web::{web, App, HttpResponse, HttpServer};
use std::collections::HashMap;

fn numero_a_letras(n: i64) -> String {
    if n < 0 {
        return format!("menos {}", numero_a_letras(-n));
    }
    match n {
        0  => "cero".into(),
        1  => "uno".into(),
        2  => "dos".into(),
        3  => "tres".into(),
        4  => "cuatro".into(),
        5  => "cinco".into(),
        6  => "seis".into(),
        7  => "siete".into(),
        8  => "ocho".into(),
        9  => "nueve".into(),
        10 => "diez".into(),
        11 => "once".into(),
        12 => "doce".into(),
        13 => "trece".into(),
        14 => "catorce".into(),
        15 => "quince".into(),
        16..=19 => format!("dieci{}", numero_a_letras(n - 10)),
        20 => "veinte".into(),
        21..=29 => format!("veinti{}", numero_a_letras(n - 20)),
        30 => "treinta".into(),
        40 => "cuarenta".into(),
        50 => "cincuenta".into(),
        60 => "sesenta".into(),
        70 => "setenta".into(),
        80 => "ochenta".into(),
        90 => "noventa".into(),
        31..=99 => {
            let decena = (n / 10) * 10;
            format!("{} y {}", numero_a_letras(decena), numero_a_letras(n % 10))
        }
        100 => "cien".into(),
        101..=199 => format!("ciento {}", numero_a_letras(n - 100)),
        200 | 300 | 400 | 600 | 700 | 800 | 900 => {
            let centenas = ["", "cien", "doscientos", "trescientos", "cuatrocientos",
                            "quinientos", "seiscientos", "setecientos", "ochocientos", "novecientos"];
            centenas[(n / 100) as usize].into()
        }
        500 => "quinientos".into(),
        201..=999 => {
            let centenas = ["", "", "doscientos", "trescientos", "cuatrocientos",
                            "quinientos", "seiscientos", "setecientos", "ochocientos", "novecientos"];
            let c = (n / 100) as usize;
            format!("{} {}", centenas[c], numero_a_letras(n % 100))
        }
        1000 => "mil".into(),
        1001..=1999 => format!("mil {}", numero_a_letras(n - 1000)),
        2000..=999_999 => {
            let miles = n / 1000;
            let resto = n % 1000;
            let prefijo = format!("{} mil", numero_a_letras(miles));
            if resto == 0 { prefijo } else { format!("{} {}", prefijo, numero_a_letras(resto)) }
        }
        1_000_000 => "un millón".into(),
        1_000_001..=1_999_999 => format!("un millón {}", numero_a_letras(n - 1_000_000)),
        2_000_000..=999_999_999 => {
            let millones = n / 1_000_000;
            let resto    = n % 1_000_000;
            let prefijo  = format!("{} millones", numero_a_letras(millones));
            if resto == 0 { prefijo } else { format!("{} {}", prefijo, numero_a_letras(resto)) }
        }
        _ => format!("{}", n),
    }
}

async fn index(query: web::Query<HashMap<String, String>>) -> HttpResponse {
    let n: i64 = query.get("n").and_then(|v| v.parse().ok()).unwrap_or(0);
    let resultado = numero_a_letras(n);
    HttpResponse::Ok()
        .content_type("text/plain; charset=utf-8")
        .body(resultado)
}

#[actix_web::main]
async fn main() -> std::io::Result<()> {
    println!("Servidor en http://localhost:8000/");
    HttpServer::new(|| App::new().route("/", web::get().to(index)))
        .bind("127.0.0.1:8000")?
        .run()
        .await
}
