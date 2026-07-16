# Versión 3 — Conversión nativa de número a letras en español usando twitter_cldr (CLDR/ICU).
# Equivalente a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
#
# Instalación:  gem install twitter_cldr webrick
# Ejecución:    ruby app.rb
# Prueba:       http://localhost:8000/?n=10  =>  "diez"

require 'twitter_cldr'
require 'webrick'

server = WEBrick::HTTPServer.new(
  Port: 8000,
  Logger: WEBrick::Log.new(nil, 0),
  AccessLog: []
)

server.mount_proc '/' do |req, res|
  n         = (req.query['n'] || '0').to_i
  resultado = n.localize(:es).spellout.to_s

  res.content_type = 'text/plain; charset=utf-8'
  res.body = resultado
end

trap('INT') { server.shutdown }
puts 'Servidor en http://localhost:8000/'
server.start
