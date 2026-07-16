# DWI · Producto 2 — SOAP en ocho lenguajes de servidor

> Implementaciones del servicio web [`NumberConversion`](https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL) organizadas en ramas Git independientes, cada una con tres commits que documentan la evolución del código.

## Ramas y archivos

| Rama | Lenguaje | Archivo | Biblioteca en V3 |
|------|----------|---------|------------------|
| `ruby` | Ruby | `app.rb` | `twitter_cldr` |
| `perl` | Perl | `app.pl` | `Lingua::ES::Numeros` |
| `node` | Node.js | `app.js` | `written-number` |
| `dotnet` | .NET 10 | `Program.cs` | `Humanizer.Core.es` |
| `golang` | Go | `main.go` | `user0608/numeroaletras` |
| `java` | Java | `App.java` | `ICU4J (com.ibm.icu)` |
| `cpp` | C++ | `app.cpp` | `libicu RuleBasedNumberFormat` |
| `rust` | Rust | `src/main.rs` | función nativa propia |

## Progresión de versiones

Cada rama tiene exactamente **3 commits** sobre el mismo archivo:

1. **V1 — SOAP directo:** consume `NumberToWords(ubiNum)`, respuesta en inglés
2. **V2 — Traducción automática:** V1 + Google Translate API → español
3. **V3 — Biblioteca nativa:** conversión a letras en español sin dependencia externa de traducción

Para inspeccionar el historial de cualquier rama:

    git log --oneline <rama>
    git diff <commit1> <commit2>

## Servicio web SOAP

    WSDL:      https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL
    Operación: NumberToWords
    Parámetro: ubiNum (entero sin signo)
    Puerto:    http://localhost:8000/?n=42

---

**Israel Garcia** · 2311082152@alumno.utpuebla.edu.mx
Universidad Tecnológica de Puebla · Desarrollo Web II · 2026
