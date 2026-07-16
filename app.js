// Versión 1 — Cliente SOAP que consume el servicio NumberConversion y devuelve el número en inglés.
//
// Instalación:  npm install
// Ejecución:    node app.js
// Prueba:       http://localhost:8000/?n=10  =>  "ten"

const http = require('http');
const url  = require('url');
const soap = require('soap');

const WSDL = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL';

const server = http.createServer(async (req, res) => {
  const { query } = url.parse(req.url, true);
  const n = parseInt(query.n) || 0;

  try {
    const client   = await soap.createClientAsync(WSDL);
    const [result] = await client.NumberToWordsAsync({ ubiNum: n });
    res.writeHead(200, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end(result.NumberToWordsResult.trim());
  } catch (err) {
    res.writeHead(500);
    res.end('Error: ' + err.message);
  }
});

server.listen(8000, () => console.log('Servidor en http://localhost:8000/'));
