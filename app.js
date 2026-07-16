// Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
// La traducción usa el módulo https nativo de Node.js, sin dependencias adicionales.
//
// Instalación:  npm install
// Ejecución:    node app.js
// Prueba:       http://localhost:8000/?n=10  =>  "diez"

const http  = require('http');
const https = require('https');
const url   = require('url');
const soap  = require('soap');

const WSDL = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL';

function traducirAEspanol(texto) {
  return new Promise((resolve) => {
    const encoded = encodeURIComponent(texto.trim());
    const apiUrl  = `https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=${encoded}`;

    https.get(apiUrl, { headers: { 'User-Agent': 'Mozilla/5.0' } }, (res) => {
      let data = '';
      res.on('data', chunk => data += chunk);
      res.on('end', () => {
        try { resolve(JSON.parse(data)[0][0][0]); }
        catch { resolve(texto); }
      });
    }).on('error', () => resolve(texto));
  });
}

const server = http.createServer(async (req, res) => {
  const { query } = url.parse(req.url, true);
  const n = parseInt(query.n) || 0;

  try {
    const client   = await soap.createClientAsync(WSDL);
    const [result] = await client.NumberToWordsAsync({ ubiNum: n });
    const ingles   = result.NumberToWordsResult.trim();
    const espanol  = await traducirAEspanol(ingles);
    res.writeHead(200, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end(espanol);
  } catch (err) {
    res.writeHead(500);
    res.end('Error: ' + err.message);
  }
});

server.listen(8000, () => console.log('Servidor en http://localhost:8000/'));
