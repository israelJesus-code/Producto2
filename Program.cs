// Versión 1 — Cliente SOAP que consume el servicio NumberConversion y devuelve el número en inglés.
//
// Ejecución:  dotnet run
// Prueba:     http://localhost:8000/?n=10  =>  "ten"

using System.Xml.Linq;

var builder = WebApplication.CreateBuilder(args);
var app     = builder.Build();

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
    var result    = XDocument.Parse(xml)
                             .Descendants(ns + "NumberToWordsResult")
                             .FirstOrDefault()?.Value ?? "Error";

    return result.Trim();
});

app.Run("http://localhost:8000");
