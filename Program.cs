// Versión 3 — Conversión nativa de número a letras en español con Humanizer.
// Equivalente a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
//
// Instalación:  dotnet add package Humanizer.Core.es
// Ejecución:    dotnet run
// Prueba:       http://localhost:8000/?n=10  =>  "diez"

using Humanizer;
using System.Globalization;

var builder = WebApplication.CreateBuilder(args);
var app     = builder.Build();

app.MapGet("/", (long n) =>
{
    var resultado = n.ToWords(new CultureInfo("es"));
    return resultado;
});

app.Run("http://localhost:8000");
