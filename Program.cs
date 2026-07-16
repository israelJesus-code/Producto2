// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
//
// Ejecución:  dotnet run
// Prueba:     http://localhost:8000/?n=10  =>  "diez"

using System.Text.Json;
using System.Xml.Linq;

var builder = WebApplication.CreateBuilder(args);
var app     = builder.Build();

async Task<string> TraducirAsync(HttpClient client, string texto)
{
    var encoded = Uri.EscapeDataString(texto.Trim());
    var url     = $"https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q={encoded}";
    client.DefaultRequestHeaders.UserAgent.TryParseAdd("Mozilla/5.0");
    var json = await client.GetStringAsync(url);
    using var doc = JsonDocument.Parse(json);
    return doc.RootElement[0][0][0].GetString() ?? texto;
}

app.MapGet("/", async (int n) =>
{
    const string endpoint = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

    var soapBody = $"""
        <?xml version="1.0" encoding="utf-8"?>
        <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
          <soap:Body>
            <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
              <ubiNum>{n}</ubiNum>
            </NumberToWords>
          </soap:Body>
        </soap:Envelope>
        """;

    using var client  = new HttpClient();
    using var content = new StringContent(soapBody, System.Text.Encoding.UTF8, "text/xml");
    var response      = await client.PostAsync(endpoint, content);
    var xml           = await response.Content.ReadAsStringAsync();

    XNamespace ns = "http://www.dataaccess.com/webservicesserver/";
    var ingles    = XDocument.Parse(xml)
                             .Descendants(ns + "NumberToWordsResult")
                             .FirstOrDefault()?.Value ?? "Error";

    var espanol = await TraducirAsync(client, ingles);
    return espanol;
});

app.Run("http://localhost:8000");
