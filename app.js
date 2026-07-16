// Versión 3 — Conversión nativa de número a letras en español con written-number.
// Equivalente a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
//
// Instalación:  npm install written-number
// Ejecución:    node app.js
// Prueba:       http://localhost:8000/?n=10  =>  "diez"

const http          = require('http');
const url           = require('url');
const writtenNumber = require('written-number');

writtenNumber.defaults.lang = 'es';

const server = http.createServer((req, res) => {
  const { query } = url.parse(req.url, true);
  const n         = parseInt(query.n) || 0;
  const resultado = writtenNumber(n);

  res.writeHead(200, { 'Content-Type': 'text/plain; charset=utf-8' });
  res.end(resultado);
});

server.listen(8000, () => console.log('Servidor en http://localhost:8000/'));
